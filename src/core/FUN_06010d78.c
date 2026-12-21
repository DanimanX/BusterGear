/* ROM 0x06010D78  FUN_06010d78  size=0x7A */
// @func 0x06010D78 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06010d78(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *DAT_06010e04;
  if (*(short *)(iVar2 * 4 + DAT_06010e00) == 0) {
    return 1;
  }
  iVar1 = (**(code **)(*DAT_06010e08 + 0xc))
                    (iVar2,param_1,(char)((char)iVar2 * '\x18') + DAT_06010e0c);
  if (iVar1 != 0) {
    return iVar1;
  }
  if (*(int *)((char)((char)iVar2 * '\x18') + DAT_06010e10) == 0) {
    return 4;
  }
  return 0;
}
