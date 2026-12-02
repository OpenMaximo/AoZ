# CodeWarrior: loop shapes

- A loop entered by `b` to a bottom test (often `nop` before it), where ours tests at the top and branches back with `bnez`, is goto-entered: `i = 0; goto test; loop: body; i++; test: if (i < n) goto loop;` (`SOUND_CountFreeSPUChannels`, `HudHint::EnableBG`).
- A `for` entry test is `sltu $at,$zero,n; beqz $at`; a `do`/`while` under `if (n != 0)` gives `beqz n` (`PCutScenePlayer::KillActorFx`).
- A guard whose slot holds the counter init, with the byte-offset init on the fall-through path, is `unsigned int i = 0; if (i < n) { unsigned int nOffset = 0; do { ...; nOffset += SIZE; } while (++i < n); }` (`PWorld::AttachFxTriggersToNodes`).
- Two loop variables take registers in declaration order and inits in statement order: `unsigned int off; unsigned int i; for (i = 0, off = 0; ...)` (`EntityManager::PutApparitionsToSleep`).
- Increments in a `for` header run in written order: `off += 4, i++`; a strided update after the counter is `for (i = 0; i < 16; i++, bit += bit)` (`Pad::RemapButton`).
- `lw v1,i; addiu a0,v1,1; sw a0,i` then a compare on `a0` is a pre-increment in the condition: `(++arr->m_unk4 < arr->m_unk0) ? ... : 0` (`PMNode::CopyMNode`).
- A terminator tested at entry and after the bottom read: `if (tag == 9) return 1; while (tag == 8) { ...; tag = 0; if (Read(&tag,4) != 4) return 0; if (tag == 9) return 1; } return 0;` (`PMNode::LoadBone`).
- A search whose match arm is `bne` to advance, then `b` over `nop` to a shared exit, with `p = 0` after the loop, is a `static inline` finder: `for (...) { if (match) return node; } return 0;` (`FindLightNodeIn` in `PLightManager.cpp`).
- A match arm `b exit` with `daddu v0,p` in the slot and `v0 = 0` before the loop is `T *pFound = 0; for (...) { if (match) { pFound = p; break; } } return pFound;` (`PSound::GetSpotInfo`).
- Short-loop nop padding and per-pass `sll i,2` are compiler and pragma matters: `mwcc-compilers.md`.
