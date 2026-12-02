---
paths:
  - "src/game/{ClockworkMaximo.cpp,EffectAPI.cpp,PGrimReaperCape.cpp,Player.cpp,TriggerSystem.cpp,WoodenChest.cpp}"
---

# CodeWarrior: switch

- A compare-chain `switch` tests cases in reverse source order and lays out bodies in source order.
- `beq B; beq A; b skip` is `switch (x) { case A: case B: ... }`; `beqz` into the body plus an unthreaded `b` to the epilogue is a one-case `switch (x) { case 0: ...; break; }`.
- A taken arm `b` over a `nop` to `ld ra` is `switch (x) { case 1: return ...; } return 1;`.
- `beq x,1 -> body; nop; b exit` with `daddu v0,0` in the slot is `switch (x) { case 1: ... } return 0;`.
- An arm ending in `b` to a shared flag label with a `nop` slot sets the flag only at the label: `goto setFx;`.
