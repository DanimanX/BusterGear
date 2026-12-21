/* ROM 0x06012050  FUN_06012050  size=0x48 */
// @func 0x06012050 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

uint FUN_06012050(void)

{
  uint uVar1;
  uint in_sr;
  uint uVar2;
  
  uVar2 = in_sr & (int)DAT_06012098 & 0xfff0fff | 0xf0;
  (*(code *)*DAT_0601209c)(0xffffffff,0x20);
  do {
    uVar1 = (uint)((DAT_060120a0 & *DAT_060120a4) == 0);
    uVar2 = uVar2 & 0xfffffffe | uVar1;
  } while (uVar1 == 0);
  return (uint)((ushort)(in_sr >> 4) & 0xf) << 4 | uVar2 & (int)DAT_06012098;
}
