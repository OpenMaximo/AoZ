# Placeholders into real source

- A rewrite keeps every byte: rescore the function after each site and revert one that changes it.
- `__nw__FUi` + null test + ctor is `new T(...)`; `__nwa__FUi(n * K)` is `new T[n]`; a `+0x10` cookie array is `new T[n]` once `T` has a ctor and dtor.
- `__dl__FPv(p)` / `__dla__FPv(p)` are `delete p;` / `delete[] p;`, cast to the real pointee.
- C++ uses `CdsAssert(file, line, expr)` from `Debug.h`. Assert text names the member; its prefix gives the type (`mu`, `mp`, `mf`, `mb`).
