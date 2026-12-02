# OpenGNG

"GNG" stands for *Ghosts n' Goblins*, a series which the Maximo games are under.

OpenGNG's first project is to attempt decompilation of the sequel to "Maximo: Ghosts to Glory", being "Maximo: The Army of Zin", as it has complete debug symbols inside it, for the PS2.

You can take liberties and tooling code from xsyetopz/GodHand repository, including their .claude/agents/ definitions, and adjust to this repo. Same principle and live feed on unobscured port: match byte-for-byte using exact tooling and language standard they did. it is a 100% byte-match decompilation for the PS2, including following the exact code structure that the debug symbols give.

SLUS-20722.iso is in this repo. Dissect it if not already dissected. At the end of the day, users should only provide the .iso/.chd (that gets converted to .iso) of this exact game, because it needs to take assets from it. Everything else is handled.

## Building

Requirements: Python 3.11+, `ninja`, and Docker or Podman. The Metrowerks compiler runs under Wine in the `godhand-eecc:wine` image (built automatically from `tools/docker/wine.Dockerfile`), or under native Wine on x86 Linux. Converting a `.chd` image needs MAME's `chdman`.

```sh
python3 -m venv .venv && .venv/bin/pip install -r requirements.txt
.venv/bin/python tools/setup.py /path/to/SLUS-20722.iso   # or .chd
ninja                                                      # build/SLUS_207.22: OK
```

`tools/setup.py` only reads the disc image. A `.chd` is converted to `build/disc/<name>.iso`. The disc's files go to `original/extracted/`. The script stops unless `SLUS_207.22` matches `config/SLUS_207.22.sha1`, then writes the symbol and relocation tables to `build/info/` and generates `build.ninja`. Compiles run through [ReproBit](https://github.com/xsyetopz/reprobit-next) (`rbit` on `PATH`, with Docker): `tools/configure.py` writes `reprobit.toml` with one step per source; a source whose `// COMPILER:` names another package runs that package's `mwccps2.exe`, listed under `toolchain.tools`, and ninja runs `rbit build`. `rbit setup` installs the pinned decomp.me compiler packages recorded in `reprobit.lock`.

Progress: `.venv/bin/python tools/progress.py` reports game and SDK separately. A function counts as matched only when the linker placed compiled bytes equal to the original. SDK functions verified against original SCE library objects (`ext/sce/`, supplied separately, never decompiled) count as `library-object`. `tools/live.py` serves the live treemap on port 8722.
