/* ROM 0x06015E8E  FUN_06015e8e  size=0x1C */
// @func 0x06015E8E DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06015e8e(undefined4 param_1, undefined4 *param_2)

{
  undefined4 uVar1;
  short local_10 [2];
  undefined4 *puStack_c;
  
  puStack_c = param_2;
  uVar1 = FUN_06015d94(param_1,local_10,2);
  *param_2 = uVar1;
  return (int)local_10[0];
}
