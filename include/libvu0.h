#ifndef LIBVU0_H
#define LIBVU0_H

// Declarations copied from the SDK's libvu0.h (sce/ee/include).
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

extern "C" void sceVu0UnitMatrix(sceVu0FMATRIX m);

// Call sites pass float *, void *, PMat4 * or char * for the same matrix; the
// cast keeps them compiling against the single real prototype.
#define sceVu0UnitMatrix(m) sceVu0UnitMatrix((float (*)[4])(m))

#endif
