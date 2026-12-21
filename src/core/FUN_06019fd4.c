/* ROM 0x06019FD4  FUN_06019fd4  size=0x28 */
// @func 0x06019FD4 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06019fd4(u32 param_1, undefined3 param_2)

{
  undefined4 local_10;
  undefined1 uStack_c;
  undefined3 uStack_b;
  
  local_10 = 0x71000000;
  uStack_c = CONCAT13(param_1,param_2);
  (*(code *)PTR_FUN_0601a0f0)((int)DAT_0601a0ee,&local_10);
  return;
}
