# CodeWarrior: PArray and PList walks

- PArray: count +0, cursor +4, storage +8. A walk `sw $zero,cur; lw cnt; beqz; lw data; b; lw 0(data)`, then `cur+1; sw; sltu; beqz; ...; lw` is `cur = 0; for (p = (T *)(cnt != 0 ? data[0] : 0); p != 0; p = (T *)(++cur < cnt ? data[cur] : 0))` (`Interface::DeleteMeshLayer`).
- The next element is a ternary, `unsigned int i = m_nIdx + 1; m_nIdx = i; p = (i < m_nCount) ? m_ppData[m_nIdx] : 0;`; an `if` leaves an extra join `nop` or `b` (`EffectAPI.cpp`, `FontManager::EnableAllText`).
- When element and storage types differ, cast the whole ternary, `p = (T *)(i < cnt ? data[cur] : 0);`; casting one arm changes the code (`EntityManager::Animate`).
- A loop entered by `b` to a bottom test that reads `count` twice (`sltu v0,$zero,v1` at the bottom, `sltu $at,$zero,v1` in the body) is `for (unsigned int i = 0; i < arr.m_count; i++)` with the inline read `(i < arr.m_count) ? arr.m_data[i] : 0` (`Pickup::SoulSuckerInRange`).
- Bounds-checked reads that each reload the count (`lw v0,8(v1); sltu; beqz`, else arm by `b`) are separate inline accessors: `inline int GetSize(T *p, unsigned int i) { if (i < p->m_nCount) { return p->m_aEntry[i].nSize; } return 0; }` called as `GetSize((T *)m_p, i)` (`PStaticInstanceGroup::Render`).
- A walk storing a cursor at `list+0xC` (`cur==0 → head->item`, else `cur->next`) is `PList.h`'s inline `for (p = (T *)list.GetFirst(); p; p = (T *)list.GetNext())`; hand-written cursors miss (`CameraCutManager::GetNextCutCamera`).
- A loop over a member array whose assert names it (`"m_pItems[iItem]->IsValid()"`) indexes the member, `m_pItems[iItem]`, not a byte-offset slot pointer (`Peddler::HideItems`).
