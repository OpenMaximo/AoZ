#ifndef MINMAX_H
#define MINMAX_H

// Function-like macros evaluate their arguments once per use. The original's
// 0..1 clamps, MAX(MIN(f, 1.0f), 0.0f), test f < 1.0f twice because MAX
// expands MIN in both its comparison and its result (PZBufferFog::SetDensity,
// PParticleFog::FrustrumTest); an inline function tests it once.
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

#endif
