/* ROM 0x06014622  FUN_06014622  size=0x2C */
// @func 0x06014622 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06014622(undefined4 param_1)

{
  undefined4 local_14;
  undefined4 uStack_10;
  
  uStack_10 = 0;
  local_14 = 0x11000000;
  FUN_060145c8(param_1,(int)&local_14 + 1);
  (*(code *)PTR_FUN_0601467c)(0,&local_14);
  return;
}
