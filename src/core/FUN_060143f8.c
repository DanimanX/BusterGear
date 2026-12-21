/* ROM 0x060143F8  FUN_060143f8  size=0x42 */
// @func 0x060143F8 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_060143f8(u32 param_1, undefined4 *param_2)

{
  undefined4 uVar1;
  undefined1 auStack_20 [4];
  undefined4 uStack_1c;
  undefined1 local_18;
  int3 iStack_17;
  undefined4 uStack_14;
  
  uStack_14 = 0;
  local_18 = CONCAT13(3,(uint3)param_1 << 0x10);
  uVar1 = (*(code *)PTR_FUN_060144c8)(0,&local_18,auStack_20);
  *param_2 = uStack_1c;
  return uVar1;
}
