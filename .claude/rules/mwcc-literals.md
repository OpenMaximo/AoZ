# CodeWarrior: strings, initializers and asserts

- A string of 7 bytes or less lands in `.sdata` (`addiu v0,gp,…`). Where the original uses `lui`/`addiu`, put `// FLAGS: -str readonly` on line 1 and recheck every FUNCTION tag in the file.
- Assert and literal text comes from `tools/draft.py`'s literal comments; a placeholder string compiles to an unrelocated address. `GetClassName` returns the original literal, which can differ from the class name ("Zin Shell Explosion"; `disasm.literal(ADDR)`).
- A local `@N` literal is a brace initializer of a local, in declaration order, with every value from the draft's `// literal` line (never assume `{1,0,0,0}`). The initialized local is the one the code uses; a copy adds a frame slot. `extern lit_XXXXXXXX` stand-ins never match.
- A `.bss` `@N` (0x4xxxxx) or a template past 0x2C4200 is an all-zero initializer: `float v[4] = {0.0f, 0.0f, 0.0f, 0.0f};` or `T x = {{0}};`. A field store after the copy is a separate statement (`vec[3] = m_unk20;`) (`PDynamicSplinePatch.cpp`).
- An assert testing a literal's address at run time (`lui`/`addiu` of the message, `sltu`, `xori 1`, `bnez`, `CdsAssert`) is `assert(!"msg")` in the ternary form `((cond) ? (void)0 : CdsAssert("File.cpp", line, #cond))`; `if` forms fold the test. A file-local `CDS_ASSERT(line, cond)` macro serves the file (`src/game/PPakFile.cpp`).
- A `sltu`/`xori` assert on a member value with no literal address asserts the value: `((!m_unk1B0) ? (void)0 : CdsAssert("File.cpp", line, "!mEVars.m_iDebrisType"));` (`CeilingDebris::Execute`).
