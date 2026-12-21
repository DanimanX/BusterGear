/* ROM 0x06019E4A  FUN_06019e4a  size=0x2E */
// @func 0x06019E4A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06019e4a(u32 param_1, u32 param_2, u32 param_3)

{
  undefined2 local_10;
  undefined2 uStack_e;
  undefined4 uStack_c;
  
  local_10 = CONCAT22(0x6100,param_2);
  uStack_c = (uint)param_1 << 0x18;
  uStack_c = CONCAT22(uStack_c,param_3);
  (*(code *)PTR_FUN_06019fa4)((int)DAT_06019fa0,&local_10);
  return;
}
