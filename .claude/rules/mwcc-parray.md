# CodeWarrior: PArray walks

- PArray is count +0, cursor +4, storage +8: `cur = 0; for (p = (T *)(cnt ? data[0] : 0); p; p = (T *)(++cur < cnt ? data[cur] : 0))`.
- The next element is a ternary over the whole expression; an `if` or a cast on one arm adds a `nop` or `b`.
- A bottom test reading `count` twice is `for (unsigned int i = 0; i < a.m_count; i++)` with `(i < a.m_count) ? a.m_data[i] : 0`.
- Reads that each reload the count are separate inline accessors taking the container pointer.
