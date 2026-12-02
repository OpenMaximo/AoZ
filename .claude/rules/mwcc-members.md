# CodeWarrior: member layout

- Member ctors run in declaration order: `sceVu0UnitMatrix(this+off)` before other member ctors is an identity-matrix member there.
- A spill slot holding `this+N` before two inline ctor calls is one nested member `struct { PMat4 a; PMat4 b; } m_unk40;`.
- A list at a fixed offset is a real `PArray` member, not `char[0x10]` cast to a pointer.
- `lui at,1; addu at,base,at` is a member past offset 0x8000.
