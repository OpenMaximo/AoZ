# CodeWarrior: globals

- A global reached by `lui`/`addiu` needs a complete type over 8 bytes (`char _pad[0x10];`); smaller ones go gp-relative.
- An access into a global is its offset from the symbol (`gGfxEng + 0x154F00`), never the low half shown.
- A runtime-built address beside a folded one is two expressions: `(char *)((int)&g + N)` and `(char *)&g + N`.
- A callee defined in no source links by name; a declaration under `TODO(header)` suffices.
