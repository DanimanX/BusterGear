/* ROM 0x0601A2F0  FUN_0601a2f0  size=0x12 */
// @func 0x0601A2F0 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_0601a2f0(int param_1)

{
  uint *puVar1;
  
  puVar1 = (uint *)(param_1 * 0x10 + -0x74);
  *puVar1 = *puVar1 & 0xfffffffe;
  return;
}
