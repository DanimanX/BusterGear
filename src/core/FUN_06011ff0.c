/* ROM 0x06011FF0  FUN_06011ff0  size=0x4C */
// @func 0x06011FF0 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

uint FUN_06011ff0(void)

{
  undefined4 *puVar1;
  uint in_sr;
  uint uVar2;
  
  uVar2 = in_sr & (int)DAT_0601203c & 0xfff0fff | 0xf0;
  (*(code *)*DAT_06012040)(0xffffffff,(int)DAT_0601203e);
  *DAT_06012044 = 0;
  puVar1 = DAT_0601204c;
  *DAT_06012048 = 0;
  *puVar1 = 0;
  return (uint)((ushort)(in_sr >> 4) & 0xf) << 4 | uVar2 & (int)DAT_0601203c;
}
