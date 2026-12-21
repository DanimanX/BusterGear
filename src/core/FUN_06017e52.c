/* ROM 0x06017E52  FUN_06017e52  size=0x26 */
// @func 0x06017E52 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

uint FUN_06017e52(void)

{
  uint local_8 [2];
  
  (*(code *)PTR_FUN_06017f20)(0,local_8);
  (*(code *)PTR_FUN_06017f20)(local_8[0],local_8);
  return local_8[0] & DAT_06017f24;
}
