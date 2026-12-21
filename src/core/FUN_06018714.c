/* ROM 0x06018714  FUN_06018714  size=0x64 */
// @func 0x06018714 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06018714(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = 0x58;
  }
  else if (param_1 == 1) {
    iVar1 = (int)DAT_06018778;
  }
  else if (param_1 == 2) {
    iVar1 = (int)DAT_0601877a;
  }
  else if (param_1 == 3) {
    iVar1 = (int)DAT_0601877c;
  }
  else if (param_1 == 4) {
    iVar1 = (int)DAT_0601877e;
  }
  else if (param_1 == 5) {
    iVar1 = (int)DAT_06018780;
  }
  else if (param_1 == 6) {
    iVar1 = (int)DAT_06018782;
  }
  else {
    if (param_1 != 7) goto LAB_0601876a;
    iVar1 = (int)DAT_06018784;
  }
  param_1 = *(int *)(*DAT_06018788 + iVar1);
LAB_0601876a:
  if (param_1 == 0) {
    return 1;
  }
  return 0;
}
