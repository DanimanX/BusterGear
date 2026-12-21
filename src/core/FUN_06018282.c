/* ROM 0x06018282  FUN_06018282  size=0x58 */
// @func 0x06018282 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06018282(undefined4 param_1, int param_2)

{
  uint uVar1;
  byte local_10 [16];
  
  if (*(int *)(*DAT_060182cc + 0x38) != param_2) {
    return 0xfffffff7;
  }
  uVar1 = FUN_06018214(local_10);
  if ((uVar1 & 0x20) != 0) {
    return 0xfffffff3;
  }
  if ((local_10[0] & 0xf) == 7) {
    return 0xfffffff2;
  }
  (*(code *)PTR_FUN_060183f0)(param_1);
  return 0;
}
