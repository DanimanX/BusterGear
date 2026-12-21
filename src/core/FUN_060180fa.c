/* ROM 0x060180FA  FUN_060180fa  size=0x52 */
// @func 0x060180FA DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_060180fa(undefined4 param_1, undefined4 param_2, undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  undefined1 auStack_8 [8];
  
  piVar1 = DAT_060181b4;
  iVar2 = *DAT_060181b4;
  if (*(int *)(iVar2 + DAT_060181a2) != 0) {
    return 0xffffffff;
  }
  if (*(int *)(iVar2 + 0x34) == -1) {
    *(undefined4 *)(iVar2 + 0x34) = param_1;
    iVar2 = (int)DAT_060181a2;
    *(undefined4 *)(*piVar1 + iVar2) = 1;
    *(undefined4 *)(*piVar1 + iVar2 + 4) = param_1;
    *(undefined4 *)(*piVar1 + iVar2 + 8) = param_2;
    *(undefined4 *)(*piVar1 + iVar2 + 0xc) = param_3;
    FUN_06018b42(auStack_8);
    return 0;
  }
  return 0xfffffffb;
}
