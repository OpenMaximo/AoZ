# CodeWarrior: address arithmetic

- An `addu` whose operand order alone differs can flip with a cast on one operand.
- `addiu v1,base,K; addu v1,v1,i` (base first) is integer pointer arithmetic: `*(char *)((unsigned int)p + K + i)`.
- A load displacement that differs while registers agree reads the wrong member: fix the address first.
- An integer-typed pointer parameter (`(unsigned int)buf`) changes argument scheduling.
