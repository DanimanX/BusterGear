/* ROM 0x06010D36  FUN_06010d36  size=0x42 */
// @func 0x06010D36 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06010d36(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = DAT_06010e00;
  *DAT_06010e04 = param_1;
  if (*(short *)(param_1 * 4 + iVar1) == 0) {
    return 1;
  }
  uVar2 = (**(code **)(*DAT_06010e08 + 0xc))
                    (param_1,0,(char)((char)param_1 * '\x18') + DAT_06010e0c);
  return uVar2;
}
