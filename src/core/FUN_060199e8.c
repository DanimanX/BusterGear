/* ROM 0x060199E8  FUN_060199e8  size=0x2A */
// @func 0x060199E8 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060199e8(u32 param_1, undefined3 param_2, undefined3 param_3)

{
  undefined1 local_10;
  undefined3 uStack_f;
  undefined1 uStack_c;
  undefined3 uStack_b;
  
  local_10 = CONCAT13(0x40,param_2);
  uStack_c = CONCAT13(param_1,param_3);
  (*(code *)PTR_FUN_06019c10)(0x40,&local_10);
  return;
}
