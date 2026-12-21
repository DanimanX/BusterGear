/* ROM 0x06013C58  FUN_06013c58  size=0x90 */
// @func 0x06013C58 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06013c58(int param_1, int param_2, undefined4 param_3)

{
  int iVar1;
  
  if (param_1 == 0) {
    param_1 = 0;
  }
  else {
    (*(code *)PTR_FUN_06013d1c)(param_1 + 0x6c);
    if (param_2 == 0) {
      iVar1 = (*(code *)PTR_FUN_06013d28)(param_1 + 0xc,0,param_3);
    }
    else if ((*(byte *)(param_2 + 0xb) & 6) == 4) {
      (*(code *)PTR_FUN_06013d20)(param_1 + 0xc,param_2,param_3);
      iVar1 = 1;
    }
    else if ((*(byte *)(param_2 + 0xb) & 6) == 2) {
      iVar1 = (*(code *)PTR_FUN_06013d24)(param_1 + 0xc,param_2,param_3);
    }
    else {
      iVar1 = (*(code *)PTR_FUN_06013d28)(param_1 + 0xc,param_2,param_3);
    }
    if (iVar1 == 0) {
      param_1 = 0;
    }
    else {
      *(undefined4 *)(param_1 + 4) = 0;
      *(undefined4 *)(param_1 + 8) = 0;
    }
  }
  return param_1;
}
