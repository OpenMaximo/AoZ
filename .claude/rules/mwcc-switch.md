# CodeWarrior: switch

- A compare-chain `switch` tests cases in reverse source order and lays out bodies in source order.
- `beq B; beq A; b skip` is `switch (x) { case A: case B: ... }`.
- `beqz` into the body plus an unthreaded `b` to the epilogue is a one-case `switch (x) { case 0: ...; break; }`.
- A taken arm `b` over a `nop` to `ld ra` is `switch (x) { case 1: return ...; } return 1;`.
