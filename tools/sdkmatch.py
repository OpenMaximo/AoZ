#!/usr/bin/env python3
"""Locate SCE library objects inside `main` by relocation-masked byte comparison.

SDK code is linked from Sony's prebuilt archives, not decompiled. Each archive
member's `.text` is compared against the executable with every relocated field
masked on both sides (R_MIPS_26: low 26 bits; HI16/LO16/GPREL16: low 16 bits;
R_MIPS_32: whole word), so an exact masked match means the original object was
linked unchanged at that address.

Archives come from a user-supplied SDK tree (SCE CONFIDENTIAL; never committed):
  ext/sce/x252/tlib_252/ee/lib/*.a   (2.5.2 patch: libkernl, libcdvd) searched first
  ext/sce/x250/sce/ee/lib/*.a        (2.5.0 runtime)

Usage: sdkmatch.py [SDKROOT]
Writes config/sdk.tsv: start end archive member basis and prints coverage per tus.tsv category.
`basis` is `bytes` for an exact masked match (sdklink links and verifies these) or
`symbols` for a unit whose bytes match no archive member (another SDK build) but whose
function names are defined by that member; each run of functions from one member is a row.
"""

from __future__ import annotations

import io
import struct
import sys
from bisect import bisect_right
from collections import Counter
from pathlib import Path

from elftools.elf.elffile import ELFFile

sys.path.insert(0, str(Path(__file__).resolve().parent))
import disasm  # noqa: E402

ROOT = disasm.ROOT
TEXT_END = 0x218300
MASK = {2: 0x00000000, 4: 0xFC000000, 5: 0xFFFF0000, 6: 0xFFFF0000, 7: 0xFFFF0000}
KEY = 4  # words hashed per candidate position


def libs(sdk: Path) -> list[Path]:
    """Archives in search order: 2.5.2 before 2.5.0, then every ee-gcc toolchain version
    (newlib libc/libm, libgcc), then every CodeWarrior runtime (cw*/MSLGCC_PS2.LIB, GNU ar);
    versions share archive names."""
    out = sorted((sdk / "x252").rglob("ee/lib/*.a")) + sorted((sdk / "x250").glob("sce/ee/lib/*.a"))
    return out + sorted(sdk.glob("toolchain*/*.a")) + sorted(sdk.glob("cw*/*.LIB"))


def resolve_gp(word: int, typ: int) -> int:
    """`word` with its R_MIPS_HI16 (5) / LO16 (6) field resolved against `_gp`.

    The linker resolves `la $gp, _gp` without writing a `.relmain` entry (`_gp` is
    linker-defined), so these fields are compared as resolved values, not masked.
    The in-place field is the addend; a pair whose LO16 addend is nonzero fails the
    comparison rather than matching falsely.
    """
    field = word & 0xFFFF
    if typ == 5:
        val = (((field << 16) + disasm.GP + 0x8000) >> 16) & 0xFFFF
    else:
        val = (field + disasm.GP) & 0xFFFF
    return (word & 0xFFFF0000) | val


def members(path: Path):
    """Yield (name, bytes) for each object in a GNU/SysV ar archive."""
    data = path.read_bytes()
    pos, longnames = 8, b""
    while pos + 60 <= len(data):
        hdr = data[pos:pos + 60]
        name, size = hdr[:16].decode().strip(), int(hdr[48:58])
        body = data[pos + 60:pos + 60 + size]
        if name == "//":
            longnames = body
        elif name not in ("/", "/SYM64/"):
            if name.startswith("/") and name[1:].isdigit():
                o = int(name[1:])
                name = longnames[o:longnames.index(b"/", o)].decode()
            yield name.rstrip("/"), body
        pos += 60 + size + (size & 1)


def text_units(obj: bytes) -> list[tuple[list[int], list[tuple[int, str]]]]:
    """(masked little-endian words, [(offset, name)] function symbols) per `.text` section.

    GCC objects carry one `.text`; CodeWarrior objects carry one per function, and its
    linker drops the unreferenced ones (dead stripping), so each section places on its own.
    """
    elf = ELFFile(io.BytesIO(obj))
    secs = list(elf.iter_sections())
    syms = elf.get_section_by_name(".symtab")
    allsyms = list(syms.iter_symbols()) if syms else []
    out = []
    for tidx, sec in enumerate(secs):
        if sec.name != ".text" or sec.data_size < 4:
            continue
        raw = sec.data()
        words = list(struct.unpack(f"<{len(raw) // 4}I", raw[:len(raw) & ~3]))
        for rs in secs:
            if rs.header.sh_type in ("SHT_REL", "SHT_RELA") and rs.header.sh_info == tidx:
                for r in rs.iter_relocations():
                    i, typ = r["r_offset"] // 4, r["r_info_type"]
                    if i >= len(words):
                        continue
                    if typ in (5, 6) and allsyms[r["r_info_sym"]].name == "_gp":
                        words[i] = resolve_gp(words[i], typ)
                    else:
                        words[i] &= MASK.get(typ, 0)
        funcs = [(y["st_value"], y.name) for y in allsyms
                 if y["st_info"]["type"] == "STT_FUNC" and y["st_shndx"] == tidx]
        out.append((words, funcs))
    return out


