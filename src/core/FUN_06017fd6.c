/* ROM 0x06017FD6  FUN_06017fd6  size=0x4C */
// @func 0x06017FD6 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06017fd6(int param_1, int param_2)

{
  int *piVar1;
  int iVar2;
  undefined1 auStack_8 [8];
  
  piVar1 = DAT_06018068;
  if ((param_1 != DAT_06018052) && (*(char *)(param_1 + *DAT_06018068 + 0x18) != '\x01')) {
    return 0xfffffff9;
  }
  if (*(int *)(*DAT_06018068 + 0x38) == param_2) {
    iVar2 = (int)DAT_06018054;
    *(undefined4 *)(*DAT_06018068 + iVar2) = 1;
    *(int *)(*piVar1 + iVar2 + 4) = param_1;
    FUN_0601898c(auStack_8);
    return 0;
  }
  return 0xfffffff7;
}
