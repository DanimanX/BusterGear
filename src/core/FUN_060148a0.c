/* ROM 0x060148A0  FUN_060148a0  size=0x20 */
// @func 0x060148A0 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060148a0(int param_1, undefined4 param_2)

{
  undefined4 *puVar1;
  undefined *puVar2;
  
  puVar2 = PTR_PTR_060148d4;
  puVar1 = DAT_060148d0;
  *(undefined4 *)(param_1 * 4 + DAT_060148cc) = param_2;
                    /* WARNING: Could not recover jumptable at 0x060148bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*puVar1)(param_1,*(undefined4 *)(puVar2 + param_1 * 4));
  return;
}
