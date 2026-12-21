/* ROM 0x0601589C  FUN_0601589c  size=0x22 */
// @func 0x0601589C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_0601589c(undefined4 param_1, int *param_2)

{
  undefined4 uVar1;
  
  if (*param_2 == 0) {
    uVar1 = FUN_060159c2(param_1,param_2[2],param_2[1]);
  }
  else {
    uVar1 = FUN_06015b98(param_1,param_2[2],param_2[1]);
  }
  return uVar1;
}
