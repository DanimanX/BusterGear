/* ROM 0x0601428C  FUN_0601428c  size=0x44 */
// @func 0x0601428C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_0601428c(byte *param_1)

{
  int iVar1;
  undefined1 auStack_14 [12];
  
  iVar1 = FUN_060142d0(auStack_14);
  if (iVar1 == 0) {
    (*(code *)PTR_FUN_060143a4)(auStack_14,param_1);
    if ((*param_1 == DAT_0601439a) || ((*param_1 & 0x20) == 0)) {
      iVar1 = -8;
    }
  }
  return iVar1;
}
