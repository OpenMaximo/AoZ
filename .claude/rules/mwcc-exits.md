---
paths:
  - "src/game/{EntityBaseClass.cpp,PCDFile.cpp,PGfxEngine.cpp,PGrid.cpp,Tinker.cpp}"
---

# CodeWarrior: exits and returns

- A `nop` exit-branch slot where ours holds call setup needs `return;` after the final call.
- `beq x,K` to a shared `addiu v0,1` with a `nop` slot is `if (a && x != K) { ...; return 0; } return 1;`.
- An early `return 0;` inside a retry loop, not `goto done;`, gives the `b` past the exit `nop`.
- An exit leaving `v0` unset after `sb v0; lbu v0` is a bare `return;` in a function returning that member.
