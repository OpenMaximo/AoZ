// FLAGS: -str readonly
#include "types.h"
#include "movie.h"
#include "MemoryManager.h"
#include "PSound.h"
#include "Debug.h"
#include "GsUtils.h"
#include "PResourceManager.h"
#include "RemoteVolume.h"
#include "playNTSCtoPAL.h"
#include "playpss.h"
#include "strFile.h"

// TODO(header): foreign declarations
extern "C" int printf(const char *pFmt, ...); // libc/SDK, no game owner
extern "C" unsigned int sceSifAllocIopHeap(int); // libc/SDK, no game owner
extern "C" void sceSifFreeIopHeap(unsigned int); // libc/SDK, no game owner
extern "C" void sceGsSyncPath(int, int); // libc/SDK, no game owner
extern "C" void sceGsSyncV(int); // libc/SDK, no game owner
extern PSound gSound; // data symbol, tus.tsv maps code only
#define MOVIE_LAST 6
#define PAL_MOVIE 6
#define CDS_ASSERT(line, cond) ((cond) ? (void)0 : CdsAssert((char *)"movie.cpp", line, (char *)#cond))
extern MemoryManager MemMgr;
extern char gEng[105360];
extern char *gPssFilenames[64];
extern int SCREEN_WIDTH;
extern int SCREEN_HEIGHT;
extern int DISP_WIDTH;
extern int DISP_HEIGHT;
extern int MAX_WIDTH;
extern int MAX_HEIGHT;
extern int SCAN_LINES;
extern unsigned char MODE_PAL;
extern signed char gbNoMovieSound;

// FUNCTION: 0x001FEE60 loadImage__FPUi
void loadImage(unsigned int *pTag) {
    *(volatile unsigned int *)0x1000A030 = (unsigned int)((unsigned long)pTag & 0xFFFFFFF);
    *(volatile unsigned int *)0x1000A020 = 0;
    *(volatile unsigned int *)0x1000A000 = 0x105;
}

void setGIFad(unsigned int *p, unsigned int reg, unsigned long data);

// FUNCTION: 0x001FEE90 setTRXDIR__FPUiUi
void setTRXDIR(unsigned int *p, unsigned int dir) {
    setGIFad(p, 0x53, (unsigned long)dir);
}

// FUNCTION: 0x001FEEA0 setTRXREG__FPUiUiUi
void setTRXREG(unsigned int *p, unsigned int w, unsigned int h) {
    setGIFad(p, 0x52, ((unsigned long)h << 32) | (unsigned long)w);
}

// FUNCTION: 0x001FEEC0 setTRXPOS__FPUiUiUiUi
void setTRXPOS(unsigned int *p, unsigned int dir, unsigned int dsax, unsigned int dsay) {
    setGIFad(p, 0x51, ((unsigned long)dir << 59) | ((unsigned long)dsay << 48) | ((unsigned long)dsax << 32));
}

// FUNCTION: 0x001FEF00 setBITBLTBUF__FPUiUiUiUi
void setBITBLTBUF(unsigned int *p, unsigned int dbp, unsigned int dbw, unsigned int dpsm) {
    setGIFad(p, 0x50, ((unsigned long)dpsm << 56) | ((unsigned long)dbw << 48) | ((unsigned long)dbp << 32));
}

// FUNCTION: 0x001FEF40 setGIFad__FPUiUiUl
void setGIFad(unsigned int *p, unsigned int reg, unsigned long data) {
    p[0] = (unsigned int)(data & 0xFFFFFFFFUL);
    p[1] = (unsigned int)(data >> 32);
    p[2] = reg;
    p[3] = 0;
}

// FUNCTION: 0x001FEF70 setGIFtag__FPUiUlUiUiUiUiUiUi
void setGIFtag(unsigned int *p, unsigned long regs, unsigned int nreg, unsigned int flg, unsigned int prim, unsigned int pre, unsigned int eop, unsigned int nloop) {
    p[0] = (eop << 15) | nloop;
    p[1] = (pre << 14) | (prim << 15) | (flg << 26) | (nreg << 28);
    p[2] = (unsigned int)(regs & 0xFFFFFFFFUL);
    p[3] = (unsigned int)(regs >> 32);
}

// FUNCTION: 0x001FEFC0 setDMAscTag__FPUiUiPvUiUiUiUi
void setDMAscTag(unsigned int *p, unsigned int spr, void *addr, unsigned int irq, unsigned int id, unsigned int pce, unsigned int qwc) {
    *(unsigned long *)p = ((unsigned long)spr << 63) | ((unsigned long)((unsigned int)addr & ~0xF) << 32) | ((unsigned long)irq << 31) | ((unsigned long)id << 28) | ((unsigned long)pce << 26) | (unsigned long)qwc;
}

