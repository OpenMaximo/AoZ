---
paths:
  - "src/game/{FogTrigger.cpp,MemoryCard.cpp,PLightManager.cpp,PParticleManager.cpp,PParticleTexture.cpp,Peddler.cpp,RainTrigger.cpp,Shield.cpp}"
---

# CodeWarrior: inline helpers

- A repeated expression is an inlined accessor: give each copy its own `{ }` block with fresh locals.
- A null test repeated inside a null-checked block is an inline helper's own check: `if (p != 0 && pMgr->IsValid(p))`.
- A value landing in the wrong register under every spelling is copied first: `signed char n = nVal;`, as an inline parameter does; failing that it can be TU size: `tools/sizescan.py MAX STEP FILE`.
- `beqz a; lw default; b; nop; daddu a,default` is `inline int Pick(int a, int b) { if (a != 0) return a; return b; }`.
- A search loop with `b` over `nop` to a shared exit and `p = 0` after is a `static inline` finder: `return node;` in the loop, `return 0;` after.
