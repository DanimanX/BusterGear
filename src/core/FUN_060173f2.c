/* ROM 0x060173F2  FUN_060173f2  size=0x76 */
// @func 0x060173F2 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_060173f2(undefined4 param_1, int param_2, undefined4 *param_3)

{
  int iVar1;
  
  if (param_2 == 0) {
    iVar1 = (*(code *)PTR_FUN_060174a4)();
    if (iVar1 == 0) {
      *param_3 = 3;
      return 0;
    }
  }
  else if ((param_2 != 1) && (param_2 != 2)) {
    if (param_2 == 3) {
      *param_3 = 5;
      return 0;
    }
    if (param_2 == 4) {
      *param_3 = 6;
      return 0;
    }
    if (param_2 == 6) {
      *param_3 = 9;
      return 0;
    }
    *param_3 = 8;
    return 0;
  }
  *param_3 = 1;
  return 1;
}
