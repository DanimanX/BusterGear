/* ROM 0x06015F3A  FUN_06015f3a  size=0x1C */
// @func 0x06015F3A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06015f3a(undefined4 param_1, undefined4 *param_2)

{
  undefined4 uVar1;
  undefined4 local_10;
  undefined4 *puStack_c;
  
  puStack_c = param_2;
  uVar1 = FUN_06015d94(param_1,&local_10,4);
  *param_2 = uVar1;
  return local_10;
}
