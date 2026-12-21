/* ROM 0x060189EE  FUN_060189ee  size=0x136 */
// @func 0x060189EE DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_060189ee(int *param_1)

{
  int *piVar1;
  undefined *puVar2;
  undefined4 uVar3;
  int iVar4;
  int local_1c;
  int aiStack_18 [2];
  
  piVar1 = DAT_06018aa4;
  if (*(int *)(*DAT_06018aa4 + (int)DAT_06018a96) == 1) {
    (*(code *)PTR_FUN_06018aac)(*(undefined4 *)(*DAT_06018aa4 + (int)DAT_06018a98),&local_1c);
    FUN_06019218();
    *param_1 = *param_1 + 1;
    iVar4 = local_1c - *(int *)(*piVar1 + (int)DAT_06018a9a);
    local_1c = *(int *)(*piVar1 + (int)DAT_06018a9c);
    if (iVar4 < local_1c) {
      local_1c = iVar4;
    }
    **(int **)(*piVar1 + (int)DAT_06018a9e) = local_1c;
    if (*(int *)(*piVar1 + (int)DAT_06018aa0) == 0) {
      *(undefined4 *)(*piVar1 + (int)DAT_06018a96) = 0;
      return 0;
    }
    if (local_1c < 1) {
      iVar4 = (int)DAT_06018a96;
      *(undefined4 *)(*piVar1 + iVar4) = 0;
      **(undefined4 **)(*piVar1 + iVar4 + 0x18) = 0;
      return 0;
    }
    *(undefined4 *)(*piVar1 + (int)DAT_06018a96) = 2;
  }
  puVar2 = PTR_FUN_06018bbc;
  if (*(int *)((int)DAT_06018a96 + *piVar1) == 2) {
    if (*(int *)(*piVar1 + 0x34) != -1) {
      return 2;
    }
    iVar4 = (int)DAT_06018bb4;
    *(undefined4 *)(*piVar1 + 0x34) = *(undefined4 *)(*piVar1 + iVar4);
    iVar4 = (*(code *)puVar2)(*(undefined4 *)(*piVar1 + iVar4),*(undefined4 *)(*piVar1 + iVar4 + 4),
                              **(undefined4 **)(*piVar1 + iVar4 + 0x10));
    if (iVar4 != 0) {
      return 2;
    }
    FUN_06019218();
    *param_1 = *param_1 + 1;
    *(undefined4 *)(*piVar1 + (int)DAT_06018bb6) = 3;
  }
  if (*(int *)((int)DAT_06018bb6 + *piVar1) == 3) {
    iVar4 = (*(code *)PTR_FUN_06018bc0)(aiStack_18);
    if (iVar4 == 0) {
      FUN_06019218();
      *param_1 = *param_1 + 1;
      iVar4 = (int)DAT_06018bb6;
      *(undefined4 *)(*piVar1 + iVar4) = 0;
      **(int **)(*piVar1 + iVar4 + 0x18) = aiStack_18[0] << 1;
      *(undefined4 *)(*piVar1 + 0x34) = 0xffffffff;
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
  }
  else {
    uVar3 = 1;
  }
  return uVar3;
}
