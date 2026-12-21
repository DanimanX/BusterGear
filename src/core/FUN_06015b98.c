/* ROM 0x06015B98  FUN_06015b98  size=0x1B2 */
// @func 0x06015B98 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06015b98(undefined4 param_1, int param_2, int param_3, undefined4 param_4)

{
  undefined *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 local_70;
  int iStack_6c;
  undefined1 auStack_68 [4];
  undefined1 auStack_64 [4];
  undefined4 local_60;
  undefined1 auStack_5c [12];
  undefined1 auStack_50 [8];
  char cStack_48;
  undefined1 auStack_44 [16];
  undefined1 auStack_34 [24];
  
  FUN_06015d76(auStack_34,param_1,param_3,param_4,param_1);
  puVar1 = PTR_FUN_06015bec;
  iVar7 = 0;
  iVar4 = param_2;
  for (; 0 < param_3; param_3 = param_3 + -1) {
    iVar5 = FUN_06015fd6(auStack_34,auStack_50);
    if (iVar5 != 0) {
      return iVar5;
    }
    if (cStack_48 == '\0') break;
    if ((iVar7 < 3) ||
       (iVar5 = (*(code *)PTR_FUN_06015cc8)(iVar4 + -0xc,auStack_44,0xc), iVar5 != 0)) {
      FUN_06016306(iVar4,auStack_50);
      (*(code *)puVar1)(iVar4 + 0xc,auStack_44,0xc);
    }
    iVar4 = iVar4 + 0x18;
    iVar7 = iVar7 + 1;
  }
  if ((*(uint *)(*DAT_06015ccc + (int)DAT_06015cc6) & 2) != 0) {
    (*(code *)*DAT_06015cd0)(&iStack_6c);
    iVar4 = 0;
    iVar5 = 0;
    while ((iVar5 < iStack_6c && (iVar4 < param_3))) {
      (*(code *)*DAT_06015cd4)(iVar5,&local_60);
      iVar6 = FUN_060163ee(param_2,iVar7,auStack_5c);
      if (iVar6 == 0) {
        iVar6 = (iVar7 + iVar4) * 0x18 + param_2;
        FUN_06016346(iVar6,iVar5,local_60);
        (*(code *)puVar1)(iVar6 + 0xc,auStack_5c,0xc);
        iVar4 = iVar4 + 1;
      }
      else {
        FUN_06016346(iVar6,iVar5,local_60);
      }
      iVar5 = iVar5 + 1;
    }
    iVar7 = iVar7 + iVar4;
  }
  iVar4 = (*(code *)PTR_FUN_06015cd8)();
  iVar5 = 0;
  iVar6 = 0;
  while ((iVar6 < iVar4 && (iVar5 < param_3))) {
    uVar2 = (*(code *)PTR_FUN_06015df0)(iVar6);
    iVar3 = FUN_060163ee(param_2,iVar7,uVar2);
    (*(code *)PTR_FUN_06015df4)(iVar6,auStack_68,&local_70,auStack_64);
    if (iVar3 == 0) {
      iVar3 = (iVar7 + iVar5) * 0x18 + param_2;
      FUN_06016322(iVar3,iVar6,local_70);
      uVar2 = (*(code *)PTR_FUN_06015df0)(iVar6);
      (*(code *)puVar1)(iVar3 + 0xc,uVar2,0xc);
      iVar5 = iVar5 + 1;
    }
    else {
      FUN_06016322(iVar3,iVar6,local_70);
    }
    iVar6 = iVar6 + 1;
  }
  FUN_0601644c(iVar4);
  param_2 = (iVar7 + iVar5) * 0x18 + param_2;
  *(byte *)(param_2 + -0xd) = *(byte *)(param_2 + -0xd) | 1;
  return iVar7 + iVar5;
}
