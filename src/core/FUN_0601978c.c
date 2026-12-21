/* ROM 0x0601978C  FUN_0601978c  size=0x1A */
// @func 0x0601978C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_0601978c(void)

{
  int iVar1;
  
  iVar1 = (int)(FUN_060197a6());
  if (iVar1 == 0) {
    return -1;
  }
  return (int)*(short *)(iVar1 + 0x1e);
}
