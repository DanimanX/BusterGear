/* ROM 0x06014172  FUN_06014172  size=0x8 */
// @func 0x06014172 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06014172(int param_1)
{
  u32 *p = (u32 *)(param_1 + 12);
  return p[19];
}
