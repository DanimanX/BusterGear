/* ROM 0x060163CC  FUN_060163cc  size=0x22 */
// @func 0x060163CC DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_060163cc(int *param_1, int *param_2, int param_3)

{
  while( true ) {
    if (param_2 <= param_1) {
      return 0;
    }
    if ((*(char *)((int)param_1 + 0xb) == '\x02') && (*param_1 == param_3)) break;
    param_1 = param_1 + 3;
  }
  return 1;
}
