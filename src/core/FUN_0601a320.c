/* ROM 0x0601A320  FUN_0601a320  size=0xE */
// @func 0x0601A320 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

uint FUN_0601a320(int param_1)

{
  return *(uint *)(param_1 * 0x10 + -0x74) & 2;
}
