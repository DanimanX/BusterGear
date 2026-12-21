/* ROM 0x0601290C  FUN_0601290c  size=0xC */
// @func 0x0601290C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_0601290c(void)

{
  int in_r0;
  
                    /* WARNING: Could not recover jumptable at 0x06012914. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(PTR_PTR_06012924 + in_r0))();
  return;
}
