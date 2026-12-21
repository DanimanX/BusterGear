/* ROM 0x0601898C  FUN_0601898c  size=0x62 */
// @func 0x0601898C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_0601898c(int *param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = DAT_06018aa4;
  if (*(int *)(*DAT_06018aa4 + (int)DAT_06018a92) == 1) {
    iVar2 = (*(code *)PTR_FUN_06018aa8)(*(undefined4 *)(*DAT_06018aa4 + (int)DAT_06018a94));
    *param_1 = *param_1 + 1;
    if (iVar2 == 0) {
      *(undefined4 *)(*piVar1 + (int)DAT_06018a92) = 2;
    }
    FUN_06019218();
  }
  if ((*(int *)((int)DAT_06018a92 + *piVar1) == 2) && (iVar2 = FUN_06019170(0x40), iVar2 != 0)) {
    *(undefined4 *)(*piVar1 + (int)DAT_06018a92) = 0;
  }
  return *(undefined4 *)((int)DAT_06018a92 + *piVar1);
}
