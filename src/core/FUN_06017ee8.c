/* ROM 0x06017EE8  FUN_06017ee8  size=0x92 */
// @func 0x06017EE8 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4
FUN_06017ee8(int param_1, u32 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined1 auStack_14 [8];
  
  piVar1 = DAT_06017f18;
  iVar3 = *DAT_06017f18;
  if (*(char *)(param_1 + iVar3 + 0x18) == '\x01') {
    if (*(int *)(iVar3 + 0x54) < 0x18) {
      if (*(int *)(iVar3 + 0x58) == 0) {
        *(undefined4 *)(iVar3 + 0x58) = 1;
      }
      iVar4 = *(int *)(iVar3 + 0x54) * 0x10;
      *(char *)(*piVar1 + 0x5c + iVar4) = (char)param_1;
      *(undefined1 *)(*piVar1 + iVar4 + 0x5d) = param_2;
      iVar3 = *piVar1;
      (*(code *)PTR_FUN_06018058)();
      *(undefined4 *)(*piVar1 + iVar4 + 100) = param_4;
      *(undefined4 *)(iVar4 + *piVar1 + 0x68) = param_5;
      *(int *)(*piVar1 + 0x54) = *(int *)(*piVar1 + 0x54) + 1;
      FUN_06018812(auStack_14);
      uVar2 = 0;
    }
    else {
      uVar2 = 0xfffffff8;
    }
  }
  else {
    uVar2 = 0xfffffff9;
  }
  return uVar2;
}
