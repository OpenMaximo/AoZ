---
paths:
  - "src/game/{ClockworkMaximo.cpp,FileSys.cpp,PCutScenePlayer.cpp,PIOPFile.cpp,PMNode.cpp}"
---

# CodeWarrior: delete and virtual calls

- `delete p` testing `p` twice deletes a class with an inline `~T() {}`; a call through vtable +8 with `a1 = 1` is `delete p;` on a virtual dtor, with no explicit `if`.
- A pointer reset the null test skips is inside the guard: `if (p != 0) { delete p; p = 0; }`.
- `lw t9,0(a0); lw t9,N(t9); jalr t9` is a virtual call to virtual `(N - 8) / 4` in declaration order: `((View *)this)->Method(args)` (`tools/vtable.py CLASS`).
- A member that never reads `a0` is `static`; a member whose asm returns a value gets that return type in the header.
