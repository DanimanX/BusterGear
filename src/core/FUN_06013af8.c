/* ROM 0x06013AF8  FUN_06013af8  size=0x72 */
// @func 0x06013AF8 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06013af8(int param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4)

{
  int *piVar1;
  undefined *puVar2;
  int iVar3;
  
  puVar2 = PTR_FUN_06013c08;
  piVar1 = DAT_06013c04;
  if (*(int *)(*DAT_06013c04 + (int)DAT_06013bfc) == param_1) {
    *(undefined4 *)(*DAT_06013c04 + (int)DAT_06013bfc) = 0;
    (*(code *)puVar2)(param_1,0xffffffff);
  }
  iVar3 = *(int *)(param_1 + 0x28);
  if ((*(int *)(*piVar1 + (int)DAT_06013bfe) == param_1) ||
     ((iVar3 != 0 && (*(int *)(*piVar1 + (int)DAT_06013bfe) == 0)))) {
    *(undefined4 *)(*piVar1 + (int)DAT_06013bfe) = 0;
    iVar3 = iVar3 * 0x10 + *piVar1 + 4;
    (**(code **)(iVar3 + 4))(param_1 + 0xc,1,param_3,param_4,iVar3);
    *(undefined4 *)(param_1 + 0x5c) = 0;
    *(undefined4 *)(param_1 + 100) = 0;
  }
  return;
}
