/* ROM 0x06013278  FUN_06013278  size=0xDE */
// @func 0x06013278 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

u32 FUN_06013278(int param_1, int param_2, undefined4 param_3, undefined4 param_4)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  uint local_34;
  int iStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  int iStack_24;
  
  iStack_30 = param_2;
  uStack_2c = param_3;
  uStack_28 = param_4;
  if (param_1 == 0) {
    uVar3 = 0xfffffff5;
  }
  else {
    iVar5 = param_1 + 0x6c;
    iVar4 = *(int *)(param_1 + 0x20);
    iStack_24 = param_1 + 0xc;
    iVar2 = FUN_06012f5a(param_1);
    iVar4 = iVar4 - iVar2;
    if (iVar4 < iStack_30) {
    }
    else {
      iVar4 = iStack_30;
    }
    if (iVar4 < 0) {
      uVar3 = 0xffffffef;
    }
    else {
      bVar1 = *(int *)(param_1 + 4) == 0;
      if (bVar1) {
        FUN_060140a8(param_1 + 0xc,iVar4);
      }
      *(undefined4 *)(param_1 + 4) = 1;
      FUN_0601307e(param_1,0,0,0,&local_34);
      if ((local_34 & 0x40) == 0) {
        if ((*(int *)(param_1 + 0xa0) == 0) || (*(int *)(param_1 + 0xa0) == 6)) {
          (*(code *)PTR_FUN_06013400)(iVar5,iVar4);
          (*(code *)PTR_FUN_06013404)(iVar5,uStack_2c,uStack_28,1);
          (*(code *)PTR_FUN_06013408)(iVar5);
          bVar1 = true;
        }
      }
      else {
        (*(code *)PTR_FUN_06013400)(iVar5,0);
        (*(code *)PTR_FUN_06013404)(iVar5,0,0,1);
      }
      if (bVar1) {
        FUN_06013bc8(param_1);
        uVar3 = 0;
        *(undefined4 *)(param_1 + 8) = 1;
      }
      else {
        uVar3 = 0xfffffff0;
      }
    }
  }
  FUN_06013b6a(uVar3);
  return 0;
  return 0;
}
