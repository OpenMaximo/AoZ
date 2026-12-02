#ifndef STRFILE_H
#define STRFILE_H

#include "types.h"

int strFileOpen(const char *);
int strFileRead(void *, int);
void strFileClose();

#endif
