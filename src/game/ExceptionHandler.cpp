#include "types.h"

typedef struct { int x; } ExceptionContext;
extern char gszErrorBuf[256];
extern "C" int sprintf(char *, const char *, ...);
extern "C" int printf(const char *, ...);
void ExceptionCleanup();
void DisplayExceptionMessage(char *pMsg, bool bFatal, bool bReboot);

// DRAFT: 0x0020C240 bus_exception_handler_load_or_store__FUiUiUiUiUiP1 unscored
void bus_exception_handler_load_or_store(unsigned int a, unsigned int b, unsigned int pc, unsigned int d, unsigned int e, ExceptionContext *ctx)
{
    ExceptionCleanup();
    sprintf(gszErrorBuf, "\nBus error exception (data load or store) PC = 0x%08X\n\n", pc);
    printf(gszErrorBuf);
    sprintf(gszErrorBuf, "Machine Exception(load or fetch) PC = 0x%08X", pc);
    DisplayExceptionMessage(gszErrorBuf, true, false);
}

// DRAFT: 0x0020C2C0 bus_exception_handler_fetch__FUiUiUiUiUiP1 unscored
void bus_exception_handler_fetch(unsigned int a, unsigned int b, unsigned int pc, unsigned int d, unsigned int e, ExceptionContext *ctx)
{
    ExceptionCleanup();
    sprintf(gszErrorBuf, "\nBus error exception (instruction fetch) PC = 0x%08X\n\n", pc);
    printf(gszErrorBuf);
    sprintf(gszErrorBuf, "Machine Exception(load or fetch) PC = 0x%08X", pc);
    DisplayExceptionMessage(gszErrorBuf, true, false);
}

// DRAFT: 0x0020C340 address_exception_handler_store__FUiUiUiUiUiP1 unscored
void address_exception_handler_store(unsigned int a, unsigned int b, unsigned int pc, unsigned int d, unsigned int e, ExceptionContext *ctx)
{
    ExceptionCleanup();
    sprintf(gszErrorBuf, "\nAddress error exception (store).\nInvalid Pointer access at  PC = 0x%08X\n\n", pc);
    printf(gszErrorBuf);
    sprintf(gszErrorBuf, "Machine Exception(load or fetch) PC = 0x%08X", pc);
    DisplayExceptionMessage(gszErrorBuf, true, false);
}

// DRAFT: 0x0020C3C0 address_exception_handler_load_or_fetch__FUiUiUiUiUiP1 unscored
void address_exception_handler_load_or_fetch(unsigned int a, unsigned int b, unsigned int pc, unsigned int d, unsigned int e, ExceptionContext *ctx)
{
    ExceptionCleanup();
    sprintf(gszErrorBuf, "\nAddress error exception (load or instruction fetch).\nInvalid Pointer access at PC = 0x%08X\n\n", pc);
    printf(gszErrorBuf);
    sprintf(gszErrorBuf, "Machine Exception(load or fetch) PC = 0x%08X", pc);
    DisplayExceptionMessage(gszErrorBuf, true, false);
}

// DRAFT: 0x0020C440 tlb_exception_handler_store__FUiUiUiUiUiP1 unscored
void tlb_exception_handler_store(unsigned int a, unsigned int b, unsigned int pc, unsigned int d, unsigned int e, ExceptionContext *ctx)
{
    ExceptionCleanup();
    sprintf(gszErrorBuf, "\nTLB mismatch exception (store).\nInvalid Pointer access at PC = 0x%08X\n\n", pc);
    printf(gszErrorBuf);
    sprintf(gszErrorBuf, "Machine Exception(store) PC = 0x%08X", pc);
    DisplayExceptionMessage(gszErrorBuf, true, false);
}
