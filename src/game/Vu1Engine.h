#ifndef VU1ENGINE_H
#define VU1ENGINE_H

#include "types.h"

class PMat4;

void vu1SetScreenMatrix(PMat4 *pMat);
void vu1SetWorldMatrix(PMat4 *pMat);
void vu1EndMesh();
int vu1KickDisplayList();

#endif
