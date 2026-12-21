/* ROM 0x0601307E  FUN_0601307e  size=0x6C */
// @func 0x0601307E DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_0601307e(int param_1, undefined4 param_2, undefined4 param_3, int *param_4, uint *param_5)

{
  int local_1c;
  int iStack_18;
  int *piStack_14;
  undefined4 uStack_10;
  int iStack_c;
  
  piStack_14 = param_4;
  uStack_10 = param_3;
  if (param_1 == 0) {
    FUN_06013b6a(0xfffffff5);
  }
  else {
    iStack_c = param_1 + 0xc;
    (*(code *)PTR_FUN_06013100)(iStack_c,param_2,0,0,&local_1c,&iStack_18,param_3,param_5);
    if (param_5 != (uint *)0x0) {
      *param_5 = *param_5 & 0xfffffff9;
    }
    if (piStack_14 != (int *)0x0) {
      *piStack_14 = (local_1c + -1) * 0x800 + iStack_18;
    }
  }
  FUN_06013b6a(0);
  return;
}
