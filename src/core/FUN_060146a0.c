/* ROM 0x060146A0  FUN_060146a0  size=0x6 */
// @func 0x060146A0 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060146a0(u32 param_1)
{
  *(volatile u16 *)0x25890008u = (u16)param_1;
}
