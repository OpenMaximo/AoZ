# CodeWarrior: integer compares

- `slti $at,x,N; bnez $at` is `x > N-1` (unsigned: `x > 0x2FU`); `x >= N` uses an ordinary register.
- `sltu $at,end,x` is `x <= end`; `end >= x` uses `$v0`. An assert message spells the compare used.
- `bne a1,v1` against our `bne v1,a1` is operand order: `arg0 == p->m` versus `p->m == arg0`.
- `% 2` vs `& 1`, signed vs unsigned, `for` vs `while`, and `(unsigned)(x - a) <= n` vs `< n + 1` compile differently; the original's `sltiu` immediate tells which.
