/* ROM 0x06011A64  FUN_06011a64  size=0x5A */
// @func 0x06011A64 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_06011a64(void)

{
  undefined1 *puVar1;
  uint uVar2;
  undefined2 *puVar3;
  undefined1 *puVar4;
  uint in_sr;
  
  uVar2 = (uint)DAT_06011abe;
  puVar3 = (undefined2 *)(int)DAT_06011ac2;
  *(undefined2 *)(int)DAT_06011ac0 = 0;
  *puVar3 = 0;
  puVar1 = (undefined1 *)(int)DAT_06011ac6;
  puVar4 = (undefined1 *)(int)DAT_06011ac8;
  *(undefined1 *)(int)DAT_06011ac4 = 0;
  *puVar1 = 1;
  *puVar4 = 0;
  *(undefined4 *)(int)DAT_06011aca = 0;
  *(short *)(int)DAT_06011acc = (short)PTR_DAT_06011ad0;
  _DAT_ffffffb0 = 0;
  _DAT_ffffff8c = 0;
  _DAT_ffffff9c = 0;
  return (in_sr >> 4 & 0xf) << 4 | in_sr & uVar2 & 0xfff0f0f;
}
