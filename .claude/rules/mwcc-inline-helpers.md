# CodeWarrior: known inline helpers

- A search loop with `b` over `nop` to a shared exit and `p = 0` after is a `static inline` finder: `return node;` in the loop, `return 0;` after.
- The LCG `seed * 0x343FD + 0x269EC3` scaled to a range is `fMin + fRange * ParticleRand01(seed)` from `PRandom.h`.
- GS pairs whose `v0`/`v1` swap go through `inline void SetGsRegPair(void *p, long long data, long long reg)`.
- A register swap surviving every spelling can be TU size: `tools/sizescan.py MAX STEP FILE`.
