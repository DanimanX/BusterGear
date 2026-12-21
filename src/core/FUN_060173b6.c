/* ROM 0x060173B6  FUN_060173b6  size=0x2E */
// @func 0x060173B6 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_060173b6(uint param_1)

{
  int iVar1;
  
  if ((param_1 & 0x40) == 0) {
    if ((param_1 & 0x10) == 0) {
      iVar1 = (int)DAT_060174a0;
    }
    else if ((param_1 & 8) == 0) {
      iVar1 = (int)DAT_0601749e;
    }
    else {
      iVar1 = 0;
    }
  }
  else {
    iVar1 = (int)DAT_060173c2;
  }
  return iVar1;
}
