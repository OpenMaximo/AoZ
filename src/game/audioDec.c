// COMPILER: mwcps2-3.0.1-020123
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
static int sendToIOP2area(int pd0, int d0, int pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1);
static void iopGetArea(int *pd0, int *d0, int *pd1, int *d1, AudioDec *ad, int pos);
extern "C" int audioDecSendToIOP(AudioDec *ad);
extern "C" void audioDecBeginPut(AudioDec *ad, unsigned char **ptr0, int *len0, unsigned char **ptr1, int *len1);
extern "C" int audioDecCreate(AudioDec *ad, unsigned char *buff, int buffSize, int iopBuff, int iopBuffSize, unsigned char *zeroBuff, int iopZeroBuff, int zeroBuffSize);
extern "C" void *memset(void *, int, unsigned int);
extern "C" void audioDecEndPut(AudioDec *ad, int size);
extern "C" void audioDecReset(AudioDec *ad);
extern "C" void audioDecResume(AudioDec *ad);
extern "C" void audioDecPause(AudioDec *ad);

// FUNCTION: 0x00201660 sendToIOP__FiPUci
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

// FUNCTION: 0x002016E0 sendToIOP2area__FiiiiPUciPUci
static int sendToIOP2area(int pd0, int d0, int pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1)
{
    if (d0 + d1 < s0 + s1) {
        int diff = (s0 + s1) - (d0 + d1);
        if (diff >= s1) {
            s0 -= (diff - s1);
            s1 = 0;
        } else {
            s1 -= diff;
        }
    }
    if (s0 >= d0) {
        sendToIOP(pd0, ps0, d0);
        sendToIOP(pd1, ps0 + d0, s0 - d0);
        sendToIOP(pd1 + s0 - d0, ps1, s1);
    } else {
        if (s1 >= d0 - s0) {
            sendToIOP(pd0, ps0, s0);
            sendToIOP(pd0 + s0, ps1, d0 - s0);
            sendToIOP(pd1, ps1 + d0 - s0, s1 - (d0 - s0));
        } else {
            sendToIOP(pd0, ps0, s0);
            sendToIOP(pd0 + s0, ps1, s1);
        }
    }
    return s0 + s1;
}

// FUNCTION: 0x00201840 iopGetArea__FPiPiPiPiP8AudioDeci
static void iopGetArea(int *pd0, int *d0, int *pd1, int *d1, AudioDec *ad, int pos)
{
    int len = (pos + ad->iopBuffSize - ad->iopLastPos - 0x400) % ad->iopBuffSize;
    int diff = pos - ad->iopLastPos;
    if (diff >= 0 && diff < 0x400) {
        *pd0 = ad->iopBuff;
        *d0 = 0;
        *pd1 = ad->iopBuff;
        *d1 = 0;
        return;
    }
    len = (len / 0x400) * 0x400;
    if (ad->iopBuffSize - ad->iopLastPos >= len) {
        *pd0 = ad->iopBuff + ad->iopLastPos;
        *d0 = len;
        *pd1 = 0;
        *d1 = 0;
    } else {
        *pd0 = ad->iopBuff + ad->iopLastPos;
        *d0 = ad->iopBuffSize - ad->iopLastPos;
        *pd1 = ad->iopBuff;
        *d1 = len - (ad->iopBuffSize - ad->iopLastPos);
    }
}

// DRAFT: 0x00201920 audioDecSendToIOP
// DIFF 94: original keeps separate daddu v0,0 blocks for case 0 and case 3; ours merges them, shifting the rest
extern "C" int audioDecSendToIOP(AudioDec *ad)
{
    int pd0, pd1, d0, d1;
    unsigned char *ps0, *ps1;
    int s0, s1;
    int count_sent = 0;
    int countAdj;
    int pos = 0;

    if (ad->totalBytesSent >= ad->totalBytes) {
        return 0;
    }
    switch (ad->state) {
    case 0:
        return 0;
    case 1:
        pd0 = ad->iopBuff + ad->totalBytesSent % ad->iopBuffSize;
        d0 = ad->iopBuffSize - ad->totalBytesSent;
        pd1 = 0;
        d1 = 0;
        break;
    case 2:
        pos = (sceSdRemote(1, 0x8100, 0) & 0x00FFFFFF) - ad->iopBuff;
        iopGetArea(&pd0, &d0, &pd1, &d1, ad, pos);
        break;
    case 3:
        return 0;
    default:
        break;
    }
    ps0 = ad->data + (ad->put - ad->count + ad->size) % ad->size;
    ps1 = ad->data;
    countAdj = (ad->count / 0x400) * 0x400;
    s0 = ad->data + ad->size - ps0;
    if (countAdj < s0) {
        s0 = countAdj;
    }
    s1 = countAdj - s0;
    if (d0 + d1 >= 0x400 && s0 + s1 >= 0x400) {
        count_sent = sendToIOP2area(pd0, d0, pd1, d1, ps0, s0, ps1, s1);
    }
    ad->count -= count_sent;
    ad->totalBytesSent += count_sent;
    ad->iopLastPos = (ad->iopLastPos + count_sent) % ad->iopBuffSize;
    return count_sent;
}

// FUNCTION: 0x00201B00 audioDecIsPreset
extern "C" int audioDecIsPreset(AudioDec *ad)
{
    return ad->totalBytesSent >= ad->iopBuffSize;
}

// DRAFT: 0x00201BB0 audioDecBeginPut
// note: DIFF 1; addu operands swapped (target sshd,hdr with sshd in t1). Every spelling puts rs in t2: ptr/int/compound/local/cast/pragma/if-else/permute(131) forms give 1-4.
extern "C" void audioDecBeginPut(AudioDec *ad, unsigned char **ptr0, int *len0, unsigned char **ptr1, int *len1)
{
    int len;

    if (ad->state == 0) {
        *ptr0 = (unsigned char *)((int)ad->hdrCount + (unsigned int)ad->sshd);
        *len0 = 0x28 - ad->hdrCount;
        *ptr1 = ad->data;
        *len1 = ad->size;
        return;
    }
    len = ad->size - ad->count;
    if (ad->size - ad->put >= len) {
        *ptr0 = ad->data + ad->put;
        *len0 = len;
        *ptr1 = 0;
        *len1 = 0;
    } else {
        *ptr0 = ad->data + ad->put;
        *len0 = ad->size - ad->put;
        *ptr1 = ad->data;
        *len1 = len - (ad->size - ad->put);
    }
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

// FUNCTION: 0x00201CC0 audioDecStart
extern "C" void audioDecStart(AudioDec *ad)
{
    audioDecResume(ad);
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

// FUNCTION: 0x00201DC0 audioDecCreate
extern "C" int audioDecCreate(AudioDec *ad, unsigned char *buff, int buffSize, int iopBuff, int iopBuffSize, unsigned char *zeroBuff, int iopZeroBuff, int zeroBuffSize)
{
    ad->state = 0;
    ad->hdrCount = 0;
    ad->data = buff;
    ad->put = 0;
    ad->count = 0;
    ad->size = buffSize;
    ad->totalBytes = 0;
    ad->totalBytesSent = 0;
    ad->iopBuffSize = iopBuffSize;
    ad->iopLastPos = 0;
    ad->iopPausePos = 0;
    ad->iopBuff = iopBuff;
    ad->iopZero = iopZeroBuff;
    ad->iopZeroSize = zeroBuffSize;
    memset(zeroBuff, 0, zeroBuffSize);
    sendToIOP(ad->iopZero, zeroBuff, zeroBuffSize);
    return 1;
}
