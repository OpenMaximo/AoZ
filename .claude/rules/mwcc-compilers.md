---
paths:
  - "src/game/{EntityManager.cpp,IOPTransactionManager.cpp,MemoryManager.cpp,PArray.cpp,PCrystalizeFx.cpp,PCutScenePlayer.cpp,PDisplayList.cpp,PDynamicSplinePatch.cpp,PFrozenFx.cpp,PIOPFile.cpp,PList.cpp,PMNode.cpp,PScrollingTrees.cpp,PSound.cpp,PWorld.cpp,Timing.cpp}"
---

# CodeWarrior: compiler versions

- `mwcps2-3.0-011126` pads short loops (`slti; nop; bnez; nop`) and builds `(char *)&g + N` at run time; typed members fold.
- A file's `// COMPILER:` covers every function: scan all its tags with `src/scratch/pragmascan.py` before switching.
- A per-pass `sll i,2` where ours keeps a byte offset needs `#pragma opt_strength_reduction off`.
