/* ROM 0x06019472  FUN_06019472  size=0x62 */
// @func 0x06019472 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06019472(undefined4 param_1, undefined4 param_2, undefined1 *param_3, int param_4)

{
  int iVar1;
  
  iVar1 = (*(code *)PTR_FUN_06019544)(param_1,param_2,param_3);
  if (iVar1 == 0) {
    if (param_4 == 0) {
      *DAT_06019548 = *param_3;
    }
    else {
      FUN_0601950c(param_3);
    }
  }
  return iVar1;
}
