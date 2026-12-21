/* ROM 0x06012EC8  FUN_06012ec8  size=0x92 */
// @func 0x06012EC8 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06012ec8(int param_1, int param_2, int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int local_1c;
  undefined4 uStack_18;
  
  if (param_1 == 0) {
    uVar2 = 0xfffffff5;
  }
  else {
    iVar3 = *DAT_060130f8 + 4 + *(int *)(param_1 + 0x28) * 0x10;
    FUN_06013026(param_1,0,&local_1c);
    if (param_3 == 1) {
      iVar1 = (**(code **)(iVar3 + 0xc))(param_1 + 0xc);
      param_2 = param_2 + iVar1;
    }
    else if (param_3 == 2) {
      param_2 = param_2 + local_1c;
    }
    else if (param_3 != 0) {
      uVar2 = 0xfffffff3;
      goto LAB_06012f26;
    }
    if (-1 < param_2) {
      if (local_1c < param_2) {
        uVar2 = FUN_06013b6a(0xfffffff4);
        return uVar2;
      }
      uStack_18 = (**(code **)(iVar3 + 8))(param_1 + 0xc,param_2);
      FUN_06013b6a(0);
      return uStack_18;
    }
    uVar2 = 0xfffffff4;
  }
LAB_06012f26:
  uVar2 = FUN_06013b6a(uVar2);
  return uVar2;
}
