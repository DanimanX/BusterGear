/* ROM 0x06014820  FUN_06014820  size=0x30 */
// @func 0x06014820 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06014820(uint param_1, uint *param_2)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if ((*DAT_0601488c & param_1) != 0) {
      *param_2 = (uint)*DAT_0601488c;
      return 0;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < (int)PTR_DAT_06014890);
  return 0xfffffffd;
}
