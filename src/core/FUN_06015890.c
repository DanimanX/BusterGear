/* ROM 0x06015890  FUN_06015890  size=0xA */
// @func 0x06015890 MATCHING
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06015890(int param_1)
{
  int *p = (int *)(param_1 + 28);
  return p[2] + p[3];
}
