/* ROM 0x06019F32  FUN_06019f32  size=0x34 */
// @func 0x06019F32 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06019f32(u32 param_1, u32 param_2, u32 param_3, u32 param_4)

{
  undefined1 local_10;
  undefined1 auStack_f [3];
  undefined4 uStack_c;
  
  local_10 = CONCAT13(0x66,(uint3)param_4 << 0x10);
  local_10 = CONCAT22(local_10,param_2);
  uStack_c = (uint)param_1 << 0x18;
  uStack_c = CONCAT22(uStack_c,param_3);
  (*(code *)PTR_FUN_06019fa4)((int)DAT_06019fa2,&local_10);
  return;
}
