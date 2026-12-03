// FLAGS: -lang c++ -str readonly
#include "types.h"
#include "strFile.h"
#include "PSound.h"

// TODO(header): foreign declarations
extern "C" int sprintf(char *, const char *, ...);
extern "C" int printf(const char *, ...);
extern "C" int sceCdStRead(int, void *, int, int *);
extern "C" int sceCdStInit(int, int, unsigned int);
extern "C" int sceCdStStart(int, void *);
extern "C" int sceCdStStop();
extern "C" int sceCdDiskReady(int);
extern "C" int sceCdSearchFile(void *, const char *);
extern "C" unsigned int sceSifAllocIopHeap(int);
extern "C" int sceSifFreeIopHeap(unsigned int);
extern "C" int sceOpen(const char *, int);
extern "C" int sceClose(int);
extern "C" int sceRead(int, void *, int);
extern "C" int sceLseek(int, int, int);
extern "C" int sceIoctl(int, int, void *);

extern signed char gbMoviesOnDisc;
extern PSound gSound;
extern char gszFilePrefix[0x80];

struct StrFileInfo {
    int size;
    unsigned int lsn;
    unsigned int fsize;
    char name[16];
    unsigned char date[8];
    int pad;
    unsigned int iopBuf;
    int fd;
};

static StrFileInfo infile;
static int nonBlockReadReq;

// FUNCTION: 0x201340 strFileRead__FPvi
int strFileRead(void *buf, int size)
{
    int ret;
    int err;
    int res;

    if (gbMoviesOnDisc) {
        ret = sceCdStRead(size >> 11, buf, 0, &err) << 11;
    } else {
        if (!nonBlockReadReq) {
            sceRead(infile.fd, buf, size);
            nonBlockReadReq = 1;
        }
        sceIoctl(infile.fd, 1, &res);
        if (res == 0) {
            ret = size;
            nonBlockReadReq = 0;
        }
    }
    return ret;
}

// FUNCTION: 0x2013F0 strFileClose__Fv
int strFileClose()
{
    if (gbMoviesOnDisc) {
        sceCdStStop();
        sceSifFreeIopHeap(infile.iopBuf);
    } else {
        sceClose(infile.fd);
    }
    return 1;
}

// FUNCTION: 0x201440 strFileOpen__FPCc
int strFileOpen(const char *name)
{
    char path[0x100];
    char mode[4];

    if (gbMoviesOnDisc) {
        sprintf(path, "\\%s;1", name);
        while (sceCdDiskReady(0) != 2) {
            gSound.WaitOnVSync();
        }
        infile.iopBuf = sceSifAllocIopHeap(0x28010);
        while (sceCdStInit(0x50, 5, (infile.iopBuf + 15) & ~15) == 0) {
            gSound.WaitOnVSync();
        }
        while (sceCdSearchFile(&infile.lsn, path) == 0) {
            gSound.WaitOnVSync();
        }
        infile.size = infile.fsize;
        mode[0] = 0;
        mode[1] = 0;
        mode[2] = 0;
        while (sceCdStStart(infile.lsn, mode) == 0) {
            gSound.WaitOnVSync();
        }
        return 1;
    }
    sprintf(path, "%s%s", gszFilePrefix, name);
    infile.fd = sceOpen(path, 1);
    if (infile.fd < 0) {
        printf("Cannot open '%s'(sceOpen)\n", path);
        return 0;
    }
    infile.size = sceLseek(infile.fd, 0, 2);
    if (infile.size < 0) {
        printf("sceLseek() fails (%s): %d\n", path, infile.size);
        sceClose(infile.fd);
        return 0;
    }
    if (sceLseek(infile.fd, 0, 0) < 0) {
        printf("sceLseek() fails (%s)\n", path);
        sceClose(infile.fd);
        return 0;
    }
    nonBlockReadReq = 0;
    return 1;
}
