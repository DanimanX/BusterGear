/* ROM 0x060194D4  FUN_060194d4  size=0x38 */
// @func 0x060194D4 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

longlong FUN_060194d4(undefined4 param_1)

{
  uint in_sr;
  uint uVar1;
  
  uVar1 = in_sr & (int)DAT_06019542 & 0xfff0fff | 0xf0;
  (*(code *)PTR_FUN_0601954c)(param_1,in_sr >> 4 & 0xf);
  return (ulonglong)(uVar1 & (int)DAT_06019542) << 0x20;
}
