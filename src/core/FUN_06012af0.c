/* ROM 0x06012AF0  FUN_06012af0  size=0xBC */
// @func 0x06012AF0 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06012af0(int param_1, uint param_2, int *param_3)

{
  int iVar1;
  
  *DAT_06012bd8 = 0;
  if ((param_1 < 1) || (0x18 < param_1)) {
    iVar1 = -5;
  }
  else if ((param_2 & 3) == 0) {
    if ((param_3 == (int *)0x0) ||
       ((((*param_3 == 0 || (*param_3 == 1)) && (1 < param_3[1])) && (param_3[2] != 0)))) {
      (*(code *)*DAT_06012bdc)((int)DAT_06012bd4,0);
      *DAT_06012be0 = param_2;
      FUN_060139cc(param_1);
      (*(code *)PTR_FUN_06012be4)(param_3 == (int *)0x0);
      if (param_3 == (int *)0x0) {
        iVar1 = (*(code *)PTR_FUN_06012be8)(0xfffffff9);
        return iVar1;
      }
      (*(code *)PTR_FUN_06012bec)();
      (*(code *)PTR_FUN_06012bf0)();
      iVar1 = FUN_060138a4(param_3);
      if (iVar1 < 0) {
        iVar1 = (*(code *)PTR_FUN_06012be8)(iVar1);
        return iVar1;
      }
      (*(code *)PTR_FUN_06012be8)(0);
    }
    else {
      iVar1 = -4;
    }
  }
  else {
    iVar1 = -0x15;
  }
  return iVar1;
}
