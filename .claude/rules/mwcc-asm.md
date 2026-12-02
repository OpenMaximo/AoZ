# CodeWarrior: inline asm for VU0 and COP0

- MW `asm { }` takes VU0 mnemonics with C locals as operands and microprogram symbols by name: `asm { lqc2 vf1, 0x0(pBox)  vcallms Vu0_Pt_In_MatrixBox  qmfc2.i t1, vf31  sw t1, 0(pRes) }`, with `extern "C" void Vu0_Pt_In_MatrixBox(void);` under `TODO(header)` so `vcallms` relocates. A stack array is an operand too (`lqc2 vf26, vA`).
- The block holds only the uncompilable run plus the store that consumes its register; loops, address arithmetic and calls stay C (`src/scratch/vu0probe/p2.c`).
- A float's raw bits feeding VU0 (`mfc1 t0,$f0; qmtc2 t0,vf1`) belong in the block: every C bit cast compiles to `swc1` plus `lw` through the stack.
- `.word 0x4???C801` (`mfc0 rt, Reserved25`, sel 1) is `mfpc nCounter, 0` (`src/game/Timing.cpp` StartTimer).
- Under `mwcps2-3.0-011126` the asm pass moves the instruction before a `vcallms` (or a `qmtc2.i` after it) across it. Bracket each block with `.set noreorder` and `.set reorder`; a bare `.set noreorder` leaks into the following C (`InitSplineKeys` in `PDynamicSplinePatch.cpp`).
