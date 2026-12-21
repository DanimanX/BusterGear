/* ROM 0x06019170  FUN_06019170  size=0x26 */
// @func 0x06019170 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06019170(uint param_1)

{
  uint uVar1;
  
  uVar1 = (*(code *)PTR_FUN_0601919c)();
  if ((uVar1 & param_1) == 0) {
    return 0;
  }
  return 1;
}
