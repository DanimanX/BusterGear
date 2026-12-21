/* ROM 0x06017D84  FUN_06017d84  size=0x30 */
// @func 0x06017D84 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06017d84(int param_1)

{
  if ((param_1 < 0) || (0x17 < param_1)) {
    return 0xfffffffa;
  }
  if (*(char *)(param_1 + *DAT_06017f18 + 0x18) == '\x01') {
    *(undefined1 *)(param_1 + *DAT_06017f18 + 0x18) = 0;
    return 0;
  }
  return 0xfffffff9;
}
