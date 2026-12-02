---
paths:
  - "src/game/{BGCollision.cpp,Debug.cpp,EntityBaseClass.cpp,EntityManager.cpp,FastMath.c,GsUtils.cpp,Interface.cpp,PCrystalizeFx.cpp,PDisplayList.cpp,PDynamicSplinePatch.cpp,PFrozenFx.cpp,PGfxEngine.cpp,PIOPFile.cpp,PMNode.cpp,PMeshNode.cpp,PMidasShieldRings.cpp,PParticleBlowingLeaves.cpp,PParticleBubbles.cpp,PParticleElectricity.cpp,PParticleEnergyStream.cpp,PParticleFire.cpp,PParticleGas.cpp,PParticleLiteExplosion.cpp,PParticleMovingFog.cpp,PParticleRain.cpp,PParticleSparks.cpp,PParticleSplineTrail.cpp,PParticleSpurt.cpp,PParticleTracers.cpp,PProjectileRipples.cpp,PRainSplatter.cpp,PScreenBlurFx.cpp,PSlideShow.cpp,PSound.cpp,PSpacePartitionTree.cpp,PTextureDmaChain.cpp,PTextureManager.cpp,PWaterTexture.cpp,PWorld.cpp,Timing.cpp,sound.c}"
---

# CodeWarrior: VU0 and COP0 asm

- MW `asm { }` takes C locals as operands and microprograms by name (`vcallms Vu0_Pt_In_MatrixBox`, declared `extern "C" void ...(void);`).
- The block holds only the uncompilable run plus the store consuming its register; float bits for `qmtc2` go in via `mfc1` in the block.
- `.word 0x4???C801` is `mfpc nCounter, 0`.
- Under `mwcps2-3.0-011126` bracket each block with `.set noreorder` / `.set reorder` to keep `vcallms` in place.
