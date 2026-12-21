/* ROM 0x060146B8  FUN_060146b8  size=0xA */
// @func 0x060146B8 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060146b8(u32 param_1)

{
  *DAT_060147a8 = *DAT_060147a8 | param_1;
  return;
}
