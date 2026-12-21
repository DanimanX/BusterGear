/* ROM 0x0601155A  FUN_0601155a  size=0x8C */
// @func 0x0601155A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_0601155a(undefined4 param_1, undefined4 param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  (*(code *)PTR_FUN_060116bc)(DAT_060116b8,param_1,0x10);
  uVar3 = (*(code *)PTR_FUN_060116a4)();
  if ((uVar3 & 0x20) != 0) {
    (*(code *)PTR_FUN_060116a8)();
  }
  iVar4 = (*(code *)PTR_FUN_060116c0)(param_1);
  if (-1 < iVar4) {
    (*(code *)PTR_FUN_060116c4)();
    puVar2 = PTR_FUN_060116d4;
    puVar1 = PTR_FUN_060116d0;
    uVar3 = 0;
    do {
      iVar5 = (*(code *)puVar2)(iVar4,0,param_2,0xffffffff);
      if (-1 < iVar5) {
        (*(code *)puVar1)();
        return iVar5;
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x10);
  }
  if ((code *)*DAT_060116a0 != (code *)0x0) {
    (*(code *)*DAT_060116a0)();
  }
                    /* WARNING: Could not recover jumptable at 0x060114ce. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar4 = (*(code *)*DAT_060116b4)();
  return iVar4;
}
