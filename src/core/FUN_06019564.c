/* ROM 0x06019564  FUN_06019564  size=0x3E */
// @func 0x06019564 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06019564(int param_1, int param_2)

{
  undefined4 local_10;
  int iStack_c;
  
  if (param_2 < 0) {
    local_10 = 0;
  }
  else {
    iStack_c = param_2;
    (*(code *)PTR_FUN_06019680)(param_2,&local_10,0);
  }
  *(undefined4 *)(param_1 + 0x1c) = 1;
  *(undefined4 *)(param_1 + 0x20) = local_10;
  *(undefined4 *)(param_1 + 0x2c) = 0;
  *(undefined4 *)(param_1 + 0x28) = 0;
  *(undefined4 *)(param_1 + 0x24) = 0;
  return;
}
