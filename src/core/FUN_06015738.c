/* ROM 0x06015738  FUN_06015738  size=0x20 */
// @func 0x06015738 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06015738(void)

{
  int iVar1;
  
  (*(code *)PTR_FUN_06015870)();
  iVar1 = (*(code *)PTR_FUN_06015874)();
  if (iVar1 == 0) {
    return 0;
  }
  return 1;
}
