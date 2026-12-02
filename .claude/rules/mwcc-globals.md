# CodeWarrior: globals, statics and symbols

- A global reached by `lui`/`addiu` (`%hi`/`%lo`) needs a complete type over 8 bytes; an incomplete or small extern compiles to gp-relative `lw ...(gp)`. Add a placeholder member (`char _pad[0x10];`) in the header; a file-wide `// FLAGS: -sdatathreshold 0` is wrong.
- An access into a global is its offset from the symbol (`gGfxEng + 0x154F00`, `&gUnitMatrix[12]`), never the low half the original shows; `fncmp.py` then reports `addend into X differs`.
- A runtime-built global address (`lui/ori` offset added to `%hi/%lo` into a saved register) beside a call taking the folded constant is two expressions: `cam = (char *)((int)&gEng + 0x19760); f((char *)&gEng + 0x19760);` (`EntityBaseClass::WantsToWake`).
- `lui at,1; addu at,base,at` is a member past offset 0x8000 of a large class.
- A function-local `static` compiles to `name$N`, N counting across the TU; `fncmp.py` and the linker accept any N, so only the bytes must agree.
- `local NAME data differs from original NAME2`: the static needs its initialiser and the element count matching the original symbol's size (decimal bytes in `config/symbols.tsv`); a literal pool in another order means the file's strings are first used in another order.
- A callee defined in no source still links: `tools/link.py` resolves it from the original symbol table, so a declaration under `TODO(header)` is enough.
- A function bound `STB_LOCAL` (column 5 of `config/symbols.tsv`) is `static` in its file and in no header; MWCC then keeps argument registers live across calls to it (`GsDumpFrameBuffersAsBmp` reuses `a2 = 3` after `FudgeBytesToBMPFormat`).
- A name already mangled (`__nwa__FUi`) declared without `extern "C"` is mangled again and its `jal` relocates to a missing symbol.
- Saves are `sd ra` plus `sq s0..`; other `lq`/`sq` pairs are a 128-bit copy: `*(u_long128 *)dst = *(u_long128 *)src`.
