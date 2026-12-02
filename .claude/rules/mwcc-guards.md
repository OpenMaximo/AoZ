# CodeWarrior: guards

- `bnez` into the body plus an unthreaded `b` to the epilogue is `if (!a || !b) { return; } body;`.
- `beqz a -> exit; beqz b -> body; b exit` is `if (!a || b) return;`.
- `beqz` to the epilogue with `daddu v0,zero` in its slot wraps the body: `if (a || b) { ... } return 0;`.
- An epilogue restoring `f20` before `s4` is an early `if (m_p == 0) { return; }` instead of a wrapped body.
