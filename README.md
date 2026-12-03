# OpenMaximo: Army of Zin

A byte-matching decompilation of *Maximo: The Army of Zin* (PS2, USA, SLUS-20722). The goal is C++ source that the original compiler turns into the exact bytes of the game executable `SLUS_207.22`.

The repository holds source, tooling and address tables only. It holds no game data. The ISO and everything extracted from it stay out of git, and you must supply your own copy of the game. The repository's own code is licensed under MPL-2.0 (see `LICENSE`). That license does not cover the game, its data, or the Sony, Metrowerks and other third-party libraries.

## Requirements

- Python 3 with `venv`, and `ninja`.
- [ReproBit](https://github.com/xsyetopz/reprobit-next) (`rbit` on `PATH`) and a runner it supports for the Windows compiler, such as Docker. `rbit status` shows what is ready.
- `chdman` from MAME, only if your image is a `.chd`.
- Your own disc image of SLUS-20722 (`.iso` or `.chd`).

## Build

```sh
python3 -m venv .venv && .venv/bin/pip install -r requirements.txt
.venv/bin/python tools/setup.py /path/to/IMAGE.iso   # or IMAGE.chd
ninja
```

`tools/setup.py` only reads the image. A `.chd` is first converted to `build/disc/<name>.iso`. It extracts the disc files to `original/extracted/` and stops unless `SLUS_207.22` has the SHA-1 in `config/SLUS_207.22.sha1`. It then writes the symbol and relocation tables to `build/info/` and runs `tools/configure.py`.

`tools/configure.py` writes `build.ninja` and `reprobit.toml`. The toml has one compile step per source file, and ninja runs `rbit build` on it. Edit a source's `// COMPILER:` or `// FLAGS:` header, not the toml. `rbit setup` installs the compilers and pins them in `reprobit.lock`.

The build is correct only if `ninja` ends with:

```text
build/SLUS_207.22: OK
```

`tools/check.py` prints that line when the SHA-1 of the rebuilt executable equals `config/SLUS_207.22.sha1`.

## Compiler

`mwcps2-3.0.3-020716` (Metrowerks CodeWarrior for PS2) at `-O4`, as C++. A source overrides this with `// COMPILER:` or `// FLAGS:` in its first four lines.

## Layout

- `src/game/<File>.cpp`: game code, named by the `__FILE__` strings in the executable. Functions stay in address order.
- `config/tus.tsv`: maps addresses to files and to a category (`game`, `sdk`, `lib`).
- `config/units.tsv`, `symbols.tsv`, `relocs.tsv`, `elf_layout.json`: the executable's layout, used by `tools/link.py` and `tools/elfpack.py`.
- `include/`: shared headers.
- `tools/`: the scripts below.

## Matching

Each function carries a tag in its source:

- `// FUNCTION: 0xADDR MANGLED`: the function matches.
- `// DRAFT: 0xADDR MANGLED <note>`: the code compiles but does not match.

`.venv/bin/python tools/fncmp.py [-q] [--as REAL] FILE 0xADDR` compiles one file and compares one function with the original. Exit code 0 means MATCH. `tools/link.py` places compiled bytes into the executable only for functions tagged `// FUNCTION:` that match. Every other function keeps the original assembly, and that assembly never counts as matched.

Other helpers: `tools/disasm.py 0xADDR` prints the disassembly, and `tools/draft.py 0xADDR` prints an m2c draft (it needs m2c; set `M2C` to its path). See `CONTRIBUTING.md` for how to work on functions.

## SDK and Third-Party Code

Sony SCE libraries, newlib/libgcc and the CodeWarrior MSL runtime are never decompiled. Their code comes from original or rebuilt library objects:

- `tools/sdkmatch.py` finds each library member inside the executable and writes `config/sdk.tsv`.
- `tools/sdklink.py` checks that each placed member is linked unchanged and writes `build/sdk_link.tsv`.

You supply the SDK files under `ext/sce/`, which is gitignored. `tools/sdkmatch.py` reads archives from `ext/sce/x252/tlib_252/ee/lib/` and `ext/sce/x250/sce/ee/lib/` (Sony), `ext/sce/toolchain*/*.a` (ee-gcc newlib and libgcc, prebuilt or rebuilt by ReproBit) and `ext/sce/cw*/MSLGCC_PS2.LIB` (CodeWarrior runtime). When `ext/sce/` exists, `ninja` also runs `tools/sdklink.py`.

## Progress

![alt text](image.png)

```sh
.venv/bin/python tools/progress.py < /dev/null     # add --json to write build/progress.json
.venv/bin/python tools/live.py --port 8722         # live treemap at http://127.0.0.1:8722/
```

A game function counts as matched only when the linker placed compiled bytes equal to the original. `tools/progress.py` counts game code alone toward the match total and reports `lib` and `sdk` separately. In a run on 2026-12-03 it reported 2412 of 3166 game functions matched (365696 of 957484 bytes, 38.19%), with 650 more as drafts. It reads the last link, so run `ninja` first for a current figure.

`tools/live.py` shows progress for the committed `HEAD`, not the working tree.

## Contributing and License

See [CONTRIBUTING](./CONTRIBUTING.md). Code in this repository is under the Mozilla Public License 2.0 [LICENSE](./LICENSE).
