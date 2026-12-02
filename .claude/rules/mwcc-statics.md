# CodeWarrior: statics and linkage

- A function-local `static` matches any `name$N`; its initialiser and size must match `config/symbols.tsv`.
- `local NAME data differs`: wrong static bytes, or strings first used in another order.
- A `STB_LOCAL` function is `static` in its file; MWCC then keeps argument registers live across calls to it.
- An already-mangled name declared without `extern "C"` is mangled again.
