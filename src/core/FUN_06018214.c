/* ROM 0x06018214  FUN_06018214  size=0x6E */
// @func 0x06018214 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

uint FUN_06018214(byte *param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 local_14 [3];
  
  if (param_1 != (byte *)0x0) {
    if (*DAT_060182d0 == 1) {
      iVar2 = -8;
      *DAT_060182d0 = 0;
    }
    else {
      iVar2 = (*(code *)PTR_FUN_060182d4)(param_1);
    }
    if (iVar2 != 0) {
      (*(code *)PTR_FUN_060182d8)(param_1);
    }
  }
  uVar1 = (*(code *)PTR_FUN_060182dc)();
  if (((*param_1 & 0xf) == 10) && ((uVar1 & 0x20) == 0)) {
    local_14[0] = 0;
    (*(code *)PTR_FUN_060182e0)(local_14);
    (*(code *)PTR_FUN_060182e4)();
    (*(code *)PTR_FUN_060182e4)();
  }
  return uVar1;
}
