---
paths:
  - "src/game/{EntityBaseClass.cpp,EntityManager.cpp,GsUtils.cpp,MemoryManager.cpp,MemoryPool.cpp,PGfxEngine.cpp,Timing.cpp}"
---

# CodeWarrior: globals and statics

- A global reached by `lui`/`addiu` needs a complete type over 8 bytes (`char _pad[0x10];`); smaller ones go gp-relative.
- An access into a global is its offset from the symbol (`gGfxEng + 0x154F00`), never the low half shown.
- A runtime-built address beside a folded one is two expressions: `(char *)((int)&g + N)` and `(char *)&g + N`.
- A `STB_LOCAL` function is `static` in its file; MWCC then keeps argument registers live across calls to it.
- An already-mangled name declared without `extern "C"` is mangled again.
