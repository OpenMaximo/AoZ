---
paths:
  - "src/game/{Innocent.cpp,PMeshNode.cpp,Peddler.cpp,Player.cpp}"
---

# CodeWarrior: bool locals and returns

- `daddiu r,$zero,1` for a flag is a `bool` local; `int`/pointer/`long` give `addiu`, and `f == 0` adds `andi 0xFF`.
- A callee tested with a bare `beqz v0` or masked `& 0xFF` returns `bool`; callers write `if (F())`, as `!= 0` adds `andi`.
- `bool bAll = true; bAll &= p->Hide(); return bAll;` gives `daddiu s0,zero,1` then `and; andi 0xFF`.
- `li K; bne x,K; daddu v0,zero` then `b` over `li v0,1` is an `int r` set to 1 or 0 in both arms; `return n == K;` gives `xori`/`sltiu`.
