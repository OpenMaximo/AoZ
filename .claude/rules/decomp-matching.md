# Matching a function

- A match is C++ the compiler turns into the original bytes; `fncmp.py`'s verdict line (`MATCH` / `DIFF N words`) is the count.
- `asm { }` holds only what C cannot emit (VU0 macro ops, COP0); copying C-emittable instructions into asm never counts.
- A callee's return type and arity follow its own asm and mangled name; a wrong one shifts registers.
- Score a copy with `fncmp.py -q --as src/game/<File>.cpp COPY 0xADDR`. After a body edit recheck the next FUNCTION; after a header edit, all of them.
