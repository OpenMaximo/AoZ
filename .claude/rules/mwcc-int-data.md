---
paths:
  - "src/game/{BGCollision.cpp,ClockworkMaximo.cpp,EntityBaseClass.cpp,Interface.cpp,PCutScenePlayer.cpp,PDynamicSplinePatch.cpp,PGfxEngine.cpp,PParticleBlowingLeaves.cpp,PParticleShockwaveRing.cpp,PSTAnim.cpp,PScrollingTrees.cpp,PZBufferFog.cpp}"
---

# CodeWarrior: integer data

- A byte store of `addiu t,zero,0x80` (not `-0x80`) writes an `unsigned char` member: retype it in the header.
- An address-taken local 8 bytes lower than ours is `__attribute__((aligned(16)))`.
- `pcpyld v0,v0,$zero` puts a value in the high half: `(u_long128)0x3F80...0000` as a 128-bit literal; a `ULL` literal fills the low half.
- `lq`/`sq` pairs outside the save area are `*(u_long128 *)dst = *(u_long128 *)src`.
