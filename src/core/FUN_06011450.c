/* ROM 0x06011450  FUN_06011450  size=0x82 */
// @func 0x06011450 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06011450(undefined4 param_1, undefined4 param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined *puVar3;
  int iVar4;
  uint uVar5;
  
  *(undefined4 *)PTR_DAT_06011688 = 0;
  iVar4 = (*(code *)PTR_FUN_06011694)(DAT_06011690,PTR_s_SEGA_SEGASATURN_0601168c,0x10);
  if (iVar4 == 0) {
    *(undefined4 *)PTR_DAT_06011688 = DAT_06011698;
  }
  puVar2 = DAT_060116a0;
  puVar1 = DAT_0601169c;
  *DAT_0601169c = 1;
  puVar1[2] = param_1;
  puVar1[1] = param_2;
  puVar3 = PTR_FUN_060116a4;
  *puVar2 = 0;
  uVar5 = (*(code *)puVar3)();
  if ((uVar5 & 0x20) != 0) {
    (*(code *)PTR_FUN_060116a8)();
  }
  iVar4 = (*(code *)PTR_FUN_060116b0)(1,DAT_060116ac,DAT_0601169c);
  if (2 < iVar4) {
    return iVar4;
  }
  if ((code *)*DAT_060116a0 != (code *)0x0) {
    (*(code *)*DAT_060116a0)();
  }
                    /* WARNING: Could not recover jumptable at 0x060114ce. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  iVar4 = (*(code *)*DAT_060116b4)();
  return iVar4;
}
