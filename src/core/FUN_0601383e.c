/* ROM 0x0601383E  FUN_0601383e  size=0x18 */
// @func 0x0601383E DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_0601383e(void)

{
  undefined4 uVar1;
  
  uVar1 = *DAT_06013894;
  uVar1 = (*(code *)PTR_FUN_06013898)();
  return uVar1;
}
