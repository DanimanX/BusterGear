/* ROM 0x06019BE6  FUN_06019be6  size=0x2A */
// @func 0x06019BE6 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06019be6(u32 param_1, u32 param_2)

{
  undefined1 local_10;
  int3 iStack_f;
  int iStack_c;
  
  local_10 = CONCAT13(0x48,(uint3)param_1 << 0x10);
  iStack_c = (uint)param_2 << 0x18;
  (*(code *)PTR_FUN_06019c10)(0x40,&local_10);
  return;
}
