---
paths:
  - "src/game/{EntityAttackManager.cpp,Interface.cpp,PFlashScreen.cpp,PSTAnim.cpp,PZBufferFog.cpp}"
---

# CodeWarrior: float conversions

- `bltz; srl; mtc1; cvt.s.w` then `andi 1; or; ...; add.s` is `(float)v` with `v` unsigned.
- `c.le.s` against 2147483648.0f, `sub.s`, `cvt.w.s`, `or 0x80000000` is `(unsigned int)f`; then `sb` is `(unsigned char)(unsigned int)f`.
- A float passed to a `char` parameter converts without `dsll32/dsra32`; `(char)(int)f` adds them.
- A packed colour channel is `((unsigned long long)(unsigned char)(int)f) << N`; `(int)f & 0xFF` adds a shift pair.
