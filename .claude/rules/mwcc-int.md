---
paths:
  - "src/game/{PTextureManager.cpp,PZBufferFog.cpp,sound.c}"
---

# CodeWarrior: integer arithmetic

- `ori v,$zero,0xFFFF` + `and` on a low-half store means a `>> 16` store was masked too: `d[3] = (y >> 16) & 0xFFFF;`.
- `dsll32 r,r,N; dsrl32 r,r,N` is a plain mask: `x & 0xFFFFFF` for N = 8.
- `bgez x` with `sra` in its slot, then `addiu x,2^N-1; sra`, is signed `x / 2^N`.
- `sll; dsll32/dsra32` by 13 before that sequence is `short n = (x * 0x2000) / 0x2000;`.
