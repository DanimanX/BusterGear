/* ROM 0x06017468  FUN_06017468  size=0x12A */
// @func 0x06017468 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06017468(int param_1, int *param_2, undefined4 *param_3)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = *(int *)(param_1 + 0x54) - *(int *)(param_1 + 0x58);
  *param_2 = iVar3;
  iVar4 = *(int *)(param_1 + 0x5c);
  if (iVar3 < iVar4) {
    iVar4 = iVar3;
  }
  *param_2 = iVar4;
  uVar2 = (*(code *)PTR_FUN_060175a0)(param_1 + 0x1c);
  iVar4 = FUN_0601729e(param_1,uVar2);
  piVar1 = DAT_060175a4;
  iVar4 = *(int *)(param_1 + 4) + iVar4;
  if (*(int *)(param_1 + 0x4c) == 1) {
    iVar3 = (*(code *)PTR_FUN_060175ac)(param_1,DAT_060175a8,0);
    if (iVar3 < 0) {
      iVar3 = 0;
    }
    if ((0 < iVar3) && (iVar4 < *(int *)(*DAT_060175a4 + (int)DAT_0601759c))) {
      iVar3 = iVar3 - (*(int *)(*piVar1 + (int)DAT_0601759c) - iVar4);
    }
  }
  else {
    iVar3 = 0;
  }
  if (iVar3 < *param_2) {
    *param_2 = *param_2 - iVar3;
    *(int *)(param_1 + 0x44) = iVar4;
    iVar4 = (*(code *)PTR_FUN_060175a0)(param_1 + 0x1c);
    iVar4 = FUN_0601729e(param_1,*param_2 + iVar4);
    *(int *)(param_1 + 0x48) = iVar4 + *(int *)(param_1 + 4);
    if ((((*(int *)(param_1 + 0x44) < *(int *)(*piVar1 + (int)DAT_0601759c)) ||
         (*(int *)(*piVar1 + (int)DAT_0601759e) <= *(int *)(param_1 + 0x44))) ||
        (*(int *)(param_1 + 0x48) <= *(int *)(*piVar1 + (int)DAT_0601759c))) ||
       (*(int *)(*piVar1 + (int)DAT_0601759e) < *(int *)(param_1 + 0x48))) {
      uVar2 = 1;
    }
    else {
      *(undefined4 *)(*piVar1 + (int)DAT_0601759c) = *(undefined4 *)(param_1 + 0x44);
      *param_3 = 1;
      uVar2 = 0;
    }
  }
  else {
    iVar3 = *(int *)(param_1 + 0x58) + *param_2;
    *(int *)(param_1 + 0x58) = iVar3;
    if (*(int *)(param_1 + 0x54) == iVar3) {
      iVar4 = (int)DAT_0601759e;
      *param_3 = 4;
      *(undefined4 *)(*piVar1 + iVar4 + -4) = *(undefined4 *)(*piVar1 + iVar4);
    }
    else {
      iVar3 = (int)DAT_0601759c;
      *param_3 = 2;
      *(int *)(*piVar1 + iVar3) = iVar4;
    }
    uVar2 = 0;
  }
  return uVar2;
}
