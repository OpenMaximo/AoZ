---
paths:
  - "src/game/{Bridge.cpp,PSound.cpp,Player.cpp,TriggerSystem.cpp,sound.c}"
---

# CodeWarrior: integer compares

- `slti $at,x,N; bnez $at` is `x > N-1` (unsigned: `x > 0x2FU`); `x >= N` uses an ordinary register.
- `sltu $at,end,x` is `x <= end`; `end >= x` uses `$v0`. An assert message spells the compare used.
