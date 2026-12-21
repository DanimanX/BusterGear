/* ROM 0x06013108  FUN_06013108  size=0x92 */
// @func 0x06013108 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06013108(undefined4 param_1, int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = FUN_06012e0e();
  if (iVar1 == 0) {
    iVar2 = *(int *)((int)DAT_060131da + *DAT_060131e0);
  }
  else {
    iVar2 = FUN_06012ec8(iVar1,param_2,0);
    if (iVar2 < 0) {
      iVar1 = FUN_06013b6a(0xfffffff1);
      return iVar1;
    }
    iVar3 = *(int *)(iVar1 + 0x1c);
    iVar2 = iVar3;
    if (iVar3 == 0) {
      iVar3 = (int)DAT_060131dc;
      iVar2 = (int)DAT_060131de;
    }
    (*(code *)PTR_FUN_060131e4)(iVar3,*(int *)(iVar1 + 0x20) - param_2,iVar2);
    iVar2 = FUN_0601319a(iVar1);
    FUN_06012e92(iVar1);
    if (-1 < iVar2) {
      FUN_06013b6a(0);
    }
  }
  return iVar2;
}
