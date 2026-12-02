# CodeWarrior: constructors and destructors
- `this` spilled at entry and reloaded before each access: `Cls *__ct__...(Cls *volatile pThis, ...)`, never aliased into a plain local.
- `this` spilled to `0x1C(sp)`: a member whose type declares a dtor (`PArray m_unk70;`) or a declared base dtor; never a manual `__ct__` call.
- Derived ctor: `Rain::Rain() : EntityBaseClass((LoadClass)5, 0) { ... }`, no explicit vtable store; an empty `virtual ~T()` body emits the vtable store and base dtor call.
- A subobject dtor call with `a1 = -1` destroys a member (bases get 0): `PArray m_array;`, not `: public PArray`.
