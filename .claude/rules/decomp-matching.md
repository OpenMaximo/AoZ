# Workers: matching a function

- A match is C++ the compiler turns into the original bytes. `fncmp.py`'s verdict line (`MATCH` or `DIFF N words`) is the count; counting `^!` lines is unreliable.
- Only instructions C cannot emit go in `asm { }`: VU0 macro ops (`lqc2`, `sqc2`, `v*`, `vcallms`, `qmtc2`, `qmfc2`, `ctc2`, `cfc2`) and COP0 (`mfc0`, `mtc0`, `sync.p`, `ei`, `di`). Such a function still counts; an asm body copying C-emittable instructions never does (`mwcc-asm.md`).
- Name the difference first (registers, order, extra move, `bnel`/`bne`, load type, constant-load order, argument order, return register), then search `.claude/rules/mwcc-*.md` for that asm pattern. Each entry there pairs an original asm pattern with the source that reproduces it and the function that proved it.
- Change one thing per `fncmp.py -q` run; keep a variant only when the count drops, and copy the best to `src/scratch/<job-id>/` before the next try.
- Stop after 8 attempts without progress; never repeat a variant a `// note:` lists.
- A callee's return type and arity follow its own asm and mangled name (`grep -rn NAME src include < /dev/null | head -5`).

## Finishing

- MATCH: the tag becomes `// FUNCTION: 0xADDR MANGLED` and the `// note:` goes.
- Otherwise the code keeps compiling under `// DRAFT: 0xADDR MANGLED` with one `// note:` giving the count, what differs and the variants tried. Uncompilable source breaks the build.
- After a body edit recheck the FUNCTION tag right after it; after a header or shared-inline edit recheck every FUNCTION in the file. Revert an edit that breaks one.
- Append one row per settled address to `build/results/<job-id>.tsv`: `0xADDR<TAB>MATCH|DRAFT|SKIP<TAB>words<TAB>file<TAB>note`.
