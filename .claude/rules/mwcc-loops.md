---
paths:
  - "src/game/{Interface.cpp,PCutScenePlayer.cpp,PMNode.cpp,PSound.cpp,PWorld.cpp,sound.c}"
---

# CodeWarrior: loops

- A loop entered by `b` to a bottom test, where ours tests at the top, is `i = 0; goto test; loop: ...; test: if (i < n) goto loop;`.
- A `for` entry test is `sltu $at,$zero,n; beqz $at`; a `do`/`while` under `if (n != 0)` gives `beqz n`.
- Counter init in the guard's slot, offset init on the fall-through: `unsigned int i = 0; if (i < n) { unsigned int off = 0; do { ... } while (++i < n); }`.
- `addiu a0,v1,1; sw a0,i` then a compare on `a0` is `++arr->m_i < arr->m_n` in the condition.
- A terminator tested at entry and after the bottom read is tested twice in source too: before the `while` and at its end.