def exe_words() -> list[int]:
    img = disasm.image()
    off = disasm.MAIN_OFF
    n = (TEXT_END - disasm.MAIN_VA) // 4
    words = list(struct.unpack(f"<{n}I", img[off:off + 4 * n]))
    for o, (typ, _) in disasm.relocs_full().items():
        i = (o if o < disasm.MAIN_VA else o - disasm.MAIN_VA) // 4
        if 0 <= i < n:
            words[i] &= MASK.get(typ, 0)
    return words


def symbol_rows(libs, units, byte_rows, funcs):
    """Rows (start, end, archive, member) for functions of units no member matches byte for byte.

    A function's name is looked up in every archive; when several archives define it
    (libc.a and libm.a both carry s_isnan.o) the archive defining most of the unplaced
    functions wins, then the first in search order. Consecutive functions of one member
    form one row, so a unit spanning members yields several rows.
    """
    placed = [(a, b) for a, (b, _, _) in byte_rows]
    todo = [(a, a + s, n) for a, s, n in funcs
            if any(u0 <= a < u1 for u0, u1 in units) and not any(p0 <= a < p1 for p0, p1 in placed)]
    wanted = {n for _, _, n in todo}
    where: dict[str, list[tuple[str, str]]] = {}  # name -> [(archive, member)] in search order
    for lib in libs:
        for name, obj in members(lib):
            try:
                units = text_units(obj)
            except Exception:
                continue
            for _, fn in (f for _, fs in units for f in fs):
                if fn in wanted and (lib.name, name) not in where.setdefault(fn, []):
                    where[fn].append((lib.name, name))
    weight = Counter(arc for _, _, n in todo for arc in {a for a, _ in where.get(n, ())})
    out: list[list] = []
    for a, b, n in todo:
        cand = where.get(n)
        if not cand:
            continue
        arc = max(dict.fromkeys(x for x, _ in cand), key=lambda x: weight[x])
        mem = next(m for x, m in cand if x == arc)
        if out and out[-1][2:] == [arc, mem] and out[-1][1] == a:
            out[-1][1] = b
        else:
            out.append([a, b, arc, mem])
    return [tuple(r) for r in out]


def main() -> int:
    sdk = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "ext/sce"
    arcs = libs(sdk)
    if not arcs:
        print(f"no SCE archives under {sdk}", file=sys.stderr)
        return 1
    ex = exe_words()
    index: dict[tuple, list[int]] = {}
    for i in range(len(ex) - KEY):
        index.setdefault(tuple(ex[i:i + KEY]), []).append(i)
    names = {a: n for a, _, n in disasm.functions()}
    at: dict[str, list[int]] = {}
    for a, n in names.items():
        at.setdefault(n, []).append((a - disasm.MAIN_VA) // 4)
    placed: dict[int, tuple[int, str, str]] = {}
    seen_libs: set[str] = set()
    for lib in arcs:
        if lib.is_relative_to(sdk / "x252") or lib.is_relative_to(sdk / "x250"):
            if lib.name in seen_libs:
                continue  # the 2.5.2 copy of an SCE library supersedes the 2.5.0 one
            seen_libs.add(lib.name)
        for name, obj in members(lib):
            try:
                units = text_units(obj)
            except Exception:
                continue
            for w, funcs in units:
                # a body under KEY words is looked up by its function's name in the exe
                head = [n for o, n in funcs if o == 0]
                cand = index.get(tuple(w[:KEY]), ()) if len(w) >= KEY else at.get(head[0], ()) if head else ()
                for i in cand:
                    a = disasm.MAIN_VA + 4 * i
                    # short generic bodies recur in game code; the exe's own symbols confirm the object
                    if ex[i:i + len(w)] == w and all(names.get(a + o) == n for o, n in funcs):
                        if a not in placed:
                            placed[a] = (a + 4 * len(w), lib.name, name)
    rows = sorted(placed.items())
    tus = [l.split("\t")[:4] for l in (ROOT / "config/tus.tsv").read_text().splitlines()[1:]]
    tus = [(int(a, 16), int(b, 16), c) for a, b, c, _ in tus]
    sym_rows = symbol_rows(arcs, [(a, b) for a, b, c in tus if c in ("sdk", "lib")], rows, disasm.functions())
    with (ROOT / "config/sdk.tsv").open("w") as f:
        f.write("start\tend\tarchive\tmember\tbasis\n")
        for a, (b, l, m) in rows:
            f.write(f"{a:08X}\t{b:08X}\t{l}\t{m}\tbytes\n")
        for a, b, l, m in sym_rows:
            f.write(f"{a:08X}\t{b:08X}\t{l}\t{m}\tsymbols\n")
    # coverage of each tus.tsv category by matched objects
    st = [t[0] for t in tus]
    cov: dict[str, int] = {}
    for a, (b, _, _) in rows:
        for x in range(a, b, 4):
            k = bisect_right(st, x) - 1
            c = tus[k][2] if k >= 0 and x < tus[k][1] else "outside"
            cov[c] = cov.get(c, 0) + 4
    tot: dict[str, int] = {}
    for a, b, c in tus:
        tot[c] = tot.get(c, 0) + b - a
    print(f"{len(rows)} objects placed by bytes, {len(sym_rows)} runs placed by symbols")
    for c in sorted(set(tot) | set(cov)):
        print(f"{c:8} {cov.get(c, 0):8} / {tot.get(c, 0):8} bytes covered by SDK objects")
    return 0


if __name__ == "__main__":
    sys.exit(main())
