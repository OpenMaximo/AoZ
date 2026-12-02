# CodeWarrior: member access

- `(T *)((char *)this + N)` is computed once into a saved register; `char m_unkN[size];` used as `(T *)m_unkN` is recomputed before each call.
- `addu v1,s1(this),s0(off)` is a real member array `m_unk208C[i]`, not a byte-offset cast.
- `addiu a0,v1,0x10` then `0x10(a0)`/`0x18(a0)` is a local pointer to a member array: `float (*pBox)[4] = p->m_box;`.
- A raw cast (`((float *)pCam)[2]`) can swap FP registers; use the declared members.
