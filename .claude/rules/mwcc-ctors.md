---
paths:
  - "src/game/{CEifFile.cpp,EffectAPI.cpp,LiftOperator.cpp,PFireTexture.cpp,PParticleSystem.cpp,PShadowBuffer.cpp,PShadowVolume.cpp,PTextureManager.cpp,Rain.cpp,WoodenChest.cpp}"
---

# CodeWarrior: constructors and destructors

- `this` spilled at entry and reloaded before each access: `Cls *__ct__...(Cls *volatile pThis, ...)`, never aliased into a plain local.
- `this` spilled to `0x1C(sp)` is a member whose type declares a dtor; a subobject dtor call with `a1 = -1` destroys it (bases get 0): `PArray m_array;`, not `: public PArray`.
- Derived ctor: `Rain::Rain() : EntityBaseClass((LoadClass)5, 0) { ... }`, no explicit vtable store; an empty `virtual ~T()` body emits the vtable store and base dtor call.
- A real dtor body (`~CEifFile() { Cleanup(); }`) gets its null test, delete flag and `__dl__FPv` from the compiler.
