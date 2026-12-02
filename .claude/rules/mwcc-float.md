# CodeWarrior: float conversions and compares

- One `abs.s` is the intrinsic `__s_abs(f)` (no declaration); `fabsf` and a ternary give a call or a branch.
- `mula.s`/`madd.s`/`msub.s` come from one sum-of-products expression (`a.x * b.x + a.y * b.y + a.z * b.z`, `Camera::Dot`); a temporary per product gives `mul.s` plus `add.s`.
- `bltz v; srl; mtc1; cvt.s.w` then `andi 1; or; ...; add.s` is `(float)v` with `v` unsigned (`RequestCloserThanAttacking`).
- `c.le.s` against 2147483648.0f, `sub.s`, `cvt.w.s`, `or 0x80000000` is `(unsigned int)f` (`PSTAnim::Load`); followed by `sb` it is `(unsigned char)(unsigned int)f` (`PZBufferFog::Render`).
- A float passed straight to a `char` parameter converts without `dsll32/dsra32`; `(char)(int)f` adds the pair (`Interface::DisplayFadeRectangle`).
- A colour packed with `cvt.w.s; mfc1; andi 0xFF; dsll N; or` is `((unsigned long long)(unsigned char)(int)f) << N` per channel; `(int)f & 0xFF` adds the shift pair (`PFlashScreen::Render`).
- `fptodp`, `_dpfgt`, `_dpfge` and other soft-double calls are `double` arithmetic in C: a float `printf` argument promotes itself, and a 64-bit literal in `a1` before `_dpfgt` is a double constant (`if (1.0f - dot > 1e-6)`, `MathAPI::QuatSlerp`).
- A zero test `c.eq.s $f1,$f0` naming the loaded value first is a bare `if (f)` / `&& f`; `f != 0.0f` and `0.0f == f` put the zero first (`FontNode::Render`).
- `mtc1 $zero,$fN` hoisted above unrelated stores, then compared, is `float fZero = 0.0f;` shared by a store and the test (`PlingEffect` ctor).
- `(1.0f > f) ? 1.0f : f` gives `c.le.s`/`bc1t`; `(f < 1.0f) ? ...` gives `c.lt.s`/`bc1f` (`Bridge::LeanOnSides`).
- A 0..1 clamp testing `f < 1.0f` twice (`c.lt.s`, `c.le.s fMin,0`, a second `c.lt.s` in the positive arm) is `MAX(MIN(f, 1.0f), 0.0f)` from `MinMax.h`; `if`s or a helper miss by 1-95 words (`PZBufferFog::SetDensity`, `PGrid::Animate`).
- A parameter scaled where `mul.s` writes `f12` is scaled in place: `fDensity *= 0.9f;` (`PParticleFog::FrustrumTest`).
