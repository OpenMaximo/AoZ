# CodeWarrior: bool flags and results

- `daddiu r,$zero,1` (64-bit) for a flag is a `bool` local: `bool f; f = true; if (!f)`. `int`, pointer and `long` flags give `addiu`; `f == 0` adds `andi 0xFF` (`ReadData` in `PCDFile.cpp`). If the flag's register holds a pointer in one block, a separate pointer local there shares it (`Player::AnimationViewer`). `tools/permute.py FILE 0xADDR` tries this respelling.
- A callee whose callers test it with a bare `beqz v0` or mask it `& 0xFF` returns `bool`; callers write `if (F(...))`, since `F() != 0` adds `andi 0xFF`, and an `int` return of a bool local adds it at the return (`BuildCollisionArray`).
- A caller accumulating such results (`daddiu s0,zero,1`, then `and; andi 0xFF`) is `bool bAll = true; ... bAll &= p->Hide(); return bAll;` in a `bool` function (`Peddler::HideItems`).
- An unsigned `sltu v0,$zero,x; xori 1` is `bool b = !(x > 0); if (!b)`; `x == 0` gives `xor`/`sltiu` (`PDynamicBuffer::Open`).
- A byte flag tested `sltu v1,$zero,x; xori v1,1; beqz v1` in a branchy body is `if ((x != 0) ^ 1)`; `!x` gives `bnez` (`ZinShellExplosion::Execute`).
- `a1 = 0; movz a1,one,p` is `f(p ? false : true)`; `!p` and `p == 0` give `sltu`/`movn` (`Player::SetFlyingShield`).
- `sltu v0,$zero,p; andi a0,v0,0xFF`, then under a branch `andi; xor; sltiu`, is one `&&` into the bool: `bFlag = st != 0 && (st->m_unk108 & 0x40) == 0;` (`ClockworkMaximo::DetermineNewState`).
- `li K; bne x,K; daddu v0,zero,zero`, then `b` over `li v0,1`, is `int r; if (n == 3) { r = 1; } else { r = 0; } return r;`; `return n == 3;` gives `xori`/`sltiu` (`Innocent::IsEnemyReady`).
- A trailing `andi v0,0xFF` on a `bool`/`unsigned char` return comes from an `int ret` set in the arms (`ClockworkMaximo::InBlockableState`).
