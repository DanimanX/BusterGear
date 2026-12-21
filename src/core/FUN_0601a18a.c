/* ROM 0x0601A18A  FUN_0601a18a  size=0x1E */
// @func 0x0601A18A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_0601a18a(uint param_1, int param_2)

{
  bool bVar1;
  uint uVar2;
  undefined4 *puVar3;
  
  uVar2 = param_1 & DAT_0601a1b0 | DAT_0601a1b4;
  puVar3 = (undefined4 *)(uVar2 & 0xfffffff0);
  do {
    *puVar3 = 0;
    bVar1 = puVar3 < (undefined4 *)(param_2 + uVar2 + -0x10);
    puVar3 = puVar3 + 4;
  } while (bVar1);
  return;
}
