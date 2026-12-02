# CodeWarrior: loop variables

- Two loop variables take registers in declaration order, inits in statement order: `unsigned int off; unsigned int i; for (i = 0, off = 0; ...)`.
- `for` header increments run in written order: `for (i = 0; i < 16; i++, bit += bit)`.
- A match arm `b exit` with `daddu v0,p` in its slot is `pFound = p; break;` with `T *pFound = 0;` before the loop.
- A terminator tested at entry and after the bottom read is tested twice in source too: before the `while` and at its end.
