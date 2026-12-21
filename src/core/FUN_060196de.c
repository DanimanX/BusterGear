/* ROM 0x060196DE  FUN_060196de  size=0x4E */
// @func 0x060196DE DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_060196de(undefined4 param_1, int *param_2, undefined4 *param_3, uint *param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  
  iVar1 = (int)(FUN_060197a6());
  if (iVar1 == 0) {
    iVar5 = 0;
    uVar4 = 0;
    uVar3 = 0;
    iVar2 = 0;
  }
  else {
    uVar3 = *(undefined4 *)(iVar1 + 0x14);
    iVar2 = (int)(short)*(ushort *)(iVar1 + 0x1c);
    iVar5 = iVar1 + 0x20;
    uVar4 = (uint)*(ushort *)(iVar1 + 0x1c);
  }
  if (param_2 != (int *)0x0) {
    *param_2 = iVar5;
  }
  if (param_3 != (undefined4 *)0x0) {
    *param_3 = uVar3;
  }
  if (param_4 != (uint *)0x0) {
    *param_4 = uVar4;
  }
  return iVar2;
}
