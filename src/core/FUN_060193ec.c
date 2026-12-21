/* ROM 0x060193EC  FUN_060193ec  size=0x52 */
// @func 0x060193EC DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_060193ec(int param_1, int param_2)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x14) < param_2) {
    param_2 = *(int *)(param_1 + 0x14);
  }
  if (param_2 < 0) {
    param_2 = 0;
  }
  if ((param_2 < *(int *)(param_1 + 0x24)) ||
     (*(int *)(param_1 + 0x24) + *(int *)(param_1 + 0x2c) < param_2)) {
    *(int *)(param_1 + 0x24) = param_2;
    *(undefined4 *)(param_1 + 0x28) = 0;
    *(undefined4 *)(param_1 + 0x2c) = 0;
  }
  else {
    iVar1 = param_2 - *(int *)(param_1 + 0x24);
    if (*(int *)(param_1 + 0x4c) == 1) {
      *(int *)(param_1 + 0x28) = iVar1;
    }
    else {
      *(int *)(param_1 + 0x24) = param_2;
      *(int *)(param_1 + 0x2c) = *(int *)(param_1 + 0x2c) - iVar1;
    }
  }
  return param_2;
}
