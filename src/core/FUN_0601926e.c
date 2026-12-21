/* ROM 0x0601926E  FUN_0601926e  size=0x2A */
// @func 0x0601926E DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_0601926e(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = (int)DAT_060192a0;
  do {
    iVar1 = FUN_0601924a();
    if (iVar1 == 1) {
      FUN_06019266();
      return 0;
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < iVar2);
  return 1;
}
