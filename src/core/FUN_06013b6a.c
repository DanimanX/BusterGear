/* ROM 0x06013B6A  FUN_06013b6a  size=0x2E */
// @func 0x06013B6A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06013b6a(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)(*DAT_06013c04 + (int)DAT_06013c00);
  piVar1[2] = param_1;
  if ((param_1 != 0) && (*piVar1 != 0)) {
    (*(code *)*piVar1)(piVar1[1],param_1);
  }
  return param_1;
}
