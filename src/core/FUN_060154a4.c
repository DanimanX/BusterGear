/* ROM 0x060154A4  FUN_060154a4  size=0x1C */
// @func 0x060154A4 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060154a4(u32 param_1)

{
  *(undefined1 *)((*DAT_06015554 + 2) * *DAT_06015548 + *DAT_06015558 + 1) = param_1;
  return;
}
