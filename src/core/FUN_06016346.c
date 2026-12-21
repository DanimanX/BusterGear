/* ROM 0x06016346  FUN_06016346  size=0x16 */
// @func 0x06016346 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06016346(undefined4 *param_1, undefined4 param_2, undefined4 param_3)

{
  *param_1 = param_2;
  param_1[1] = param_3;
  *(undefined1 *)((int)param_1 + 10) = 0;
  *(undefined1 *)((int)param_1 + 0xb) = 2;
  *(undefined1 *)(param_1 + 2) = 0;
  *(undefined1 *)((int)param_1 + 9) = 0;
  return;
}
