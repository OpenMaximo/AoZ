---
paths:
  - "src/game/{CameraDebug.cpp,CameraFollow.cpp,EnemyGenerator.cpp,EntityBaseClass.cpp,MemoryPool.cpp,PParticleFog.cpp,Shield.cpp}"
---

# CodeWarrior: call arguments

- Member arguments loaded out of order or via `a0` take a raw read on the later one: `*(unsigned int *)((char *)this + 0x328)`.
- A signedness cast on one argument also moves its load; try a raw read or cast on each.
- Values in `t0`..`t3` before `printf` are variadic arguments past `a3`: one per `%` specifier.
- MW inlines `abs()`; a block-scope `int abs(int);` keeps a libc call.
- A callee's return type and arity follow its own asm and mangled name; a wrong one shifts registers.
