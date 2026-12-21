/* ROM 0x0601972C  FUN_0601972c  size=0x28 */
// @func 0x0601972C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_0601972c(void)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)FUN_060196d8();
  if (piVar1 == (int *)0x0) {
    return 0;
  }
  iVar2 = 0;
  for (; *piVar1 != 0; piVar1 = (int *)((int)piVar1 + *piVar1)) {
    iVar2 = iVar2 + 1;
  }
  return iVar2;
}
