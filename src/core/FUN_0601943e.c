/* ROM 0x0601943E  FUN_0601943e  size=0xA */
// @func 0x0601943E MATCHING
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_0601943e(int param_1)
{
  int *p = (int *)(param_1 + 28);
  return p[2] + p[3];
}
