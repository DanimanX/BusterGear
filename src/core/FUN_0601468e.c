/* ROM 0x0601468E  FUN_0601468e  size=0x12 */
// @func 0x0601468E DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_0601468e(uint param_1)

{
  *DAT_060147a8 = *DAT_060147a8 | *DAT_060147a4;
  FUN_060146a0(param_1 | 1);
  return;
}
