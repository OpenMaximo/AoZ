---
paths:
  - "src/game/{ClockworkMaximo.cpp,PDynamicBuffer.cpp,Player.cpp,ZinShellExplosion.cpp}"
---

# CodeWarrior: bool tests

- Unsigned `sltu v0,$zero,x; xori 1` is `bool b = !(x > 0); if (!b)`; `x == 0` gives `xor`/`sltiu`.
- `sltu; xori 1; beqz` on a byte flag is `if ((x != 0) ^ 1)`; `!x` gives `bnez`.
- `a1 = 0; movz a1,one,p` is `f(p ? false : true)`.
- `sltu; andi 0xFF` then `andi; xor; sltiu` under a branch is one `bFlag = st != 0 && (st->m & 0x40) == 0;`.
