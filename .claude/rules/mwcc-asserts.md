---
paths:
  - "src/game/{AnimSegmentTrigger.cpp,AnimTrigger.cpp,BGCollision.cpp,BattleArena.cpp,CBefEntityData.cpp,CEifInstance.cpp,CEifInstanceGroup.cpp,CamBox.cpp,CamCylinder.cpp,CamSphere.cpp,CameraCutscene.cpp,CeilingDebris.cpp,ClockworkMaximo.cpp,ClockworkReaper.cpp,CutCameraSetup.cpp,EntityAttackManager.cpp,EntityBaseClass.cpp,EntityManager.cpp,GsUtils.cpp,HolyGround.cpp,IOPTransactionManager.cpp,Innocent.cpp,MemoryCard.cpp,MineableItem.cpp,PCDFile.cpp,PCrystalizeFx.cpp,PCutScenePlayer.cpp,PDisplayList.cpp,PFxMesh.cpp,PGfxEngine.cpp,PLightManager.cpp,PObjectDisplayList.cpp,PPakFile.cpp,PParticleFog.cpp,PParticleSplineTrail.cpp,PParticleTracers.cpp,PRenderPass.cpp,PShader.cpp,PSpacePartitionNode.cpp,PSpacePartitionTree.cpp,PStaticInstanceMesh.cpp,PTextureManager.cpp,PWorld.cpp,Peddler.cpp,Projectile.cpp,PropellerPowerSource.cpp,Rabite.cpp,Rain.cpp,Raven.cpp,Spitter.cpp,Tinker.cpp,WaypointManager.cpp,WoodenChest.cpp,movie.cpp}"
---

# CodeWarrior: asserts

- An assert testing a literal's address (`sltu`, `xori 1`, `bnez`) is `assert(!"msg")` in the ternary form `((cond) ? (void)0 : CdsAssert(...))`.
- `if` forms fold that test; a file-local `CDS_ASSERT(line, cond)` macro serves the file (`src/game/PPakFile.cpp`).
- `sltu`/`xori` on a member with no literal address asserts the value: `(!m_x) ? (void)0 : CdsAssert(..., "!m_x")`.
