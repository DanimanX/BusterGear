/* ROM 0x06015280  FUN_06015280  size=0x20 */
// @func 0x06015280 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06015280(void)

{
  if ((DAT_060152c4 <= (byte *)*DAT_060152c8) && ((*DAT_060152c4 & 0x20) == 0x20)) {
    *DAT_060152c0 = 2;
  }
  return;
}
