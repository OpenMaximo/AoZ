---
paths:
  - "src/game/{CameraDebug.cpp,ClockworkMaximo.cpp,ClockworkStalker.cpp,EntityManager.cpp,MemoryManager.cpp,PDynamicSplinePatch.cpp,sound.c}"
---

# CodeWarrior: instruction order

- Store order and local declaration order set instruction order; separate early returns or a duplicated tail replace a shared exit.
- A redundant select is kept: `n = m_x; if (n == 0 || nArg != n) { n = nArg; }`.
- `sw v0,m; lw a0,m` then field stores is `m_x = f(); p = (T *)m_x;`.
- A parameter masked in its own register is reassigned: `pMem = (void *)((unsigned int)pMem & 0x0FFFFFFF);`.
