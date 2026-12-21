/* ROM 0x0601127E  FUN_0601127e  size=0x36 */
// @func 0x0601127E DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_0601127e(void)

{
  int *piVar1;
  int iVar2;
  
  *DAT_060112f0 = 0;
  piVar1 = DAT_060112f4;
  *DAT_060112ec = 0;
  iVar2 = *piVar1;
  if (iVar2 != 0) {
    if (iVar2 == 1) {
      iVar2 = FUN_060111aa();
    }
    else if (iVar2 != 2) {
      return iVar2;
    }
    *piVar1 = 0;
  }
  return iVar2;
}
