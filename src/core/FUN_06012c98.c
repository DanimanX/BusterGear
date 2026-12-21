/* ROM 0x06012C98  FUN_06012c98  size=0x48 */
// @func 0x06012C98 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06012c98(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  
  piVar3 = (int *)(*DAT_06012cec + (int)DAT_06012ce2);
  if ((piVar3[2] == 0) || (*piVar3 != 1)) {
    uVar2 = 0xfffffff8;
  }
  else {
    iVar1 = (*(code *)PTR_FUN_06012cf8)(piVar3[2],param_1,piVar3[1]);
    if (-1 < iVar1) {
      FUN_06013b6a(0);
      return iVar1;
    }
    uVar2 = 0xfffffff7;
  }
  iVar1 = FUN_06013b6a(uVar2);
  return iVar1;
}
