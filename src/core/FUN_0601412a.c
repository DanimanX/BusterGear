/* ROM 0x0601412A  FUN_0601412a  size=0x48 */
// @func 0x0601412A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_0601412a(int param_1)

{
  int *piVar1;
  
  if (param_1 != 0) {
    piVar1 = (int *)(param_1 + 0x28);
    FUN_06013c0c(param_1);
    FUN_06013ada(param_1);
    if (*piVar1 == 0) {
      (*(code *)PTR_FUN_0601423c)(piVar1);
      return;
    }
    if (*piVar1 == 2) {
      (*(code *)PTR_FUN_06014240)(piVar1);
      return;
    }
  }
  return;
}
