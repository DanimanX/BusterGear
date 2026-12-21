/* ROM 0x06019920  FUN_06019920  size=0x24 */
// @func 0x06019920 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06019920(int param_1, int param_2, int *param_3)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x2c) - *(int *)(param_1 + 0x28);
  if (param_2 <= iVar1) {
    iVar1 = param_2;
  }
  if (0 < iVar1) {
    iVar1 = 1;
  }
  *param_3 = iVar1 << 0xb;
  return iVar1;
}
