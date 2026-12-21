/* ROM 0x06019770  FUN_06019770  size=0x1C */
// @func 0x06019770 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06019770(undefined4 param_1, u32 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = (int)(FUN_060197a6());
  iVar2 = 0;
  if (iVar1 != 0) {
    iVar2 = (int)param_2;
    *(short *)(iVar1 + 0x1e) = param_2;
  }
  return iVar2;
}
