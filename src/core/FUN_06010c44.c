/* ROM 0x06010C44  FUN_06010c44  size=0x18 */
// @func 0x06010C44 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06010c44(void)

{
  if (*DAT_06010c78 == 0) {
    FUN_06010b04();
  }
  return *(undefined4 *)(*DAT_06010c78 + 4);
}
