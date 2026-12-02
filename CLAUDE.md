# CLAUDE.md

Byte-for-byte matching decompilation of Maximo: The Army of Zin (PS2, SLUS-20722). `ninja` ending in `build/SLUS_207.22: OK` is the only acceptable build. The ISO, `original/` and anything extracted from them stay out of git; `tools/setup.py IMAGE.iso|.chd` prepares a fresh checkout.

- Only game code is decompiled. SDK (`sdk/*.c` in `config/tus.tsv`) and third-party code come from original objects; `tools/progress.py` counts game code alone.
- Compiler: `mwccps2` package `mwcps2-3.0.3-020716`, `-O4`, C++. `// COMPILER:` / `// FLAGS:` in a source's first four lines override it.
- Files are `src/game/<File>.cpp`, named by the executable's `__FILE__` strings; `config/tus.tsv` maps addresses to files. Functions keep address order.
- `// FUNCTION: 0xADDR MANGLED` marks a match, `// DRAFT: 0xADDR MANGLED` compiling non-matching code with a one-line note. `tools/link.py` places only matching bytes.
- `.venv/bin/python tools/fncmp.py [-q] [--as REAL] FILE 0xADDR` compares one function (exit 0 = MATCH; `--as` scores a scratch copy); after a header edit recheck every FUNCTION using it. `tools/draft.py` and `tools/disasm.py` take `0xADDR`.
- Compiles run through `rbit build` (ReproBit, Docker runner) from the projects `tools/configure.py` writes; `fncmp.py` compiles one file alone in a scratch rbit project (`tools/rbitproj.py`).
- `wc`, `cat`, `xargs` and `grep` without a file list wait on stdin: pass `< /dev/null`. Scratch goes in `src/scratch/` (gitignored).
