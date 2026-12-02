---
paths:
  - "src/game/{PChannel.cpp,PDisplayList.cpp,PDynamicSplinePatch.cpp,PGrimBarAura.cpp,PMotionBlur.cpp,PParticleTexture.cpp,PRainSplatter.cpp,TimerAPI.cpp,ZinShellExplosion.cpp}"
---

# CodeWarrior: literals

- A string of 7 bytes or less lands in `.sdata`; `// FLAGS: -str readonly` on line 1 gives `lui`/`addiu`.
- Literal text comes from `tools/draft.py`'s literal comments; `GetClassName` returns the original string.
- A `.rodata` `@N` is a local's brace initializer with the draft's exact values; never `extern lit_XXXX`.
- A `.bss` `@N` or a template past 0x2C4200 is an all-zero initializer (`T x = {{0}};`).
