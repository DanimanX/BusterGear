/* ROM 0x06018BD0  FUN_06018bd0  size=0xF8 */
// @func 0x06018BD0 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

bool FUN_06018bd0(int *param_1)

{
  bool bVar1;
  int *piVar2;
  int iVar3;
  
  piVar2 = DAT_06018cd4;
  iVar3 = *DAT_06018cd4;
  bVar1 = true;
  if (*(int *)(iVar3 + DAT_06018cc8) == 1) {
    if ((*(int *)(iVar3 + DAT_06018cca) == 0) && (*(int *)(iVar3 + DAT_06018ccc) == -1)) {
      iVar3 = (*(code *)PTR_FUN_06018cd8)(0,*(undefined4 *)(iVar3 + DAT_06018cce));
      if (iVar3 != 0) {
        return true;
      }
      FUN_06019218();
      iVar3 = (int)DAT_06018cc8;
      *param_1 = *param_1 + 1;
      *(undefined4 *)(*piVar2 + iVar3) = 4;
    }
    else if (*(int *)(iVar3 + DAT_06018ccc) == 0) {
      bVar1 = false;
    }
    else {
      *(undefined4 *)(iVar3 + DAT_06018cc8) = 2;
    }
  }
  if (*(int *)((int)DAT_06018cc8 + *piVar2) == 2) {
    iVar3 = (int)DAT_06018ccc;
    iVar3 = (*(code *)PTR_FUN_06018cdc)
                      (*(undefined4 *)(*piVar2 + iVar3 + -8),*(undefined4 *)(*piVar2 + iVar3 + -4),
                       *(undefined4 *)(*piVar2 + iVar3));
    *param_1 = *param_1 + 1;
    if (iVar3 == 0) {
      *(undefined4 *)(*piVar2 + (int)DAT_06018cc8) = 3;
      FUN_06019218();
    }
  }
  if ((*(int *)((int)DAT_06018cc8 + *piVar2) == 3) &&
     (iVar3 = FUN_06019170((int)DAT_06018cd0), iVar3 != 0)) {
    bVar1 = false;
  }
  if ((*(int *)((int)DAT_06018cc8 + *piVar2) == 4) && (iVar3 = FUN_06019170(0x40), iVar3 != 0)) {
    bVar1 = false;
  }
  if (!bVar1) {
    (*(code *)PTR_FUN_06018ce0)(0xfffffff7);
    *(undefined4 *)(*piVar2 + (int)DAT_06018cc8) = 0;
  }
  return bVar1;
}
