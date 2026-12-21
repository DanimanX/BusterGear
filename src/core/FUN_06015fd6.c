/* ROM 0x06015FD6  FUN_06015fd6  size=0x316 */
// @func 0x06015FD6 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06015fd6(int *param_1, int *param_2)

{
  int iVar1;
  undefined1 uVar4;
  int iVar2;
  byte bVar5;
  char cVar6;
  undefined2 uVar3;
  uint uVar7;
  byte *pbVar8;
  byte *pbVar9;
  uint uVar10;
  int local_2c;
  int iStack_28;
  byte bStack_24;
  
  if (*param_1 == 0) {
    *(undefined1 *)(param_2 + 2) = 0;
    return 0;
  }
  uVar4 = FUN_06015f56(param_1,&local_2c);
  *(undefined1 *)(param_2 + 2) = uVar4;
  if (local_2c != 0) {
    return local_2c;
  }
  if (*(char *)(param_2 + 2) == '\0') {
    return 0;
  }
  FUN_06015e72(param_1,&local_2c);
  if (local_2c != 0) {
    return local_2c;
  }
  iVar2 = FUN_06015ef2(param_1,&local_2c);
  *param_2 = iVar2 + DAT_06016070;
  if (local_2c != 0) {
    return local_2c;
  }
  iVar2 = FUN_06015ef2(param_1,&local_2c);
  param_2[1] = iVar2;
  if (local_2c != 0) {
    return local_2c;
  }
  iVar2 = 0;
  do {
    FUN_06015e72(param_1,&local_2c);
    if (local_2c != 0) {
      return local_2c;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 7);
  bStack_24 = FUN_06015e72(param_1,&local_2c);
  if (local_2c != 0) {
    return local_2c;
  }
  uVar4 = FUN_06015e72(param_1,&local_2c);
  *(undefined1 *)((int)param_2 + 10) = uVar4;
  if (local_2c != 0) {
    return local_2c;
  }
  uVar4 = FUN_06015e72(param_1,&local_2c);
  *(undefined1 *)((int)param_2 + 0xb) = uVar4;
  if (local_2c != 0) {
    return local_2c;
  }
  FUN_06015eaa(param_1,&local_2c);
  if (local_2c != 0) {
    return local_2c;
  }
  bVar5 = FUN_06015e72(param_1,&local_2c);
  if (local_2c != 0) {
    return local_2c;
  }
  uVar10 = (uint)bVar5;
  iStack_28 = uVar10 + 0x21;
  iVar2 = 0;
  pbVar9 = (byte *)(param_2 + 3);
  do {
    if (uVar10 < 9) {
      uVar7 = uVar10;
    }
    else {
      uVar7 = 8;
    }
    pbVar8 = &UNK_00000008;
    if ((int)uVar7 <= iVar2) break;
    bVar5 = FUN_06015e72(param_1,&local_2c);
    iVar2 = iVar2 + 1;
    if (local_2c != 0) {
      return local_2c;
    }
    if (bVar5 == 0x3b) break;
    *pbVar9 = bVar5;
    pbVar8 = pbVar9 + 1;
    pbVar9 = pbVar8;
  } while (bVar5 != 0x2e);
  iVar1 = local_2c;
  if (bVar5 == 0x3b) {
    while( true ) {
      local_2c = iVar1;
      if ((int)uVar10 <= iVar2) break;
      FUN_06015e72(param_1,&local_2c);
      iVar2 = iVar2 + 1;
      iVar1 = 0;
      if (local_2c != 0) {
        return local_2c;
      }
    }
  }
  else if (bVar5 != 0x2e) {
    do {
      if ((int)uVar10 <= iVar2) goto LAB_060161de;
      cVar6 = FUN_06015e72(param_1,&local_2c);
      iVar2 = iVar2 + 1;
      if (local_2c != 0) {
        return local_2c;
      }
    } while (cVar6 != '.');
    *pbVar9 = 0x2e;
    pbVar8 = pbVar9 + 1;
    pbVar9 = pbVar8;
  }
LAB_060161de:
  if (iVar2 < (int)uVar10) {
    bVar5 = FUN_06015e72(param_1,&local_2c);
    iVar2 = iVar2 + 1;
    if (local_2c != 0) {
      return local_2c;
    }
    iVar1 = local_2c;
    if (bVar5 == 0x3b) goto joined_r0x060161a4;
    if (((int)pbVar9 - (int)pbVar8 < 4) && ((int)pbVar9 - (int)(param_2 + 3) < 0xc)) {
      *pbVar9 = bVar5;
      pbVar9 = pbVar9 + 1;
    }
    goto LAB_060161de;
  }
LAB_060161e2:
  if ((int)pbVar9 - (int)(param_2 + 3) < 0xc) {
    *pbVar9 = 0;
  }
  if ((uVar10 + 1 & 1) != 0) {
    FUN_06015e72(param_1,&local_2c);
    if (local_2c != 0) {
      return local_2c;
    }
    iStack_28 = iStack_28 + 1;
  }
  if (*(char *)(param_2 + 3) == '\0') {
    (*(code *)PTR_FUN_060162e0)();
  }
  else if (*(char *)(param_2 + 3) == '\x01') {
    (*(code *)PTR_FUN_060162e0)();
  }
  if (iStack_28 < (int)(uint)*(byte *)(param_2 + 2)) {
    FUN_06015f3a(param_1,&local_2c);
    if (local_2c != 0) {
      return local_2c;
    }
    bVar5 = FUN_06015e72(param_1,&local_2c);
    *(byte *)((int)param_2 + 9) = bVar5 & 0xf8;
    if (local_2c != 0) {
      return local_2c;
    }
    FUN_06015e72(param_1,&local_2c);
    if (local_2c != 0) {
      return local_2c;
    }
    FUN_06015e8e(param_1,&local_2c);
    if (local_2c != 0) {
      return local_2c;
    }
    uVar4 = FUN_06015e72(param_1,&local_2c);
    *(undefined1 *)((int)param_2 + 0x19) = uVar4;
    if (local_2c != 0) {
      return local_2c;
    }
    for (iVar2 = iStack_28 + 9; iVar2 < (int)(uint)*(byte *)(param_2 + 2); iVar2 = iVar2 + 1) {
      FUN_06015e72(param_1,&local_2c);
      if (local_2c != 0) {
        return local_2c;
      }
    }
  }
  else {
    if ((bStack_24 & 2) == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = DAT_060162d8;
    }
    *(char *)((int)param_2 + 9) = (char)uVar3;
    *(undefined1 *)((int)param_2 + 0x19) = 0;
  }
  return 0;
joined_r0x060161a4:
  while (local_2c = iVar1, iVar2 < (int)uVar10) {
    FUN_06015e72(param_1,&local_2c);
    iVar2 = iVar2 + 1;
    iVar1 = 0;
    if (local_2c != 0) {
      return local_2c;
    }
  }
  goto LAB_060161e2;
}
