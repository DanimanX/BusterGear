/* ROM 0x06012E92  FUN_06012e92  size=0x1C */
// @func 0x06012E92 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06012e92(int param_1)

{
  if (param_1 != 0) {
    FUN_06013af8(param_1);
    (*(code *)PTR_FUN_06012ec4)(param_1);
  }
  FUN_06013b6a(0);
  return;
}
