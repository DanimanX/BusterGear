/* ROM 0x06016CA0  FUN_06016ca0  size=0x5C */
// @func 0x06016CA0 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06016ca0(int param_1)

{
  undefined4 uVar1;
  undefined *puVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1 + 0x38);
  if (iVar3 == 0) {
    puVar2 = (undefined *)(DAT_06016d38 & **(uint **)(param_1 + 0x10));
    if (((PTR_DAT_06016d3c <= puVar2) && (puVar2 < (undefined *)(DAT_06016d40))) ||
       (((undefined *)(DAT_06016d44) <= puVar2 && (puVar2 < (undefined *)(DAT_06016d48))))) {
      iVar3 = 3;
    }
  }
  else if (iVar3 == 4) {
    if (*(int *)(*(int *)(param_1 + 0x10) + 0xc) < 0) {
      return 1;
    }
    return 0;
  }
                    /* WARNING: Could not emulate address calculation at 0x06016cf6 */
                    /* WARNING: Treating indirect jump as call */
  uVar1 = (**(code **)(PTR_PTR_06016d58 + (char)((char)iVar3 * '\f')))();
  return uVar1;
}
