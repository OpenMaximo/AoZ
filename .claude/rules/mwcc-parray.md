---
paths:
  - "src/game/{CameraCutscene.cpp,EntityManager.cpp,Interface.cpp,PLightManager.cpp,PStaticInstanceGroup.cpp,Peddler.cpp,Pickup.cpp}"
---

# CodeWarrior: PArray and PList walks

- PArray is count +0, cursor +4, storage +8: `cur = 0; for (p = (T *)(cnt ? data[0] : 0); p; p = (T *)(++cur < cnt ? data[cur] : 0))`; an `if` or a cast on one arm adds a `nop` or `b`.
- A bottom test reading `count` twice is `for (unsigned int i = 0; i < a.m_count; i++)` with `(i < a.m_count) ? a.m_data[i] : 0`.
- Reads that each reload the count are separate inline accessors taking the container pointer.
- A cursor stored at `list+0xC` is `PList.h`'s inline `for (p = (T *)l.GetFirst(); p; p = (T *)l.GetNext())`.
- A member array an assert names (`"m_pItems[iItem]"`) is indexed as a member, not through a byte-offset pointer.
