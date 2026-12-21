/* ROM 0x0601878C  FUN_0601878c  size=0x5E */
// @func 0x0601878C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_0601878c(int param_1, undefined4 param_2)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = FUN_06018812(param_2);
    return iVar1;
  }
  if (param_1 == 1) {
    iVar1 = FUN_0601898c(param_2);
    return iVar1;
  }
  if (param_1 == 2) {
    iVar1 = FUN_060189ee(param_2);
    return iVar1;
  }
  if (param_1 == 3) {
    iVar1 = FUN_06018b42(param_2);
    return iVar1;
  }
  if (param_1 == 4) {
    iVar1 = FUN_06018bd0(param_2);
    return iVar1;
  }
  if (param_1 == 5) {
    iVar1 = FUN_06018ce4(param_2);
    return iVar1;
  }
  if (param_1 == 6) {
    iVar1 = FUN_06018ff0(param_2);
    return iVar1;
  }
  if (param_1 == 7) {
    iVar1 = FUN_06018e08(param_2);
    return iVar1;
  }
  return param_1;
}
