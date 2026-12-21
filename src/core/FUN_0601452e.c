/* ROM 0x0601452E  FUN_0601452e  size=0x42 */
// @func 0x0601452E DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_0601452e(uint *param_1)

{
  undefined4 uVar1;
  uint local_1c [2];
  undefined4 local_14;
  undefined4 uStack_10;
  
  uStack_10 = 0;
  local_14 = 0x6000000;
  uVar1 = (*(code *)PTR_FUN_0601457c)(0,&local_14,local_1c);
  *param_1 = local_1c[0] & DAT_06014580;
  (*(code *)PTR_FUN_06014578)(0xfffffffd);
  return uVar1;
}
