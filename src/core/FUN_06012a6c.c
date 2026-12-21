/* ROM 0x06012A6C  FUN_06012a6c  size=0x1A */
// @func 0x06012A6C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06012a6c(void)

{
  undefined4 in_r0;
  undefined4 in_r1;
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)(int)DAT_06012a86;
  *puVar1 = in_r0;
  puVar1[2] = 0;
  puVar1[1] = in_r1;
  return puVar1[4];
}
