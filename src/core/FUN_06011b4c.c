/* ROM 0x06011B4C  FUN_06011b4c  size=0x22 */
// @func 0x06011B4C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_06011b4c(void)

{
  int iVar1;
  
  while (((_DAT_ffffffb0 & 1) != 0 && ((_DAT_ffffff8c & 3) == 1))) {
    iVar1 = 0x10;
    do {
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}
