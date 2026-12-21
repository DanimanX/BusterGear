/* ROM 0x06012E0E  FUN_06012e0e  size=0x84 */
// @func 0x06012E0E DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06012e0e(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  
  piVar3 = (int *)(*DAT_06012eb8 + (int)DAT_06012eb0);
  if ((piVar3[2] == 0) || ((-1 < param_1 && (param_1 < piVar3[3])))) {
    iVar1 = (int)(FUN_06013aa8());
    if (iVar1 == 0) {
      FUN_06013b6a(0xffffffed);
      iVar1 = 0;
    }
    else {
      if (piVar3[2] == 0) {
        uVar2 = 0;
      }
      else if (*piVar3 == 0) {
        uVar2 = (*(code *)PTR_FUN_06012ebc)(param_1,piVar3[2]);
      }
      else {
        uVar2 = (*(code *)PTR_FUN_06012ec0)(param_1,piVar3[2]);
      }
      iVar1 = FUN_06013c58(iVar1,uVar2,param_1);
      if (iVar1 == 0) {
        uVar2 = 0xfffffff6;
      }
      else {
        uVar2 = 0;
      }
      FUN_06013b6a(uVar2);
    }
  }
  else {
    FUN_06013b6a(0xfffffff6);
    iVar1 = 0;
  }
  return iVar1;
}
