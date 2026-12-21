/* ROM 0x0601814C  FUN_0601814c  size=0x3A */
// @func 0x0601814C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_0601814c(void)

{
  int iVar1;
  
  if (*(int *)(*DAT_060181b4 + 0x34) == -1) {
    return 0xfffffff9;
  }
  iVar1 = (*(code *)PTR_FUN_060181b8)();
  *(undefined4 *)(*DAT_060181b4 + 0x34) = 0xffffffff;
  if (iVar1 == 0) {
    (*(code *)PTR_FUN_060181bc)();
    return 0;
  }
  return 0xfffffff6;
}
