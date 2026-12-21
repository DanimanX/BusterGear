/* ROM 0x0601A440  FUN_0601a440  size=0x32 */
// @func 0x0601A440 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

uint FUN_0601a440(uint *param_1, int param_2)

{
  uint uVar1;
  uint uVar2;
  uint in_sr;
  
  uVar2 = (uint)DAT_0601a472;
  uVar1 = (uint)DAT_0601a472;
  *param_1 = (uint)*(byte *)(param_2 + DAT_0601a4a0);
  return (in_sr >> 4 & 0xf) << 4 | (in_sr & uVar2 & 0xfff0fff | 0xf0) & uVar1;
}
