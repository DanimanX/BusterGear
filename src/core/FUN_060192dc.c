/* ROM 0x060192DC  FUN_060192dc  size=0x8E */
// @func 0x060192DC DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

bool FUN_060192dc(undefined4 *param_1, undefined4 *param_2, undefined4 param_3)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar2 = (*(code *)*DAT_060193dc)(*param_2);
  puVar1 = PTR_FUN_060193e0;
  if (iVar2 == 0) {
    iVar5 = param_2[1];
    iVar6 = (int)DAT_060193cc;
    *param_1 = param_3;
    param_1[1] = 0;
    param_1[2] = iVar5;
    iVar4 = (int)DAT_060193ce;
    *(undefined1 *)(param_1 + 3) = *(undefined1 *)(param_2 + 2);
    *(undefined1 *)((int)param_1 + 0xd) = *(undefined1 *)((int)param_2 + 9);
    *(undefined1 *)((int)param_1 + 0xe) = 0;
    *(undefined1 *)((int)param_1 + 0xf) = *(undefined1 *)((int)param_2 + 0xb);
    param_1[4] = iVar6;
    param_1[5] = (uint)(iVar4 + iVar5) >> 0xb;
    (*(code *)puVar1)();
    uVar3 = (*(code *)PTR_FUN_060193e0)();
    param_1[6] = uVar3;
    (*(code *)PTR_FUN_060193e4)(param_1,*param_2);
    uVar3 = DAT_060193e8;
    param_1[0x13] = 0;
    param_1[0x16] = 0;
    param_1[0x15] = 0;
    param_1[0x17] = uVar3;
  }
  return iVar2 == 0;
}
