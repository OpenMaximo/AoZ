#!/usr/bin/env python3
"""Write build.ninja: compile every source, link `main`, pack the ELF, verify SHA-1.

Sources are src/**/*.cpp and src/**/*.c. Each compiles with the compiler and
flags srcmeta.py selects (MW CodeWarrior PS2 at -O4 unless the source's
header says otherwise), as a step of the one ReproBit project rbitproj.py writes;
ninja runs `rbit build` on it. The final step prints `build/SLUS_207.22: OK` only
when the rebuilt executable's SHA-1 equals config/SLUS_207.22.sha1.
"""

from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import rbitproj  # noqa: E402
import srcmeta  # noqa: E402


def write_symbol_map(out: Path) -> None:
    """Write the original's sized functions as `ADDR SIZE NAME` lines, the map `rbit score`
    carves each step's functions from; unchanged text keeps the file's mtime."""
    rows = (l.split("\t") for l in (ROOT / "config/symbols.tsv").read_text().splitlines()[1:])
    text = "".join(f"{r[1]} {int(r[2]):X} {r[7]}\n" for r in rows if r[3] == "STT_FUNC" and int(r[2]) > 0)
    out.parent.mkdir(parents=True, exist_ok=True)
    if not out.exists() or out.read_text() != text:
        out.write_text(text)


def main() -> int:
    py = ".venv/bin/python"
    srcs = sorted(p for ext in ("*.cpp", "*.c") for p in (ROOT / "src").rglob(ext) if "scratch" not in p.relative_to(ROOT).parts)
    lines = [
        "ninja_required_version = 1.10",
        f"py = {py}",
        "rule rbit",
        "  command = rbit -q build $home",
        "  description = RBIT $home",
        "  restat = 1",
        "rule link",
        "  command = $py tools/link.py build/main.bin $pairs",
        "  description = LINK $out",
        "rule pack",
        "  command = $py tools/elfpack.py pack $in $out",
        "  description = PACK $out",
        "rule check",
        "  command = $py tools/check.py $in && touch $out",
        "  description = CHECK $in",
    ]
    objs, pairs = [], []
    allhdrs: set[str] = set()
    steps: list[str] = []
    ins: list[str] = []
    tools: set[str] = set()
    ref = ("original/extracted/SLUS_207.22", "build/symbol_addrs.txt")
    write_symbol_map(ROOT / ref[1])
    for s in srcs:
        rel = s.relative_to(ROOT)
        hdrs = sorted(h.relative_to(ROOT) for h in srcmeta.headers(s))
        allhdrs.update(map(str, hdrs))
        tools.add(srcmeta.compiler(s))
        o = str(rbitproj.obj(s).relative_to(ROOT))
        steps.append(rbitproj.step(s, rel, hdrs, ref))
        ins += [str(rel), *map(str, hdrs)]
        objs.append(o)
        pairs.append(f"{o}:{rel}")
    rbitproj.write(ROOT, tools - {srcmeta.DEFAULT_COMPILER}, steps, {})
    lines += [f"build {' '.join(objs)}: rbit reprobit.toml | {' '.join(sorted(set(ins)))}",
              "  home = ."]
    # Unmatched units keep the original bytes, read from the executable tools/setup.py extracts.
    deps = "original/extracted/SLUS_207.22 config/units.tsv config/symbols.tsv config/relocs.tsv tools/link.py"
    lines += [
        f"build build/main.bin build/link.tsv: link {' '.join(objs)} | {deps}",
        f"  pairs = {' '.join(pairs)}",
        "build build/SLUS_207.22: pack build/main.bin | config/elf_layout.json tools/elfpack.py",
        "build build/SLUS_207.22.ok: check build/SLUS_207.22 | config/SLUS_207.22.sha1",
    ]
    default = ["build/SLUS_207.22.ok"]
    # SCE archives are user-supplied (never committed); with them present the build also
    # verifies that every located library member is linked unchanged.
    if (ROOT / "ext/sce").is_dir():
        lines += [
            "rule sdklink",
            "  command = $py tools/sdklink.py > build/sdk_link.log",
            "  description = SDKLINK verify library members",
            "build build/sdk_link.tsv: sdklink | config/sdk.tsv tools/sdklink.py tools/sdkmatch.py",
        ]
        default.append("build/sdk_link.tsv")
    # Compiler and flags come from each source's `// COMPILER:` / `// FLAGS:` header, so an
    # edited source regenerates build.ninja before ninja compiles it with stale arguments.
    lines += [
        "rule configure",
        "  command = $py tools/configure.py",
        "  description = CONFIGURE",
        "  generator = 1",
        "build build.ninja: configure | tools/configure.py tools/srcmeta.py tools/rbitproj.py "
        + " ".join([*(str(s.relative_to(ROOT)) for s in srcs), *sorted(allhdrs)]),
    ]
    lines.append("default " + " ".join(default))
    (ROOT / "build.ninja").write_text("\n".join(lines) + "\n")
    print(f"configure: {len(srcs)} sources")
    return 0


if __name__ == "__main__":
    sys.exit(main())
