#include "types.h"

extern char gszErrorBuf[256];
extern "C" int sprintf(char *, const char *, ...);
extern "C" int printf(const char *, ...);
void ExceptionCleanup();
void DisplayExceptionMessage(char *pMsg, bool bFatal, bool bReboot);

// FUNCTION: 0x0020C240 bus_exception_handler_load_or_store__FUiUiUiUiUiP1
void bus_exception_handler_load_or_store(unsigned int a, unsigned int b, unsigned int pc, unsigned int d, unsigned int e, u_long128 *ctx)
{
    ExceptionCleanup();
    sprintf(gszErrorBuf, "\nBus error exception (data load or store) PC = 0x%08X\n\n", pc);
    printf(gszErrorBuf);
    sprintf(gszErrorBuf, "Machine Exception(load or fetch) PC = 0x%08X", pc);
    DisplayExceptionMessage(gszErrorBuf, true, false);
}

// FUNCTION: 0x0020C2C0 bus_exception_handler_fetch__FUiUiUiUiUiP1
void bus_exception_handler_fetch(unsigned int a, unsigned int b, unsigned int pc, unsigned int d, unsigned int e, u_long128 *ctx)
{
    ExceptionCleanup();
    sprintf(gszErrorBuf, "\nBus error exception (instruction fetch) PC = 0x%08X\n\n", pc);
    printf(gszErrorBuf);
    sprintf(gszErrorBuf, "Machine Exception(load or fetch) PC = 0x%08X", pc);
    DisplayExceptionMessage(gszErrorBuf, true, false);
}

// FUNCTION: 0x0020C340 address_exception_handler_store__FUiUiUiUiUiP1
void address_exception_handler_store(unsigned int a, unsigned int b, unsigned int pc, unsigned int d, unsigned int e, u_long128 *ctx)
{
    ExceptionCleanup();
    sprintf(gszErrorBuf, "\nAddress error exception (store).\nInvalid Pointer access at  PC = 0x%08X\n\n", pc);
    printf(gszErrorBuf);
    sprintf(gszErrorBuf, "Machine Exception(load or fetch) PC = 0x%08X", pc);
    DisplayExceptionMessage(gszErrorBuf, true, false);
}

// FUNCTION: 0x0020C3C0 address_exception_handler_load_or_fetch__FUiUiUiUiUiP1
void address_exception_handler_load_or_fetch(unsigned int a, unsigned int b, unsigned int pc, unsigned int d, unsigned int e, u_long128 *ctx)
{
    ExceptionCleanup();
    sprintf(gszErrorBuf, "\nAddress error exception (load or instruction fetch).\nInvalid Pointer access at PC = 0x%08X\n\n", pc);
    printf(gszErrorBuf);
    sprintf(gszErrorBuf, "Machine Exception(load or fetch) PC = 0x%08X", pc);
    DisplayExceptionMessage(gszErrorBuf, true, false);
}

// FUNCTION: 0x0020C440 tlb_exception_handler_store__FUiUiUiUiUiP1
void tlb_exception_handler_store(unsigned int a, unsigned int b, unsigned int pc, unsigned int d, unsigned int e, u_long128 *ctx)
{
    ExceptionCleanup();
    sprintf(gszErrorBuf, "\nTLB mismatch exception (store).\nInvalid Pointer access at PC = 0x%08X\n\n", pc);
    printf(gszErrorBuf);
    sprintf(gszErrorBuf, "Machine Exception(store) PC = 0x%08X", pc);
    DisplayExceptionMessage(gszErrorBuf, true, false);
}

// FUNCTION: 0x0020C4C0 tlb_exception_handler_load_or_fetch__FUiUiUiUiUiP1
void tlb_exception_handler_load_or_fetch(unsigned int a, unsigned int b, unsigned int pc, unsigned int d, unsigned int e, u_long128 *ctx)
{
    ExceptionCleanup();
    sprintf(gszErrorBuf, "\nTLB mismatch exception (load or instruction fetch).\nInvalid Pointer access at PC = 0x%08X\n\n", pc);
    printf(gszErrorBuf);
    sprintf(gszErrorBuf, "Machine Exception(load or fetch) PC = 0x%08X", pc);
    DisplayExceptionMessage(gszErrorBuf, true, false);
}

