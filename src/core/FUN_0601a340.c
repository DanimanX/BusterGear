/* ROM 0x0601A340  FUN_0601a340  size=0x54 */
// @func 0x0601A340 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_0601a340(undefined4 *param_1, int param_2)

{
  int iVar1;
  
  param_2 = param_2 * 0x20;
  if ((param_1[9] & 1) == 1) {
    *(undefined4 *)(param_2 + DAT_0601a478) = *param_1;
  }
  if ((param_1[9] & 2) == 2) {
    *(undefined4 *)(param_2 + DAT_0601a47c) = param_1[1];
  }
  iVar1 = DAT_0601a480;
  *(undefined4 *)(param_2 + DAT_0601a480) = param_1[2];
  *(undefined4 *)(param_2 + iVar1 + 4) = param_1[3] | param_1[4];
  *(undefined4 *)(param_2 + iVar1 + 0xc) =
       param_1[6] << 0x10 | param_1[5] | param_1[7] << 8 | param_1[8];
  return;
}
