/* ROM 0x06019218  FUN_06019218  size=0x22 */
// @func 0x06019218 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06019218(void)

{
  char local_10 [16];
  
  (*(code *)PTR_thunk_FUN_060194d4_060192a8)(local_10);
  *(char *)(*DAT_060192a4 + 0x40) = local_10[0];
  return (int)local_10[0];
}
