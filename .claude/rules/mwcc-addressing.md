---
paths:
  - "src/game/{EntityBaseClass.cpp,EntityManager.cpp,PDynamicSplinePatch.cpp,PParticleRain.cpp,PScrollingTrees.cpp}"
---

# CodeWarrior: address arithmetic

- An `addu` whose operand order alone differs can flip with a cast on one operand.
- `sll` then `addu base,idx` (index computed first, base as first operand) is a reassigned temp: `unsigned int a = (unsigned int)i << 2; a = (unsigned int)this + K + a;` (EntityManager Get/SetItemCounter); one-expression spellings evaluate the first-written operand first.
- `addiu v1,base,K; addu v1,v1,i` (base first) is integer pointer arithmetic: `*(char *)((unsigned int)p + K + i)`.
- A load displacement that differs while registers agree reads the wrong member: fix the address first.
- A static `lw` followed by a fresh `lhu` of its low half from the same `$gp` slot is a union member read: `static union { unsigned int w; unsigned short h[2]; } v;` then `v.w` and `v.h[0]` (sound.c FlushIOPCommand; `*(unsigned short *)&v` and `(unsigned short)v` fold into the `lw` or take the address with `addiu`).
