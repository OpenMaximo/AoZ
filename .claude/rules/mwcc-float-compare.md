# CodeWarrior: float compares

- `c.eq.s $f1,$f0` with the loaded value first is a bare `if (f)`; `f != 0.0f` puts the zero first.
- A hoisted `mtc1 $zero` used by a store and a compare is `float fZero = 0.0f;`.
- `(1.0f > f) ? 1.0f : f` gives `c.le.s`/`bc1t`; `(f < 1.0f) ? ...` gives `c.lt.s`/`bc1f`.
- A 0..1 clamp testing `f < 1.0f` twice is `MAX(MIN(f, 1.0f), 0.0f)` from `MinMax.h`.
