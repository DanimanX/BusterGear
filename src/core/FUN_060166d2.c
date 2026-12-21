/* ROM 0x060166D2  FUN_060166d2  size=0x6E */
// @func 0x060166D2 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_060166d2(int param_1)

{
  if (*(int *)(param_1 + 0x84) < 1) {
    return 6;
  }
  if (*(int *)(param_1 + 0x9c) == 0) {
    return *(undefined4 *)(param_1 + 0xa0);
  }
  if (*(int *)(param_1 + 0xa0) == 0) {
    FUN_0601681a(param_1);
    if (*(int *)(param_1 + 0x78) == 0) goto LAB_06016736;
    *(undefined4 *)(param_1 + 0xa0) = 5;
  }
  else if (*(int *)(param_1 + 0xa0) != 5) goto LAB_06016736;
  (*(code *)PTR_FUN_0601683c)(param_1,*(undefined4 *)(param_1 + 0x78),0xffffffff);
  *(int *)(param_1 + 0x88) = *(int *)(param_1 + 0x88) + *(int *)(*(int *)(param_1 + 0x78) + 0xc);
  *(undefined4 *)(param_1 + 0x78) = 0;
  if (*(int *)(param_1 + 0x88) < *(int *)(param_1 + 0x84)) {
    *(undefined4 *)(param_1 + 0xa0) = 0;
  }
  else {
    *(undefined4 *)(param_1 + 0xa0) = 6;
  }
LAB_06016736:
  return *(undefined4 *)(param_1 + 0xa0);
}
