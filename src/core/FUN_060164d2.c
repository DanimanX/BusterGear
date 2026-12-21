/* ROM 0x060164D2  FUN_060164d2  size=0x1C */
// @func 0x060164D2 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060164d2(undefined4 param_1, int param_2)

{
                    /* WARNING: Could not recover jumptable at 0x060164ea. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(PTR_PTR_0601651c + *(int *)(param_2 + 0x1c) * 0x10))(param_1,param_2 + 0x1c);
  return;
}
