/* ROM 0x0601A394  FUN_0601a394  size=0xAC */
// @func 0x0601A394 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

uint FUN_0601a394(uint param_1)

{
  undefined *puVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 *puVar4;
  undefined *unaff_r12;
  undefined4 unaff_r14;
  uint in_sr;
  uint uVar5;
  
  uVar3 = in_sr & (int)DAT_0601a472 & 0xfff0ffe | 0xf0;
  uVar5 = uVar3 | param_1 == 0;
  if (((byte)uVar5 & 1) == 1) {
    unaff_r14 = 0x4b;
    unaff_r12 = PTR_LAB_0601a484;
  }
  else {
    uVar5 = uVar3 | param_1 == 1;
    if (((byte)uVar5 & 1) == 1) {
      unaff_r14 = 0x4a;
      unaff_r12 = PTR_LAB_0601a488;
    }
    else {
      uVar5 = uVar3 | param_1 == 2;
      if (((byte)uVar5 & 1) == 1) {
        unaff_r14 = 0x49;
        unaff_r12 = PTR_LAB_0601a48c;
      }
    }
  }
  puVar4 = (undefined4 *)(DAT_0601a490 + param_1 * 4);
  uVar2 = (*(code *)PTR_FUN_0601a494)(unaff_r14);
  *puVar4 = uVar2;
  puVar4 = (undefined4 *)(param_1 * 4 + DAT_0601a498);
  uVar2 = (*(code *)*DAT_0601a49c)(unaff_r14);
  puVar1 = PTR_FUN_0601a4a4;
  *puVar4 = uVar2;
  *(undefined1 *)(param_1 + DAT_0601a4a0) = 1;
  (*(code *)puVar1)(unaff_r14,unaff_r12);
  (*(code *)*DAT_0601a4a8)(unaff_r14,0);
  uVar3 = (uint)DAT_0601a472;
  *(int *)(param_1 * 0x20 + DAT_0601a4ac) = (int)DAT_0601a474;
  return (in_sr >> 4 & 0xf) << 4 | (uVar5 & 0xfffffffe | (uint)((param_1 & 0x8000000) != 0)) & uVar3
  ;
}
