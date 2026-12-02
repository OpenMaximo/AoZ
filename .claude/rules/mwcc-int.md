# CodeWarrior: integer compares, masks and arithmetic

- `slti $at,x,N; bnez $at` is `x > N-1`; `x >= N` puts the result in an ordinary register (`TriggerSystem::ResetTrigger`). Unsigned: `sltiu $at,x,0x30` is `x > 0x2FU` (`Player::GetAbility`). Two variables: `sltu $at,end,x` is `x <= end`; `end >= x` uses `$v0` (`MemoryManager::Delete`).
- An assert message spells the compare used: `"i_distLinearPercent <= 100"` is `nPercent <= 100`; `< 0x65` uses `$v1` (`PSound::SetDistLinearPercent`).
- `bne a1,v1` against our `bne v1,a1` is the comparison's operand order: `arg0 == p->m` versus `p->m == arg0`.
- `% 2` versus `& 1`, signed versus unsigned locals, and `for` versus `while` change branch form and shifts.
- `ori v,$zero,0xFFFF` + `and` on a low-half store, where a plain `sh` would do, means a shifted high half was masked too: `d[1] = x >> 16; d[2] = x & 0xFFFF; d[3] = (y >> 16) & 0xFFFF;`. Try masking each `>> 16` store in turn (`sound.c`).
- `dsll32 r,r,N; dsrl32 r,r,N` on an int is a plain low-bit mask: `x & 0xFFFFFF` for N = 8 (`DecodeTextureHandle`).
- `bgez x` with `sra v,x,N` in its slot, then `addiu x,2^N-1; sra`, is signed `x / 2^N` (`PZBufferFog::Render`). Preceded by `sll v1,x,13; dsll32/dsra32 v0,x,13` it is `short n = (x * 0x2000) / 0x2000;` (`PZBufferFog::Init`).
- A byte store of `addiu t,zero,0x80` (not `-0x80`) writes an `unsigned char` member: retype it in the header, not by a cast at the store (`PZBufferFog::m_unk1350`).
- An address-taken local 8 bytes lower than ours is 16-byte aligned: `T *p __attribute__((aligned(16)));` (`PGfxEngine::SetTexture`).
- `pcpyld rd,rs,rt` puts `rs` in the high half: `lui; dsll32; pcpyld v0,v0,$zero; sq` is `(u_long128)0x3F800000000000000000000000000000` (floats `{0,0,0,1.0f}`). `(u_long128)0x3F80000000000000ULL` fills the low half with no `pcpyld` (`PScrollingTrees::Create`); `pcpyld v,v,v` is the same value in both halves (`CreateFloor`).
- MW inlines `abs()`; where the original calls libc `abs` (`jal 0x122520`), a block-scope `int abs(int);` keeps the call.
