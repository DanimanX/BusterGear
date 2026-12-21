/* ROM 0x0601344A  FUN_0601344a  size=0x62 */
// @func 0x0601344A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_0601344a(int param_1, undefined4 *param_2, undefined4 *param_3)

{
  undefined4 uVar1;
  uint local_14;
  int iStack_10;
  
  if (param_1 == 0) {
    FUN_06013b6a(0xfffffff5);
  }
  else {
    iStack_10 = param_1 + 0x6c;
    *param_2 = *(undefined4 *)(param_1 + 4);
    FUN_0601307e(param_1,0,0,0,&local_14);
    if ((local_14 & 0x40) == 0) {
      if (*(int *)(param_1 + 4) == 2) {
        uVar1 = (*(code *)PTR_FUN_06013620)(param_1);
        *param_3 = uVar1;
      }
      else {
        *param_3 = *(undefined4 *)(iStack_10 + 8);
      }
    }
    else {
      *param_3 = 0;
    }
  }
  FUN_06013b6a(0);
  return;
}
