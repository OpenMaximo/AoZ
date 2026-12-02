---
paths:
  - "src/game/{ClockworkPuncher.cpp,EffectAPI.cpp,EntityAllocator.cpp,Interface.cpp,MaximoMain.cpp,PCutScenePlayer.cpp,PMNode.cpp,PSkeleton.cpp}"
---

# CodeWarrior: new and inline construction

- `__nw__FUi`, a null test and a ctor call are one `p = new X;`; a shell `class X { public: X(); char _pad[0x290]; };` suffices.
- `new T` whose inline ctor stores reload a spilled pointer: `if ((node = __nw__FUi(n)) != 0) { char *volatile pThis = (char *)node; ...; node = pThis; }`.
- Vtable stores name the bare symbol (`__vt__6PMNode`), never the `%lo` offset added.
- `PResource`, `PMNode` and `PMeshNode` have no `__ct__` symbol: give inline-ctor shells and write `new PMeshNode;`.
