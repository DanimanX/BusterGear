/* ROM 0x060187F2  FUN_060187f2  size=0x20 */
// @func 0x060187F2 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_060187f2(void)

{
  int iVar1;
  
  FUN_060187ea(PTR_DAT_06018978);
  do {
    iVar1 = FUN_06018628();
  } while (iVar1 == 1);
  FUN_060187ea(0);
  return iVar1;
}
