/* ROM 0x06019754  FUN_06019754  size=0x1C */
// @func 0x06019754 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06019754(void)

{
  int iVar1;
  
  iVar1 = (int)(FUN_060197a6());
  if (iVar1 == 0) {
    return 0;
  }
  return iVar1 + 4;
}
