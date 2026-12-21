/* ROM 0x060183B2  FUN_060183b2  size=0x6E */
// @func 0x060183B2 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_060183b2(int param_1, int param_2, undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  undefined1 auStack_c [8];
  
  piVar1 = DAT_060183f4;
  iVar2 = *DAT_060183f4;
  if ((*(char *)(param_2 + iVar2 + 0x18) != '\x01') || (*(char *)(param_2 + iVar2) != '\x01')) {
    return 0xfffffffb;
  }
  if (*(int *)(iVar2 + DAT_060183ec) != 0) {
    return 0xffffffff;
  }
  if (param_1 == -1) {
    *(undefined4 *)(iVar2 + DAT_060184b8) = 3;
  }
  else {
    *(undefined4 *)(iVar2 + DAT_060184b8) = 1;
  }
  iVar2 = (int)DAT_060184ba;
  *(short *)(*piVar1 + iVar2) = (short)param_1;
  *(short *)(*piVar1 + iVar2 + 2) = (short)param_2;
  *(undefined4 *)(*piVar1 + iVar2 + 4) = param_3;
  FUN_06018e08(auStack_c);
  return 0;
}
