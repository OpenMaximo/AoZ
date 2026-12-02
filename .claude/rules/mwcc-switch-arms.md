# CodeWarrior: switch arms

- `beq x,1 -> body; nop; b exit` with `daddu v0,0` in the slot is `switch (x) { case 1: ... } return 0;`.
- Tests -2, 0, -1 with bodies -1 then -2 is `case -1: ...; case 0: break; case -2: ...`.
- An arm ending in `b` to a shared flag label with a `nop` slot sets the flag only at the label: `goto setFx;`.
