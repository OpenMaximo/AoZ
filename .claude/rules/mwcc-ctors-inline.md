# CodeWarrior: inlined constructors

- Inlined base ctors spilling `this` to separate slots are nested blocks, one `unsigned char *volatile pBase = pRaw;` per level; the first vtable store uses the raw pointer.
- An inline member ctor (one load, many stores) is a plain `char *h = (char *)pThis + off;` block.
- A real dtor body (`~CEifFile() { Cleanup(); }`) gets its null test, delete flag and `__dl__FPv` from the compiler.
- A by-value class parameter used in place (no byte copy) is non-POD: declare `T() {}` and `T(const T &);`.
