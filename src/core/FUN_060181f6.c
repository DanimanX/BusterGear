/* ROM 0x060181F6  FUN_060181f6  size=0x1E */
// @func 0x060181F6 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_060181f6(int param_1)

{
  if ((*(int *)(*DAT_060182cc + (int)DAT_060182c8) == 0) ||
     (*(int *)(*DAT_060182cc + (int)DAT_060182ca) != param_1)) {
    return 1;
  }
  return 0;
}
