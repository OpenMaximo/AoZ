# CodeWarrior: asserts

- An assert testing a literal's address (`sltu`, `xori 1`, `bnez`) is `assert(!"msg")` in the ternary form `((cond) ? (void)0 : CdsAssert(...))`.
- `if` forms fold that test; a file-local `CDS_ASSERT(line, cond)` macro serves the file (`src/game/PPakFile.cpp`).
- `sltu`/`xori` on a member with no literal address asserts the value: `(!m_x) ? (void)0 : CdsAssert(..., "!m_x")`.
