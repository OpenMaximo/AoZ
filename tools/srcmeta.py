"""Per-source compiler selection and annotation parsing.

Game code is MW CodeWarrior PS2 C++ at `-O4,p` (optimize for speed).
Scheduling and register use of 0x19A730 PWorld::InitFrustrum match `-O4`
(`-O2` leaves delay slots empty). The `p` comes from float literals: `-O4,p`
builds a non-round literal inline (`lui`/`ori`/`mtc1`) where `-O4` loads it
from the gp-relative pool, and the original builds them inline in 87 game
files and pools one literal in one file (`tools/fltscan.py`).

A source overrides the defaults with comment lines within its first four
lines:

    // COMPILER: mwcps2-3.0-011126
    // FLAGS: -inline off

`// FUNCTION: 0xADDR NAME` above a definition claims a matched function;
`// DRAFT: 0xADDR NAME` claims an unmatched draft kept under
`#ifdef NONMATCHING`.
"""

from __future__ import annotations

import re
from pathlib import Path

DEFAULT_COMPILER = "mwcps2-3.0.3-020716"
# Exceptions off: frameless `j` tail calls match only without EH tables, and a
# regression over every tag found no function that needs them on.
DEFAULT_FLAGS = ["-O4,p", "-Cpp_exceptions", "off", "-I${SOURCE}/include", "-I${SOURCE}/src/game"]
ROOT = Path(__file__).resolve().parent.parent
INCLUDE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)
INCDIRS = (ROOT / "src/game", ROOT / "include")
TAG = re.compile(r"^\s*//\s*(FUNCTION|DRAFT):\s*(0x[0-9A-Fa-f]+)(?:\s+(\S+))?")


def header(src: Path) -> dict[str, str]:
    out = {}
    for line in src.read_text(errors="replace").splitlines()[:4]:
        m = re.match(r"\s*//\s*(COMPILER|FLAGS):\s*(.*)", line)
        if m:
            out[m.group(1)] = m.group(2).strip()
    return out


def compiler(src: Path) -> str:
    return header(src).get("COMPILER", DEFAULT_COMPILER)


def flags(src: Path) -> list[str]:
    """mwccps2 options for src; `${SOURCE}` is the tree root as rbit shows it to the compiler."""
    return [*DEFAULT_FLAGS, *header(src).get("FLAGS", "").split()]


def headers(src: Path, seen: set[Path] | None = None, base: Path | None = None) -> set[Path]:
    """Every quoted header src reaches, resolved from base (default: src's directory).

    rbit copies only declared inputs into a compile, and ninja recompiles a
    source only when an input changes, so both need the full header set."""
    seen = set() if seen is None else seen
    for name in INCLUDE.findall(src.read_text(errors="replace")):
        for d in (base or src.parent, *INCDIRS):
            h = d / name
            if h.is_file():
                h = h.resolve()
                if h not in seen:
                    seen.add(h)
                    headers(h, seen)
                break
    return seen


def tags(src: Path) -> list[tuple[str, int, str | None, int]]:
    """(kind, address, name, line) for each FUNCTION/DRAFT tag in src."""
    out = []
    for i, line in enumerate(src.read_text(errors="replace").splitlines(), 1):
        m = TAG.match(line)
        if m:
            out.append((m.group(1), int(m.group(2), 16), m.group(3), i))
    return out
