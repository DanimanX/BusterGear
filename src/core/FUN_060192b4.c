/* ROM 0x060192B4  FUN_060192b4  size=0x28 */
// @func 0x060192B4 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060192b4(void)

{
  int *piVar1;
  
  piVar1 = DAT_060193d0;
  *(uint *)(*DAT_060193d0 + (int)DAT_060193ca) =
       *(uint *)(*DAT_060193d0 + (int)DAT_060193ca) & 0xfffffffd;
  if ((*DAT_060193d4 & 0x10) != 0) {
    *(uint *)(*piVar1 + (int)DAT_060193ca) = *(uint *)(*piVar1 + (int)DAT_060193ca) | 2;
  }
  (*(code *)PTR_FUN_060193d8)();
  return;
}
