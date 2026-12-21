/* ROM 0x060197A6  FUN_060197a6  size=0x3E */
// @func 0x060197A6 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int * FUN_060197a6(int param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)FUN_060196d8();
  if (piVar1 == (int *)0x0) {
    return (int *)0x0;
  }
  iVar2 = 0;
  if (0 < param_1) {
    do {
      if (*piVar1 == 0) {
        return (int *)0x0;
      }
      iVar2 = iVar2 + 1;
      piVar1 = (int *)((int)piVar1 + *piVar1);
    } while (iVar2 < param_1);
  }
  return piVar1;
}
