---
paths:
  - "src/game/{CameraFollow.cpp,PMat4.cpp,PParticleSystem.cpp,PShadowBuffer.cpp,Player.cpp}"
---

# CodeWarrior: float registers

- `x *= -1.0f` gives `mul.s x,x,c`, `x = x * -1.0f` gives `mul.s x,c,x`; a constant operand order otherwise wrong takes `float fK = -1.0f;`.
- Float arguments loaded in reverse order take a named local for one literal; try each literal, alone and both.
- A value converted into `f1` and stored second is a float local assigned before the first store.
- `a + K * b` whose product loads first (b, K, then a) but adds `add.s a, a, p`: `float t = K * b; t = a + t;` (CameraFollow AddTwistEffect; `K * b + a` leaves the add operands swapped, `a + K * b` loads a first).
- Permuted accumulators take one declaration in register order and chained inits: `fMinX = fMinY = fMinZ = 32767.0f;`.
