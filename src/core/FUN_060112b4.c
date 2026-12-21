/* ROM 0x060112B4  FUN_060112b4  size=0x2C */
// @func 0x060112B4 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_060112b4(void)

{
  int iVar1;
  
  *DAT_060112f0 = 0;
  iVar1 = *DAT_060112f4;
  if (iVar1 != 0) {
    if (iVar1 == 1) {
      iVar1 = FUN_060111aa();
      *DAT_060112f4 = 2;
    }
    else if (iVar1 != 2) {
    }
  }
  return iVar1;
}
