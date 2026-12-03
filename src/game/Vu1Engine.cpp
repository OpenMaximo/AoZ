#include "Vu1Engine.h"
#include "PDisplayList.h"
#include "PGfxEngine.h"

// FUNCTION: 0x0019C470 vu1KickDisplayList__Fv
int vu1KickDisplayList() {
    return 1;
}

// FUNCTION: 0x0019C480 vu1ZBufferUpdate__Fb
void vu1ZBufferUpdate(bool bEnable) {
    gGfxEng.SetZBufferUpdate(bEnable, (eGsContext)0);
}

// FUNCTION: 0x0019C4A0 vu1ClearZBuffer__Fv
void vu1ClearZBuffer() {
    gGfxEng.m_unk154C80->ClearZBuffer(gGfxEng.m_unk158E08, gGfxEng.m_unk158E0A, gGfxEng.m_unk158E00, 0);
}

// FUNCTION: 0x0019C4D0 vu1EndMesh__Fv
void vu1EndMesh() {
}

// FUNCTION: 0x0019C4E0 vu1BeginMesh__F13eBoxIntersect
void vu1BeginMesh(eBoxIntersect eBox) {
    gGfxEng.BeginMesh(eBox);
}

// FUNCTION: 0x0019C4F0 vu1SetClipMatrix__FP5PMat4
void vu1SetClipMatrix(PMat4 *pMat) {
    gGfxEng.SetClipMatrix(pMat);
}

// FUNCTION: 0x0019C500 vu1SetScreenMatrix__FP5PMat4
void vu1SetScreenMatrix(PMat4 *pMat) {
    gGfxEng.SetScreenMatrix(pMat);
}

// FUNCTION: 0x0019C510 vu1SetViewMatrix__FP5PMat4
void vu1SetViewMatrix(PMat4 *pMat) {
    gGfxEng.SetViewMatrix(pMat);
}

// FUNCTION: 0x0019C520 vu1SetWorldMatrix__FP5PMat4
void vu1SetWorldMatrix(PMat4 *pMat) {
    gGfxEng.SetWorldMatrix(pMat);
}

// FUNCTION: 0x002706B0 __sinit_Vu1Engine.cpp
PGfxEngine gGfxEng;
