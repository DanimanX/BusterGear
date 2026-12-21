/* ROM 0x060138A4  FUN_060138a4  size=0x9C */
// @func 0x060138A4 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_060138a4(int param_1)

{
  int iVar1;
  
  if (*DAT_06013988 == '\x01') {
    if (param_1 != 0) {
      (*(code *)PTR_FUN_0601398c)(1);
    }
    iVar1 = (*(code *)PTR_FUN_06013990)();
    if (iVar1 < 0) {
      iVar1 = FUN_06013b6a(0xfffffff9);
      return iVar1;
    }
    iVar1 = *DAT_06013994 + (int)DAT_06013984;
    *(undefined4 *)(iVar1 + 8) = 0;
    *(undefined4 *)(iVar1 + 0xc) = 0;
    *(undefined4 *)(iVar1 + 4) = 0;
    FUN_06012c58(0);
    if (param_1 != 0) {
      (*(code *)PTR_FUN_0601398c)(0);
    }
    iVar1 = FUN_06012bac(*DAT_06013998,param_1);
  }
  else if (param_1 == 0) {
    iVar1 = (*(code *)PTR_FUN_06013990)();
    if (iVar1 < 0) {
      iVar1 = -7;
      goto LAB_06013926;
    }
  }
  else {
    iVar1 = FUN_06013e7c(param_1);
    if (iVar1 < 1) {
LAB_06013926:
      iVar1 = FUN_06013b6a(iVar1);
      return iVar1;
    }
  }
  FUN_06012c58(param_1);
  FUN_06013b6a(0);
  return iVar1;
}
