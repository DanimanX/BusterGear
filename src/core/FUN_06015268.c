/* ROM 0x06015268  FUN_06015268  size=0x18 */
// @func 0x06015268 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int * FUN_06015268(void)

{
  int *piVar1;
  
  piVar1 = DAT_060152bc;
  if ((int)(uint)*DAT_060152b8 <= *DAT_060152bc) {
    *DAT_060152c0 = 1;
  }
  return piVar1;
}
