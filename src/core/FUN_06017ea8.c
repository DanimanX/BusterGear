/* ROM 0x06017EA8  FUN_06017ea8  size=0x22 */
// @func 0x06017EA8 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06017ea8(int param_1)

{
  int iVar1;
  
  iVar1 = *DAT_06017f18;
  if (*(int *)(iVar1 + 0x30) == 0) {
    return 0xfffffff9;
  }
  if (*(int *)(iVar1 + 0x38) == param_1) {
    *(undefined4 *)(iVar1 + 0x30) = 0;
    return 0;
  }
  return 0xfffffff7;
}