// DRAFT: 0x001FF030 setLoadImageTagsYX__FPUiPviiiii
// note: 64 words; orig keeps dbw in t5 and 0x40 in t3 across the set* calls (callee-clobber aware), masks p with and/lui+ori, and spills a3/t0 at 0xA4/0xA8
void setLoadImageTagsYX(unsigned int *pBuf, void *pSrc, int stride, int x, int y, int h, int w) {
    int rows = h >> 4;
    int cols = w >> 4;
    unsigned int dbw = ((MAX_WIDTH + 63) / 64 * 64 + 63) / 64;
    unsigned int *p = (unsigned int *)(((unsigned int)pBuf & 0xFFFFFFF) | 0x20000000);
    int i, j;
    setDMAscTag(p, 0, 0, 0, 1, 0, 3);
    setGIFtag(p + 4, 0xE, 1, 0, 0, 0, 0, 2);
    setBITBLTBUF(p + 8, 0, dbw, 0);
    setTRXREG(p + 12, 16, 16);
    p += 16;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            unsigned int last;
            if (j == cols - 1 && i == rows - 1) {
                last = 1;
            } else {
                last = 0;
            }
            setDMAscTag(p, 0, 0, 0, 1, 0, 4);
            setGIFtag(p + 4, 0xE, 1, 0, 0, 0, 0, 2);
            setTRXPOS(p + 8, 0, x + i * 16, y + j * 16);
            setTRXDIR(p + 12, 0);
            setGIFtag(p + 16, 0, 0, 2, 0, 0, last, 0x40);
            setDMAscTag(p + 20, 0, pSrc, 0, 3, 0, 0x40);
            pSrc = (char *)pSrc + stride;
            p += 24;
        }
    }
    setDMAscTag(p, 0, 0, 0, 7, 0, 0);
}

// FUNCTION: 0x001FF2A0 setLoadImageTags__FPUiPviiii
void setLoadImageTags(unsigned int *pBuf, void *pSrc, int a, int b, int c, int d) {
    setLoadImageTagsYX(pBuf, pSrc, 0x400, a, b, c, d);
}

// DRAFT: 0x001FF2C0 UpdateFadeMusicVolume__5MovieFv
// note: branch structure matches; float loads land in f0/f2 (original f1/f0, zero in f2), and the 0x4F000000 constant is not hoisted into the bnez delay slot. Tried split temp += delta, swapped sum operands, cached locals: all 65+ words.
void Movie::UpdateFadeMusicVolume() {
    if (mst_bMusicFading != 0) {
        float temp = mst_fMusicRelVolFadeCur + mst_fMusicRelVolFadeDelta;
        if (temp <= 0.0f) {
            mst_bMusicFading = 0;
        } else if (mst_fMusicRelVolFadeDelta > 0.0f) {
            if (!(temp < (float)mst_uMusicRelVolFadeTarget)) {
                mst_bMusicFading = 0;
            }
        } else if (mst_uMusicRelVolFadeTarget >= mst_uMusicRelVolCur) {
            mst_bMusicFading = 0;
        }
        if (mst_bMusicFading == 0) {
            mst_uMusicRelVolCur = mst_uMusicRelVolFadeTarget;
        } else {
            mst_fMusicRelVolFadeCur = temp;
            mst_uMusicRelVolCur = (unsigned int)temp;
        }
        MovieOutputCurVol();
    }
}

// FUNCTION: 0x001FF3E0 BeginFadeMusicVolume__5MovieFUiUi
void Movie::BeginFadeMusicVolume(unsigned int msecs, unsigned int target) {
    if (target > 1000) {
        target = 1000;
    }
    mst_bMusicFading = 1;
    mst_uMusicRelVolFadeTarget = target;
    mst_uMusicFadeMsecs = msecs;
    int n = ((int)msecs * 30) / 1000;
    if (n == 0) {
        n = 1;
    }
    mst_fMusicRelVolFadeDelta = (float)((int)target - (int)mst_uMusicRelVolCur) / (float)n;
    mst_fMusicRelVolFadeCur = (float)mst_uMusicRelVolCur;
}

// FUNCTION: 0x001FF4A0 MovieOutputCurVol__5MovieFv
void Movie::MovieOutputCurVol() {
    mst_uMusicVolRawCur = (mst_uMusicRelVolCur * 0x7FFF) / 1000;
    RemoteChangePCMVolume(mst_uMusicVolRawCur);
}

// FUNCTION: 0x001FF4E0 MovieVolInit__5MovieFv
void Movie::MovieVolInit() {
    mst_uMusicVolRawCur = 0;
    mst_uMusicRelVolBase = 0;
    mst_uMusicRelVolCur = 0;
    mst_bMusicFading = 0;
    mst_uMusicFadeMsecs = 0;
    mst_uMusicRelVolFadeTarget = 0;
    mst_fMusicRelVolFadeDelta = 0.0f;
    mst_fMusicRelVolFadeCur = 0.0f;
}

struct MoviePlayBuf {
    void *m_unk00;
    int m_unk04;
    void *m_unk08;
    void *m_unk0C;
    void *m_unk10;
    int m_unk14;
    void *m_unk18;
    int m_unk1C;
    unsigned int m_unk20;
    int m_unk24;
    void *m_unk28;
    unsigned int m_unk2C;
    int m_unk30;
};