extern "C" {
void DisableIntc(int nLine);
void sceGsResetPath();
void sceDevVif0Reset();
void sceDevVif1Reset();
void sceDevVu0Reset();
void sceDevVu1Reset();
void sceDmaReset(int nMode);
void scePcStop();
void sceGsSyncPath(int nMode, int nArg);
void SetDebugHandler(int nIdx, void *pFn);
void sceDevConsInit();
void sceDevConsClose(int nCons);
int sceDevConsOpen(int x, int y, int w, int h);
void sceDevConsClear(int nCons);
}

// FUNCTION: 0x0020C650 ExceptionCleanup__Fv
void ExceptionCleanup()
{
    DisableIntc(0);
    DisableIntc(1);
    DisableIntc(2);
    DisableIntc(3);
    DisableIntc(4);
    DisableIntc(5);
    DisableIntc(6);
    DisableIntc(7);
    DisableIntc(8);
    DisableIntc(9);
    DisableIntc(10);
    sceGsResetPath();
    sceDevVif0Reset();
    sceDevVif1Reset();
    sceDevVu0Reset();
    sceDevVu1Reset();
    *(volatile int *)0x10003C20 = 6;
    sceDmaReset(1);
    scePcStop();
    sceGsSyncPath(0, 0);
}

// FUNCTION: 0x0020C710 SetupExceptionHandlers__Fv
void SetupExceptionHandlers()
{
    SetDebugHandler(2, (void *)tlb_exception_handler_load_or_fetch);
    SetDebugHandler(3, (void *)tlb_exception_handler_store);
    SetDebugHandler(4, (void *)address_exception_handler_load_or_fetch);
    SetDebugHandler(5, (void *)address_exception_handler_store);
    SetDebugHandler(6, (void *)bus_exception_handler_fetch);
    SetDebugHandler(7, (void *)bus_exception_handler_load_or_store);
}

extern int SCREEN_WIDTH;
extern int SCREEN_HEIGHT;
extern int giConsole;

// FUNCTION: 0x0020C790 InitExceptionDisplay__Fv
void InitExceptionDisplay()
{
    if (giConsole != 0) {
        sceDevConsClose(giConsole);
        giConsole = 0;
    }
    sceDevConsInit();
    int x = (0x1000 - SCREEN_WIDTH) / 2;
    int y = (0x1000 - SCREEN_HEIGHT) / 2;
    giConsole = sceDevConsOpen(x * 16 + 0x100, y * 16 + 0x100, 0x4B, 0x1E);
    sceDevConsClear(giConsole);
}

struct ExcGifTag {
    unsigned int nloop : 15;
    unsigned int eop : 1;
    unsigned int pad : 16;
    unsigned int pad2 : 14;
    unsigned int pre : 1;
    unsigned int prim0 : 1;
    unsigned int prim1 : 10;
    unsigned int flg : 2;
    unsigned int nreg : 4;
    unsigned int regs0 : 4;
    unsigned int regsRest0 : 28;
    unsigned int regsRest1 : 32;
};

extern "C" {
void sceGsSetDefAlphaEnv(void *pEnv, int nMode);
void sceGsPutDrawEnv(void *pEnv);
void FlushCache(int nMode);
void iFlushCache(int nMode);
}

struct ExcDrawEnv {
    ExcGifTag tag;
    long long d[12];
};

// DRAFT: 0x0020CA50 SetDefAlphaEnv__Fb
// DIFF 20 words: same instructions, only scheduling/register allocation of the bitfield read-modify-writes differs
void SetDefAlphaEnv(bool bIntr)
{
    ExcDrawEnv env;
    *(u_long128 *)&env.tag = 0;
    sceGsSetDefAlphaEnv(env.d, 0);
    env.d[0] = 0x44;
    env.d[8] = 1;
    env.d[9] = 0x1A;
    env.d[11] = 0x1B;
    env.tag.nloop = 6;
    env.tag.regs0 = 0xE;
    env.d[10] = 0;
    env.tag.nreg = 1;
    env.tag.eop = 1;
    if (bIntr) {
        iFlushCache(0);
    } else {
        FlushCache(0);
    }
    sceGsPutDrawEnv(&env);
}
