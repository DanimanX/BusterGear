/* ROM 0x06013DC0  FUN_06013dc0  size=0x9C */
// @func 0x06013DC0 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06013dc0(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int local_10 [2];
  
  if ((*(uint *)(*DAT_06013e44 + (int)DAT_06013e30) & 1) == 0) {
    iVar1 = -2;
  }
  else {
    iVar1 = FUN_06013ce8((int)DAT_06013e32 + *DAT_06013e44);
    if (iVar1 == 0) {
      iVar3 = *DAT_06013e44 + (int)DAT_06013e32 + (int)DAT_06013e34;
      (*(code *)PTR_FUN_06013e48)(param_1,iVar3 + 6,4);
      iVar2 = (int)DAT_06013e36;
      iVar1 = *param_1;
      *param_1 = iVar1 + iVar2;
      if (iVar1 + iVar2 < (int)DAT_06013e2c) {
        iVar1 = -3;
      }
      else {
        (*(code *)PTR_FUN_06013e48)(local_10,iVar3 + 0xe,4);
        if (local_10[0] < 1) {
          iVar1 = -3;
        }
        else {
          iVar2 = (int)DAT_06013f38;
          iVar1 = (*(code *)PTR_FUN_06013f40)();
          param_1[1] = iVar1 * iVar2;
          *(undefined1 *)((int)param_1 + 10) = 0;
          *(char *)((int)param_1 + 0xb) = (char)DAT_06013f3a;
          iVar1 = 0;
          *(undefined1 *)(param_1 + 2) = 0;
          *(undefined1 *)((int)param_1 + 9) = 0;
        }
      }
    }
  }
  return iVar1;
}
