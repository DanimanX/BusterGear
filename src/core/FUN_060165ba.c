/* ROM 0x060165BA  FUN_060165ba  size=0x6 */
// @func 0x060165BA MATCHING
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060165ba(int param_1)

{
  *(undefined4 *)(param_1 + 0x30) = 1;
  return;
}
