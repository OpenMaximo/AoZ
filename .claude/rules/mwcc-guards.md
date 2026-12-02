# CodeWarrior: guards and early returns

- `bnez`/`bne` into the body plus an unthreaded `b` to the epilogue (`ld ra` in its slot) is `if (!a || !b) { return; } body;`; nested `if`s and `&&` thread to one `beqz` (`PFogTexture::Update`).
- `beqz a -> exit; beqz b -> body; b exit` is `if (!a || b) return;`.
- A false arm that is `beqz` straight to the epilogue with `daddu v0,zero,zero` in the slot wraps the body: `if (a || b) { ...; } return 0;`, not `if (!(a || b)) return 0;`. Two stores scheduled before a call are both written before it (`EntityBaseClass::CheckSleep`).
- An epilogue restoring `f20` before `s4`, where ours restores `s4` first, is an early `if (m_p == 0) { return; }` instead of wrapping the body (`PCutScenePlayer::SetBgNodesOpacity`).
- An exit `beq`/`bne` whose delay slot is `nop` in the original, where ours fills it with the next call's setup, needs `return;` right after that final call (`Tinker::OnTouchEvent`).
- `beq x,K` to the shared `addiu v0,1` return with a `nop` slot is one merged guard: `if (a && x != K) { ... return 0; } return 1;`; nested `if`s put `addiu v0,1` in the slot (`EntityBaseClass::AddToLoad`).
- An early `return 0;` inside a retry loop, not `r = 0; goto done;`, gives the `b` past the loop-exit `nop` (`PCDFile::Read`).
- Branches where every path yields the argument (`beqz v0,L1; beq a1,v0,L2; L1: v0=a1; L2: a1=v0`) are a redundant select kept by the compiler: `n = m_x; if (n == 0 || nArg != n) { n = nArg; }`.
- A function ending `sb v0,off(s0); lbu v0,off(s0)` whose early exit leaves `v0` unset returns the stored member from a non-void function with a bare early `return;` (`unsigned char PGrid::Animate`); `bool` adds `sltu`, `return m_bEnabled;` early adds a `b`.
- Store order and local declaration order set instruction order; separate early returns or a duplicated tail replace a shared exit.
