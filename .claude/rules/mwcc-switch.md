# CodeWarrior: switch forms

- A compare-chain `switch` tests cases in reverse source order and lays out bodies in source order: a chain 4, 3, 0xD, 2, 1, 0 is `case 0: case 1: case 2: case 0xD: case 3: case 4:` (`ClockworkMaximo::InBlockableState`, `PGrimReaperCape::SetAnimation`).
- `if (x == A || x == B)` emitted as `beq B; beq A; b skip` is `switch (x) { case A: case B: ... }` (`WoodenChest::HaveKeys`).
- A guard compiled as `beqz`/`beq` into the body plus an unthreaded `b` to the epilogue is a one-case `switch (m_unk250) { case 0: ...; break; }`; an `if` threads it into one `bnez` (`Player::GuardHitMove` and the Player.cpp state moves).
- A two-way return whose taken arm is `b` over a `nop` slot to `ld ra` is `switch (x) { case 1: return ...; } return 1;`; `if/else` puts `ld ra` in the slot (`TriggerSystem::ConditionCheck`).
- `beq x,1 -> body; nop; b exit` with `daddu v0,0` in the `b` slot is `switch (x) { case 1: ... } return 0;` (`Player::IsMidasActive`).
- Tests -2, 0, -1 with bodies laid out -1 then -2 is `switch (x) { case -1: ...; case 0: break; case -2: ...; }`. An out-of-line zero arm in a clamp is `if (lim > 0.0f) {...} else { v = 0.0f; }`.
- A case arm whose conditional call ends in `b` to a shared flag-setting label with a `nop` slot sets the flag only at the label: `if (p[0xB] != 0) { Call(p[0xB]); } goto setFx;` (`Player::OnAttackEvent`).
- In a `switch` default, a guard like `else if ((m_unk160 != 0) ^ 1)` (`CeilingDebris::Execute`).
