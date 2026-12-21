/* ROM 0x06019A62  FUN_06019a62  size=0x3E */
// @func 0x06019A62 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06019a62(u32 param_1, undefined1 *param_2)

{
  undefined4 local_10;
  undefined3 uStack_c;
  undefined1 uStack_9;
  
  local_10 = CONCAT13(0x42,(uint3)(byte)param_2[1] << 0x10);
  local_10 = CONCAT31(CONCAT21(local_10,param_2[2]),param_2[4]);
  uStack_c = CONCAT31(CONCAT21(CONCAT11(param_1,*param_2),param_2[3]),param_2[5]);
  (*(code *)PTR_FUN_06019c10)(0x40,&local_10);
  return;
}
