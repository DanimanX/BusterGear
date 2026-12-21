/* ROM 0x06012BAC  FUN_06012bac  size=0x8C */
// @func 0x06012BAC DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06012bac(undefined4 param_1, int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 local_c [2];
  
  if (param_2 != 0) {
    iVar1 = FUN_06012e0e();
    if (iVar1 == 0) {
      return *(int *)((int)DAT_06012ce0 + *DAT_06012cec);
    }
    FUN_06013026(iVar1,0,local_c);
    iVar2 = (*(code *)PTR_FUN_06012cf0)(iVar1,param_2,local_c[0]);
    FUN_06012e92(iVar1);
    return iVar2;
  }
  if (*(int *)(*DAT_06012be0 + (int)DAT_06012bd6) != 0) {
    iVar1 = (*(code *)PTR_FUN_06012be8)(0xfffffff9);
    return iVar1;
  }
  iVar1 = (*(code *)PTR_FUN_06012ce4)();
  if (iVar1 < 0) {
    iVar1 = (*(code *)PTR_FUN_06012ce8)();
    return iVar1;
  }
  return iVar1;
}
