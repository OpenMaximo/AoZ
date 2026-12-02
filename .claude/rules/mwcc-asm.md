# CodeWarrior: VU0 and COP0 asm

- MW `asm { }` takes C locals as operands and microprograms by name (`vcallms Vu0_Pt_In_MatrixBox`, declared `extern "C" void ...(void);`).
- The block holds only the uncompilable run plus the store consuming its register; float bits for `qmtc2` go in via `mfc1` in the block.
- `.word 0x4???C801` is `mfpc nCounter, 0`.
- Under `mwcps2-3.0-011126` bracket each block with `.set noreorder` / `.set reorder` to keep `vcallms` in place.
