# CodeWarrior: compiler versions

- Game code is `-O4,p`, exceptions off: write float literals plainly; no FLAGS line needed.
- `mwcps2-3.0-011126` pads short loops (`slti; nop; bnez; nop`) and builds `(char *)&g + N` at run time; typed members fold.
- A file's `// COMPILER:` covers every function: scan all its tags with `src/scratch/pragmascan.py` before switching.
- A per-pass `sll i,2` where ours keeps a byte offset needs `#pragma opt_strength_reduction off`.
