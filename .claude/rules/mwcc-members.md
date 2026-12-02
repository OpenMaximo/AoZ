---
paths:
  - "src/game/{CameraDebug.cpp,Font.cpp,Interface.cpp,PMeshNode.cpp,PObjectDisplayList.cpp,PParticleManager.cpp,PSTAnim.cpp,PZBufferFog.cpp}"
---

# CodeWarrior: members

- Member ctors run in declaration order: `sceVu0UnitMatrix(this+off)` before other member ctors is an identity-matrix member there.
- A list at a fixed offset is a real `PArray` member, not `char[0x10]` cast to a pointer; `lui at,1; addu at,base,at` is a member past offset 0x8000.
- `(T *)((char *)this + N)` is computed once into a saved register; `char m_unkN[size];` used as `(T *)m_unkN` is recomputed before each call.
- `addu v1,s1(this),s0(off)` is a real member array `m_unk208C[i]`, not a byte-offset cast.
- `addiu a0,v1,0x10` then `0x10(a0)`/`0x18(a0)` is a local pointer to a member array: `float (*pBox)[4] = p->m_box;`.
