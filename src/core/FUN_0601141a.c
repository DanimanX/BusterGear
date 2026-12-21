/* ROM 0x0601141A  FUN_0601141a  size=0x1A */
// @func 0x0601141A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

u32 FUN_0601141a(void)

{
  if ((code *)*DAT_06011448 != (code *)0x0) {
    (*(code *)*DAT_06011448)();
  }
                    /* WARNING: Could not recover jumptable at 0x06011430. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*DAT_0601144c)();
  return 0;
  return 0;
}
