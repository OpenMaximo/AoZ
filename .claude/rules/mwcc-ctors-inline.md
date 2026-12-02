---
paths:
  - "src/game/{Interface.cpp,PMeshNode.cpp,PSkeleton.cpp}"
---

# CodeWarrior: inlined constructors

- Inlined base ctors spilling `this` to separate slots are nested blocks, one `unsigned char *volatile pBase = pRaw;` per level; the first vtable store uses the raw pointer.
- An inline member ctor (one load, many stores) is a plain `char *h = (char *)pThis + off;` block.
