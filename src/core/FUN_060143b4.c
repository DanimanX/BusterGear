/* ROM 0x060143B4  FUN_060143b4  size=0x44 */
// @func 0x060143B4 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_060143b4(undefined4 param_1)

{
  int iVar1;
  uint local_1c [2];
  undefined4 local_14;
  undefined4 uStack_10;
  
  uStack_10 = 0;
  local_14 = 0x2000000;
  iVar1 = (*(code *)PTR_FUN_060144c8)(0,&local_14,local_1c);
  if (iVar1 == 0) {
    iVar1 = (*(code *)PTR_FUN_060144d0)(local_1c[0] & DAT_060144cc,param_1);
  }
  return iVar1;
}
