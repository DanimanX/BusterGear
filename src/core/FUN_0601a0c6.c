/* ROM 0x0601A0C6  FUN_0601a0c6  size=0x28 */
// @func 0x0601A0C6 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_0601a0c6(void)

{
  undefined4 local_10;
  undefined4 uStack_c;
  
  uStack_c = 0;
  local_10 = 0x75000000;
  (*(code *)PTR_FUN_0601a100)((int)DAT_0601a0ee);
  (*(code *)PTR_FUN_0601a0f0)((int)DAT_0601a0ee,&local_10);
  return;
}
