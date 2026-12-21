/* ROM 0x060197F8  FUN_060197f8  size=0x12 */
// @func 0x060197F8 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060197f8(int param_1, undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x1c) = 2;
  *(undefined4 *)(param_1 + 0x20) = param_2;
  *(undefined4 *)(param_1 + 0x2c) = 0;
  *(undefined4 *)(param_1 + 0x28) = 0;
  *(undefined4 *)(param_1 + 0x24) = 0;
  return;
}
