/* ROM 0x06015758  FUN_06015758  size=0x6C */
// @func 0x06015758 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06015758(undefined4 *param_1, int param_2, undefined4 param_3)

{
  undefined *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  
  puVar1 = PTR_FUN_06015878;
  iVar3 = (int)DAT_0601586c;
  iVar5 = *(int *)(param_2 + 4);
  *param_1 = param_3;
  param_1[1] = 0;
  iVar6 = (int)DAT_0601586a;
  param_1[2] = iVar5;
  *(undefined1 *)(param_1 + 3) = *(undefined1 *)(param_2 + 8);
  *(undefined1 *)((int)param_1 + 0xd) = *(undefined1 *)(param_2 + 9);
  *(undefined1 *)((int)param_1 + 0xe) = 0;
  *(undefined1 *)((int)param_1 + 0xf) = *(undefined1 *)(param_2 + 0xb);
  param_1[4] = iVar6;
  param_1[5] = (uint)(iVar3 + iVar5) >> 0xb;
  puVar4 = param_1;
  (*(code *)puVar1)();
  uVar2 = (*(code *)PTR_FUN_06015878)();
  puVar4[6] = uVar2;
  (*(code *)PTR_FUN_0601587c)();
  uVar2 = DAT_06015880;
  param_1[0x13] = 0;
  param_1[0x16] = 0;
  param_1[0x15] = 0;
  param_1[0x17] = uVar2;
  return;
}
