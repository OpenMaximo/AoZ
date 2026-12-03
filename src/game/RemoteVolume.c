#include "RemoteVolume.h"

extern unsigned int sceSdRemote(int, ...);

// FUNCTION: 0x0020F9B0 RemoteChangePCMVolume
void RemoteChangePCMVolume(int nVolume) {
    sceSdRemote(1, 0x8010, 0xF80, nVolume);
    sceSdRemote(1, 0x8010, 0x1080, nVolume);
}

// FUNCTION: 0x0020FA00 RemoteChangeMasterVolume
void RemoteChangeMasterVolume(int nVolume) {
    int nCore;
    for (nCore = 0; nCore < 2; nCore++) {
        sceSdRemote(1, 0x8010, nCore | 0x980, nVolume);
        sceSdRemote(1, 0x8010, nCore | 0xA80, nVolume);
    }
}
