# CodeWarrior: PList and member arrays

- A cursor stored at `list+0xC` is `PList.h`'s inline `for (p = (T *)l.GetFirst(); p; p = (T *)l.GetNext())`.
- A member array an assert names (`"m_pItems[iItem]"`) is indexed as a member, not through a byte-offset pointer.
