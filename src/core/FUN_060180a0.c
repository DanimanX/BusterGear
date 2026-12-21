/* ROM 0x060180A0  FUN_060180a0  size=0x5A */
// @func 0x060180A0 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4
FUN_060180a0(undefined4 param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5)

{
  int *piVar1;
  int iVar2;
  undefined1 auStack_c [8];
  
  piVar1 = DAT_060181b4;
  if (*(int *)(*DAT_060181b4 + (int)DAT_0601819e) == 0) {
    iVar2 = (int)DAT_0601819e;
    *(undefined4 *)(*DAT_060181b4 + iVar2) = 1;
    *(undefined4 *)(*piVar1 + iVar2 + 4) = param_1;
    *(undefined4 *)(*piVar1 + iVar2 + 8) = param_2;
    *(undefined4 *)(*piVar1 + iVar2 + 0xc) = param_3;
    *(undefined4 *)(*piVar1 + iVar2 + 0x10) = 0;
    *(undefined4 *)(*piVar1 + iVar2 + 0x14) = param_4;
    *(undefined4 *)(*piVar1 + (int)DAT_060181a0) = param_5;
    FUN_060189ee(auStack_c);
    return 0;
  }
  return 0xffffffff;
}