// FUNCTION: 0x001FF510 PlayMovie__5MovieFiiUib
int Movie::PlayMovie(int movieID, int arg1, unsigned int arg2, bool arg3) {
    MoviePlayBuf buf;
    int var_s1;

    DISP_WIDTH = SCREEN_WIDTH;
    DISP_HEIGHT = SCREEN_HEIGHT * 2;
    MAX_WIDTH = DISP_WIDTH;
    MAX_HEIGHT = DISP_HEIGHT;
    if (MODE_PAL) {
        SCAN_LINES = 0x271;
        movieID += 6;
    } else {
        SCAN_LINES = 0x20D;
    }
    gbNoMovieSound = movieID >= 9;
    GsClearVRAM(0, 0, 0, 0, (short)SCREEN_WIDTH, (short)(SCREEN_HEIGHT * 4), 0);
    sceGsSyncPath(0, 0);
    ((PResourceManager *)(gEng + 0x188A4))->Unload();
    MemMgr.iPoolID = 2;

    buf.m_unk00 = (void *)MovieMemAlign64((MAX_WIDTH * MAX_HEIGHT * 9) / 2 + 0x1768, "mpeg work area");
    buf.m_unk04 = (MAX_WIDTH * MAX_HEIGHT * 9) / 2 + 0x1768;
    buf.m_unk08 = (void *)MovieMemAlign64(((MAX_WIDTH / 16) * (MAX_HEIGHT / 16)) << 10, "rgb32 buffer");
    buf.m_unk0C = (void *)MovieMemAlign64((((((MAX_WIDTH / 16) * (MAX_HEIGHT / 16) * 6) + 0xA) * 4 + 0x3F) / 64) << 9, "path 3 tags");
    buf.m_unk10 = (void *)MovieMemAlign64(0x30000, "demux buffer");
    buf.m_unk14 = 0x30000;
    buf.m_unk18 = (void *)MovieMemAlign64(0xC000, "audio buffer");
    buf.m_unk1C = 0xC000;
    buf.m_unk20 = MovieIOPAlloc(0x6000, "audio buffer");
    buf.m_unk24 = 0x6000;
    buf.m_unk28 = (void *)MovieMemAlign64(0x800, "zero buffer");
    buf.m_unk2C = MovieIOPAlloc(0x800, "zero buffer");
    buf.m_unk30 = movieID;
    CDS_ASSERT(0x103, movieID < ((MODE_PAL) ? ((MOVIE_LAST) + (PAL_MOVIE)) : (MOVIE_LAST)));

    var_s1 = 0;
    if (((int)arg3 & 0xFF) == 0) {
        while (strFileOpen(gPssFilenames[movieID]) == 0) {
            printf("Movie: Can't open file %s\n", gPssFilenames[movieID]);
            sceGsSyncV(0);
        }
        MovieVolInit();
        var_s1 = playPss(strFileRead, (PlayPssRsrcs *)&buf, arg1, arg2);
        strFileClose();
    } else {
        playNTSCtoPAL((PlayPssRsrcs *)&buf, arg1, arg2);
    }
    sceSifFreeIopHeap(buf.m_unk20);
    sceSifFreeIopHeap(buf.m_unk2C);
    MemMgr.DeAllocateAligned(buf.m_unk00);
    MemMgr.DeAllocateAligned(buf.m_unk08);
    MemMgr.DeAllocateAligned(buf.m_unk0C);
    MemMgr.DeAllocateAligned(buf.m_unk10);
    MemMgr.DeAllocateAligned(buf.m_unk18);
    MemMgr.DeAllocateAligned(buf.m_unk28);
    gSound.ReturnControlOfIOPToMjln();
    MemMgr.iPoolID = 0;
    return var_s1;
}

// FUNCTION: 0x001FF910 MovieIOPAlloc__5MovieFUiPCc
unsigned int Movie::MovieIOPAlloc(unsigned int size, const char *name) {
    unsigned int size2 = (size + 0x7FF) & ~0x7FFu;
    unsigned int temp;
    if ((temp = sceSifAllocIopHeap(size2)) == 0) {
        printf("Cannot allocate % bytes of IOP memory for %s\n", size, name);
        CdsAssert((char *)"movie.cpp", 0x8D, (char *)"0");
    } else {
        printf("Allocated %7d bytes of IOP memory at %d(%x) for %s\n", size, temp, temp, name);
    }
    return temp;
}

// FUNCTION: 0x001FF9B0 MovieMemAlign64__5MovieFUiPCc
int Movie::MovieMemAlign64(unsigned int size, const char *name) {
    void *temp = MemMgr.AllocateAligned((int)size, 0x40);
    if (temp == 0) {
        CdsAssert((char *)"movie.cpp", 0x76, (char *)"0");
    } else {
        printf("Allocated %7d bytes of EE memory at x%7x for %s\n", size, temp, name);
    }
    return (int)temp;
}
