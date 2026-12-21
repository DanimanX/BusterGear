/* ROM 0x060164EE  FUN_060164ee  size=0x1E */
// @func 0x060164EE DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060164ee(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x06016508. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(PTR_PTR_06016520 + *(int *)(param_1 + 0x28) * 0x10))(param_1 + 0xc);
  return;
}
