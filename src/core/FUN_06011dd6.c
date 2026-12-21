/* ROM 0x06011DD6  FUN_06011dd6  size=0x20 */
// @func 0x06011DD6 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06011dd6(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  while (*(int *)(DAT_06011e0c | DAT_06011e20) != 0) {
    iVar1 = 0x10;
    do {
      iVar1 = iVar1 + -1;
      iVar2 = iVar2 + 1;
    } while (iVar1 != 0);
  }
  *DAT_06011e24 = iVar2;
  return;
}
