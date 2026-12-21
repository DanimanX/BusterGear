/* ROM 0x060148C0  FUN_060148c0  size=0xA */
// @func 0x060148C0 MATCHING
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

u32 FUN_060148c0(u32 param_1)
{
  return ((u32 *)0x0601DE48u)[param_1];
}
