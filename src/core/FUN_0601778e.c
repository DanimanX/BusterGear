/* ROM 0x0601778E  FUN_0601778e  size=0x18 */
// @func 0x0601778E DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

/* WARNING: Switch with 1 destination removed at 0x060177a2 */

int FUN_0601778e(int param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4)

{
  int iVar1;
  
  (*(code *)PTR_FUN_060178f4)(*(undefined4 *)(param_1 + 4),0,0xffffffff,param_4,param_1);
  FUN_060187ea(PTR_DAT_06018978);
  do {
    iVar1 = FUN_06018628();
  } while (iVar1 == 1);
  FUN_060187ea(0);
  return iVar1;
}
