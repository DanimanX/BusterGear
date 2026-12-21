/* ROM 0x060165C6  FUN_060165c6  size=0x88 */
// @func 0x060165C6 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060165c6(int param_1, undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined1 auStack_20 [4];
  undefined4 uStack_1c;
  
  iVar2 = DAT_06016658;
  piVar1 = DAT_06016654;
  *(undefined4 *)(*DAT_06016654 + (int)DAT_0601664e) = 0;
  uStack_1c = param_2;
  do {
    iVar3 = *(int *)(param_1 + 0xa0);
    if (((iVar3 == 0) || (iVar3 == 6)) || (iVar3 == 7)) break;
    FUN_06016740(param_1,auStack_20);
    iVar3 = *(int *)(*piVar1 + (int)DAT_0601664e) + 1;
    *(int *)(*piVar1 + (int)DAT_0601664e) = iVar3;
  } while (iVar3 <= iVar2);
  if (*(int *)(param_1 + 0x78) != 0) {
    (*(code *)PTR_FUN_0601665c)(param_1,*(undefined4 *)(param_1 + 0x78),uStack_1c);
    *(int *)(param_1 + 0x88) = *(int *)(param_1 + 0x88) + *(int *)(*(int *)(param_1 + 0x78) + 0xc);
    *(undefined4 *)(param_1 + 0x78) = 0;
  }
  if (*(int *)(param_1 + 0x7c) != 0) {
    FUN_06016d84(param_1 + 0x6c,*(undefined4 *)(param_1 + 0x7c));
    *(undefined4 *)(param_1 + 0x7c) = 0;
  }
  *(undefined4 *)(param_1 + 0xa0) = 6;
  return;
}
