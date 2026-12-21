/* ROM 0x06012F5A  FUN_06012f5a  size=0x3E */
// @func 0x06012F5A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06012f5a(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    uVar1 = FUN_06013b6a(0xfffffff5);
    return uVar1;
  }
  uVar1 = (**(code **)(*(int *)(param_1 + 0x28) * 0x10 + *DAT_060130f8 + 0x10))();
  FUN_06013b6a(0);
  return uVar1;
}
