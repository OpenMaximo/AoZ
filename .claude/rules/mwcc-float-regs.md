---
paths:
  - "src/game/{PMat4.cpp,PParticleSystem.cpp,PShadowBuffer.cpp,Player.cpp}"
---

# CodeWarrior: float registers

- `x *= -1.0f` gives `mul.s x,x,c`, `x = x * -1.0f` gives `mul.s x,c,x`; a constant operand order otherwise wrong takes `float fK = -1.0f;`.
- Float arguments loaded in reverse order take a named local for one literal; try each literal, alone and both.
- A value converted into `f1` and stored second is a float local assigned before the first store.
- Permuted accumulators take one declaration in register order and chained inits: `fMinX = fMinY = fMinZ = 32767.0f;`.
