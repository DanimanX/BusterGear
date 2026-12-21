/* ROM 0x06011C6E  FUN_06011c6e  size=0x20 */
// @func 0x06011C6E DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06011c6e(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  while (*(int *)(DAT_06011ca4 | DAT_06011cb8) != 0) {
    iVar1 = 0x10;
    do {
      iVar1 = iVar1 + -1;
      iVar2 = iVar2 + 1;
    } while (iVar1 != 0);
  }
  *DAT_06011cbc = iVar2;
  return;
}
