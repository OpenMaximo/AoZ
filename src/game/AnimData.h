#ifndef ANIMDATA_H
#define ANIMDATA_H

#include "types.h"

// Animation playback settings passed to SetAllAnimFlags; no owning source file.
class AnimData {
public:
    short unk0;
    short unk2;
    short unk4;
    short unk6;
    short unk8;
    char _pad0A[0x2];
    float unkC;
};

#endif
