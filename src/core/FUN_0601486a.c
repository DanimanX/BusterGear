/* ROM 0x0601486A  FUN_0601486a  size=0x18 */
// @func 0x0601486A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_0601486a(undefined2 *param_1)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  undefined2 *puVar3;
  
  puVar2 = DAT_06014898;
  puVar1 = DAT_06014894;
  *param_1 = *DAT_06014894;
  puVar3 = DAT_0601489c;
  param_1[1] = *puVar2;
  param_1[2] = *puVar3;
  param_1[3] = puVar1[6];
  return;
}
