/* ROM 0x06019D10  FUN_06019d10  size=0x30 */
// @func 0x06019D10 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06019d10(undefined4 param_1, undefined4 param_2)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar1 = (*(code *)PTR_FUN_06019e1c)();
  if ((uVar1 & 0x40) == 0) {
    return 0xffffffff;
  }
  uVar2 = (*(code *)PTR_FUN_06019e10)(0,param_1,param_2);
  return uVar2;
}
