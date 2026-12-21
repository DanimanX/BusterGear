/* ROM 0x06018628  FUN_06018628  size=0xD8 */
// @func 0x06018628 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06018628(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_28;
  byte local_24 [16];
  
  piVar1 = DAT_060186c4;
  local_28 = 0;
  iVar3 = *DAT_060186c4;
  iVar4 = 0;
  if ((*(int *)(iVar3 + 0x3c) == 0) ||
     (iVar2 = *(int *)(iVar3 + 0x3c) + -1, *(int *)(iVar3 + 0x3c) = iVar2, 0 < iVar2)) {
    iVar3 = FUN_06019170((int)DAT_060186bc);
    if (iVar3 == 1) {
      (*(code *)PTR_FUN_060186c8)((int)DAT_060186be);
      FUN_06018214(*piVar1 + 0x40);
      if (*(int *)(*piVar1 + 0x4c) != 0) {
        (**(code **)(*piVar1 + 0x4c))(*(undefined4 *)(*piVar1 + 0x50));
      }
    }
    else {
      FUN_06018214(local_24);
      if ((local_24[0] & 0xf) == 10) {
        return 2;
      }
      iVar3 = *piVar1;
      (*(code *)PTR_FUN_060186cc)();
    }
    for (iVar3 = 0; iVar3 < 8; iVar3 = iVar3 + 1) {
      iVar2 = FUN_06018714(iVar3);
      if (iVar2 == 0) {
        iVar2 = FUN_0601878c(iVar3,&local_28);
        if (iVar2 < 0) {
          return iVar2;
        }
        iVar4 = iVar4 + iVar2;
        if (0x1e < local_28) {
          return 1;
        }
      }
    }
    if (iVar4 < 1) {
      iVar3 = 0;
    }
    else {
      iVar3 = 1;
    }
  }
  else {
    FUN_060191a0();
    iVar3 = 3;
  }
  return iVar3;
}
