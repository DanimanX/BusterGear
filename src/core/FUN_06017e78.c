/* ROM 0x06017E78  FUN_06017e78  size=0x30 */
// @func 0x06017E78 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06017e78(void)

{
  int *piVar1;
  
  piVar1 = DAT_06017f18;
  if (*(int *)(*DAT_06017f18 + 0x30) == 1) {
    return 0xfffffffb;
  }
  *(undefined4 *)(*DAT_06017f18 + 0x30) = 1;
  *(int *)(*piVar1 + 0x38) = *(int *)(*piVar1 + 0x38) + 1;
  if (*(int *)(*piVar1 + 0x38) < 0) {
    *(undefined4 *)(*piVar1 + 0x38) = 0;
  }
  return *(undefined4 *)(*piVar1 + 0x38);
}
