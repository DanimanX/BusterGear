/* ROM 0x06015D76  FUN_06015d76  size=0x1E */
// @func 0x06015D76 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06015d76(int *param_1, int param_2)

{
  *param_1 = param_2;
  param_1[1] = (int)DAT_06015dea + *DAT_06015df8;
  param_1[2] = -1;
  param_1[4] = *(int *)(param_2 + 0x20);
  param_1[3] = 0;
  return;
}
