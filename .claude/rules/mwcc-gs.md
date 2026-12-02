# CodeWarrior: GS registers and display-list packets

- `sq zero` then masked `lhu/lbu ... and/or ... sh/sb` at +0/+1/+7/+8 are `GifTag` bitfield stores (`GsUtils.h`): `*(u_long128 *)pTag = 0; pTag->NLOOP = n; pTag->EOP = 1; pTag->NREG = 1; pTag->REGS0 = 0xE;` (`PDisplayList::SetGsRegisters`).
- A GS register word is the SDK SET-macro expression inline, one `(unsigned long)` term per field: `(unsigned long)x | ((unsigned long)y << 16) | ((unsigned long)z << 32)`; a `long long` temporary or a shared term reorders it.
- An `andi`/`sll` value merged by `and ~mask`/`or` into a loaded word is a bitfield assignment in the SDK layout (`libgraph.h`): `((Dispfb *)&m_unk158BE8)->FBP = w * h;`, `pTexEnv->m_bTCC = bFlag;`. Masking by hand reorders the loads.
- A packet from `AllocEntries` is `u_long128 *pPacket = (u_long128 *)AllocEntries(n);` addressed as `pPacket + 2`; an `int` plus byte offsets rotates the s-registers (`PDisplayList::ClearZBuffer`).
- SDK calls use their real `libgraph.h` signatures (`short`/`u_char` parameters); `int` parameters add sign extensions.
- Data/address pairs for `SetGsRegisters` whose original swaps `v0`/`v1` go through a file-local inline above the tag: `inline void SetGsRegPair(void *pEntry, long long data, long long reg) { ((long long *)pEntry)[0] = data; ((long long *)pEntry)[1] = reg; }`; the first pair stays plain stores (`PFlashScreen::Render`).
