/* ROM 0x0601649A  FUN_0601649a  size=0x1A */
// @func 0x0601649A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_0601649a(int param_1)

{
                    /* WARNING: Could not recover jumptable at 0x060164b0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(PTR_PTR_06016510 + *(int *)(param_1 + 0x28) * 0x10))
            (param_1 + 0xc,PTR_DAT_06016514,0);
  return;
}
