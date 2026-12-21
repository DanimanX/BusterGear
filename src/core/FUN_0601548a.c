/* ROM 0x0601548A  FUN_0601548a  size=0x1A */
// @func 0x0601548A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_0601548a(u32 param_1)

{
  *(undefined1 *)((*DAT_06015554 + 2) * *DAT_06015548 + *DAT_06015558) = param_1;
  return;
}
