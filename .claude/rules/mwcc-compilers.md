---
paths:
  - "src/game/{EntityManager.cpp,IOPTransactionManager.cpp,MemoryManager.cpp,PArray.cpp,PCrystalizeFx.cpp,PCutScenePlayer.cpp,PDisplayList.cpp,PDynamicSplinePatch.cpp,PAnimFrame.cpp,audioDec.c,sound.c,PFrozenFx.cpp,PIOPFile.cpp,PList.cpp,PMNode.cpp,PScrollingTrees.cpp,PSound.cpp,PWorld.cpp,Timing.cpp}"
---

# CodeWarrior: compiler versions

- `mwcps2-3.0-011126` pads short loops (`slti; nop; bnez; nop`) and builds `(char *)&g + N` at run time; typed members fold.
- `mwcps2-3.0.1-020123` emits the extra short-loop and `c.lt.s`->`bc1f` nops the default build drops (PAnimFrame, audioDec, sound.c); `src/scratch/cmpver.py FILE BUILD -v` lists the matches a switch loses and the drafts it gains.
- A file's `// COMPILER:` covers every function: scan all its tags with `src/scratch/pragmascan.py` before switching.
- A per-pass `sll i,2` where ours keeps a byte offset needs `#pragma opt_strength_reduction off`.
