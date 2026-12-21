/* ROM 0x0601924A  FUN_0601924a  size=0x1C */
// @func 0x0601924A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_0601924a(void)

{
  uint uVar1;
  
  uVar1 = (*(code *)PTR_FUN_060192ac)();
  if (((int)DAT_0601929c & uVar1) == 0) {
    return 0;
  }
  return 1;
}
