/* ROM 0x0601443A  FUN_0601443a  size=0x6A */
// @func 0x0601443A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_0601443a(uint param_1, u32 param_2, u32 param_3, u32 param_4)

{
  int iVar1;
  undefined1 local_14;
  undefined1 auStack_13 [3];
  uint uStack_10;
  
  local_14 = CONCAT13(4,(uint3)(byte)param_1 << 0x10);
  local_14 = CONCAT22(local_14,param_2);
  uStack_10 = (uint)CONCAT11(param_3,param_4);
  if (((int)DAT_060144c4 & param_1) == 1) {
    (*(code *)PTR_FUN_060144d4)((int)DAT_060144c6);
    (*(code *)PTR_FUN_060144d8)(0x41);
    iVar1 = (*(code *)PTR_FUN_060144dc)(0x40,&local_14);
    if (iVar1 == 0) {
      (*(code *)PTR_FUN_060144e0)();
    }
  }
  else {
    iVar1 = (*(code *)PTR_FUN_060144dc)(0,&local_14);
  }
  return iVar1;
}
