/* ROM 0x0601644C  FUN_0601644c  size=0x2A */
// @func 0x0601644C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_0601644c(int param_1)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = PTR_FUN_06016478;
  iVar2 = 0;
  if (0 < param_1) {
    do {
      (*(code *)puVar1)(iVar2,0);
      iVar2 = iVar2 + 1;
    } while (iVar2 < param_1);
  }
  return;
}
