/* ROM 0x060164B4  FUN_060164b4  size=0x1E */
// @func 0x060164B4 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060164b4(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x060164ce. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(PTR_PTR_06016518 + *(int *)(param_1 + 0x28) * 0x10))(param_1 + 0xc);
  return;
}
