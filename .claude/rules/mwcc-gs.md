---
paths:
  - "src/game/{GsUtils.cpp,Interface.cpp,PDisplayList.cpp,PFlashScreen.cpp,PGfxEngine.cpp,PParticleManager.cpp,PScreenBlurFx.cpp,PSlideShow.cpp,PTextureDmaChain.cpp,PTextureManager.cpp,PZBufferFog.cpp}"
---

# CodeWarrior: GS registers and packets

- `sq zero` then masked `sh/sb` at +0/+1/+7/+8 are `GifTag` bitfield stores (`GsUtils.h`).
- A GS register word is the SDK SET-macro expression inline, one `(unsigned long)` term per field.
- `andi`/`sll` merged by `and ~mask`/`or` is a `libgraph.h` bitfield assignment: `((Dispfb *)&m_x)->FBP = w * h;`.
- Packets are `u_long128 *pPacket = (u_long128 *)AllocEntries(n);`; SDK calls use their real `libgraph.h` signatures.
- GS pairs whose `v0`/`v1` swap go through `inline void SetGsRegPair(void *p, long long data, long long reg)`.
