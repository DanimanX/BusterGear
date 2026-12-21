/* ROM 0x06019C1C  FUN_06019c1c  size=0x4E */
// @func 0x06019C1C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06019c1c(uint *param_1, uint *param_2, uint *param_3)

{
  undefined4 uVar1;
  undefined1 auStack_1c [2];
  ushort uStack_1a;
  byte bStack_18;
  ushort uStack_16;
  undefined4 local_14;
  undefined4 uStack_10;
  
  uStack_10 = 0;
  local_14 = 0x50000000;
  uVar1 = (*(code *)PTR_FUN_06019e10)(0,&local_14,auStack_1c);
  *param_3 = (uint)uStack_1a;
  *param_2 = (uint)bStack_18;
  *param_1 = (uint)uStack_16;
  return uVar1;
}
