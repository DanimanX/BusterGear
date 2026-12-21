/* ROM 0x06013E7C  FUN_06013e7c  size=0x66 */
// @func 0x06013E7C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06013e7c(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 auStack_18 [4];
  undefined4 uStack_14;
  
  iVar1 = FUN_06013dc0(auStack_18);
  if (iVar1 == 0) {
    uVar2 = (undefined4)(FUN_06013aa8());
    iVar3 = FUN_06013c58(uVar2,auStack_18,0);
  }
  else {
    iVar3 = 0;
  }
  if ((((*(uint *)((int)DAT_06013f3c + *DAT_06013f44) & 1) == 0) || (iVar3 != 0)) &&
     (iVar1 = (*(code *)PTR_FUN_06013f48)(iVar3,param_1,uStack_14), iVar3 != 0)) {
    (*(code *)PTR_FUN_06013f4c)(iVar3);
  }
  return iVar1;
}
