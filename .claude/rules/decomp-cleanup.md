# Cleanup: placeholders into real source

A cleanup job rewrites placeholder spellings without changing a compiled byte: every FUNCTION still matches and no DRAFT count grows.

1. Score every tag first (`grep -n "^// \(FUNCTION\|DRAFT\):" FILE < /dev/null`), two per command.
2. Convert one site at a time and rescore its function; revert a site that changes the result and name it in the report.
3. Rescore every tag at the end; append one row per converted function to `build/results/<job-id>.tsv`.

- `(T *)__nw__FUi(n)`, a null test and a ctor call are `new T(...)` (`mwcc-objects.md`).
- `__nwa__FUi(n * K)` is `new T[n]` with `sizeof(T) == K`: `new PSTAnimKeyFrame[n]`, `new PSTAnimChannel *[n]`, `new unsigned char[n]`.
- `__dl__FPv(p)` is `delete p;` and `__dla__FPv(p)` is `delete[] p;`, cast to the real pointee for a `void *` member (`PSlideShow::~PSlideShow`).
- A 0x10-cookie array (`__nwa__FUi(n * K + 0x10)` into `__construct_new_array`, freed at `p - 0x10`) is `new T[n]` / `delete[] p` once `T` declares a ctor and dtor.
- Drop each stand-in's `extern "C"` declaration once the file stops using it.
- C++ sources call `CdsAssert(file, line, expr)` from `Debug.h`; C sources (`sound.c`, `FastMath.c`) keep `CdsAssert__FPciPc`.
- Assert text names the member or parameter (`"mpKeyFrameTable"`, `"poFile"`); its prefix gives the type (`mu` unsigned, `mp` pointer, `mf` float, `mb` bool).
- A rename in a header other files include stays with the coordinator.
