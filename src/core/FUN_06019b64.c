/* ROM 0x06019B64  FUN_06019b64  size=0x34 */
// @func 0x06019B64 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06019b64(u32 param_1, u32 param_2, u32 param_3, u32 param_4)

{
  undefined4 local_10;
  int iStack_c;
  
  local_10 = CONCAT13(0x46,(uint3)param_2 << 0x10);
  local_10 = CONCAT31(CONCAT21(local_10,param_3),param_4);
  iStack_c = (uint)param_1 << 0x18;
  (*(code *)PTR_FUN_06019c10)(0x40,&local_10);
  return;
}
