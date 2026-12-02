# GOAL

Maximo: The Army of Zin (USA, PS2, SLUS-20722) reaches a 100% byte-for-byte C/C++ match of its game code, with `ninja` ending in `build/SLUS_207.22: OK`.

- SDK and third-party code come from original objects (`tools/sdklink.py`); only pieces verified as unobtainable get decompiled.
- Original asm never counts as matched; inline asm holds only instructions the compiler cannot emit.
- Progress: `tools/progress.py`; live treemap: `tools/live.py` (port 8722).
