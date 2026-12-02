---
paths:
  - "src/game/{BGCollision.cpp,Camera.cpp,MathAPI.cpp,PZBufferFog.cpp}"
---

# CodeWarrior: float operations

- One `abs.s` is the intrinsic `__s_abs(f)`; `fabsf` and a ternary give a call or a branch.
- `mula.s`/`madd.s`/`msub.s` come from one sum-of-products expression; a temporary per product gives `mul.s` + `add.s`.
- `fptodp`, `_dpfgt` and other soft-double calls are C `double` arithmetic (`1.0f - dot > 1e-6`); never call them by hand.
- A parameter scaled where `mul.s` writes `f12` is scaled in place: `fDensity *= 0.9f;`.
