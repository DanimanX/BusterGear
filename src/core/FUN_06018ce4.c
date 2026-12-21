/* ROM 0x06018CE4  FUN_06018ce4  size=0x10C */
// @func 0x06018CE4 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06018ce4(int *param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = DAT_06018dc0;
  iVar2 = *DAT_06018dc0;
  if (*(int *)(iVar2 + DAT_06018db8) == 1) {
    (*(code *)PTR_FUN_06018dc4)(*(undefined4 *)(iVar2 + DAT_06018dbc),DAT_06018dba + iVar2);
    *param_1 = *param_1 + 1;
    FUN_06019218();
    iVar2 = (*(code *)PTR_FUN_06018dc8)(*(undefined4 *)(*piVar1 + (int)DAT_06018dbc),0);
    if (iVar2 != 0) {
      return 1;
    }
    FUN_06019218();
    *param_1 = *param_1 + 1;
    *(undefined4 *)(*piVar1 + (int)DAT_06018db8) = 2;
  }
  if (*(int *)((int)DAT_06018db8 + *piVar1) == 2) {
    iVar2 = (int)DAT_06018dbc;
    iVar2 = (*(code *)PTR_FUN_06018dcc)
                      (*(undefined4 *)(*piVar1 + iVar2 + 4),*(undefined4 *)(*piVar1 + iVar2 + 8),
                       *(undefined4 *)(*piVar1 + iVar2 + 0xc),*(undefined4 *)(*piVar1 + iVar2));
    if (iVar2 != 0) {
      return 1;
    }
    FUN_06019218();
    iVar2 = (int)DAT_06018db8;
    *param_1 = *param_1 + 1;
    *(undefined4 *)(*piVar1 + iVar2) = 3;
  }
  if ((*(int *)((int)DAT_06018db8 + *piVar1) == 3) &&
     (iVar2 = FUN_06019170((int)DAT_06018dbe), iVar2 != 0)) {
    *(undefined4 *)(*piVar1 + (int)DAT_06018db8) = 4;
  }
  if (*(int *)((int)DAT_06018db8 + *piVar1) == 4) {
    iVar2 = (*(code *)PTR_FUN_06018dc8)
                      (*(undefined4 *)(*piVar1 + DAT_06018dba + -0x10),
                       *(undefined4 *)(*piVar1 + (int)DAT_06018dba));
    if (iVar2 != 0) {
      return 1;
    }
    *param_1 = *param_1 + 1;
    *(undefined4 *)(*piVar1 + (int)DAT_06018ea6) = 5;
  }
  if ((*(int *)((int)DAT_06018ea6 + *piVar1) == 5) && (iVar2 = FUN_06019170(0x40), iVar2 == 1)) {
    *(undefined4 *)(*piVar1 + (int)DAT_06018ea6) = 0;
  }
  return *(undefined4 *)((int)DAT_06018ea6 + *piVar1);
}
