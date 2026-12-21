/* ROM 0x060177A6  FUN_060177a6  size=0x8 */
// @func 0x060177A6 MATCHING
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_060177a6(int param_1)

{
  return *(int *)(param_1 + 0x20) + *(int *)(param_1 + 0x24);
}
