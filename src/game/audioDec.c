// FLAGS: -lang c++ -str readonly
#include "types.h"
#include "movie.h"
#include "RemoteVolume.h"

// TODO(header): foreign declarations
extern "C" void FlushCache(int);
extern "C" int sceSifSetDma(void *, int);
extern "C" int sceSifDmaStat(int);
extern "C" unsigned int sceSdRemote(int, ...);
extern "C" void RemoteChangeMasterVolume(int);

struct sceSifDmaData {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
};

struct AudioDec {
    int state;
    int sshd[8];
    int ssbd[2];
    unsigned int hdrCount;
    unsigned char *data;
    int put;
    int count;
    int size;
    int totalBytes;
    int iopBuff;
    int iopBuffSize;
    int iopLastPos;
    int iopPausePos;
    int totalBytesSent;
    int iopZero;
    int iopZeroSize;
};

static int sendToIOP(int dst, unsigned char *src, int size);
extern "C" void audioDecEndPut(AudioDec *ad, int size);
extern "C" void audioDecReset(AudioDec *ad);
extern "C" void audioDecResume(AudioDec *ad);
extern "C" void audioDecPause(AudioDec *ad);

// DRAFT: 0x00201660 sendToIOP__FiPUci
// DIFF 10: original DmaStat wait loop has 4 nops before bgez, ours 3 (size 0x7c vs 0x80)
static int sendToIOP(int dst, unsigned char *src, int size)
{
    sceSifDmaData transData;
    int did;

    if (size <= 0) {
        return 0;
    }
    transData.data = (unsigned int)src;
    transData.addr = (unsigned int)dst;
    transData.size = size;
    transData.mode = 0;
    FlushCache(0);
    did = sceSifSetDma(&transData, 1);
    while (sceSifDmaStat(did) >= 0)
        ;
    return size;
}

// FUNCTION: 0x00201B20 audioDecEndPut
extern "C" void audioDecEndPut(AudioDec *ad, int size)
{
    if (ad->state == 0) {
        unsigned int hdr_add = 0x28 - ad->hdrCount;
        if ((unsigned int)size < hdr_add) {
            hdr_add = size;
        }
        ad->hdrCount += hdr_add;
        if (ad->hdrCount >= 0x28) {
            ad->state = 1;
        }
        size -= hdr_add;
    }
    ad->put = (ad->put + size) % ad->size;
    ad->count += size;
    ad->totalBytes += size;
}

// FUNCTION: 0x00201C70 audioDecReset
extern "C" void audioDecReset(AudioDec *ad)
{
    audioDecPause(ad);
    ad->state = 0;
    ad->hdrCount = 0;
    ad->put = 0;
    ad->count = 0;
    ad->totalBytes = 0;
    ad->totalBytesSent = 0;
    ad->iopLastPos = 0;
    ad->iopPausePos = 0;
}

// FUNCTION: 0x00201CD0 audioDecResume
extern "C" void audioDecResume(AudioDec *ad)
{
    Movie::MovieOutputCurVol();
    RemoteChangeMasterVolume(0x3FFF);
    sceSdRemote(1, 0x80E0, 0, 0x13, ad->iopBuff, (ad->iopBuffSize / 1024) * 1024, ad->iopBuff + ad->iopPausePos);
    ad->state = 2;
}

// FUNCTION: 0x00201D40 audioDecPause
extern "C" void audioDecPause(AudioDec *ad)
{
    int ret;

    ad->state = 3;
    RemoteChangePCMVolume(0);
    ret = sceSdRemote(1, 0x80E0, 0, 2, 0, 0) & 0x00FFFFFF;
    ad->iopPausePos = ret - ad->iopBuff;
    sceSdRemote(1, 0x80D0, 0, 0, ad->iopZero, 0x4000, ad->iopZeroSize);
}
