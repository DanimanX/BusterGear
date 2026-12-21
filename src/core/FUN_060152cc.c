/* ROM 0x060152CC  FUN_060152cc  size=0x36 */
// @func 0x060152CC DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined1 * FUN_060152cc(uint param_1)

{
  int *piVar1;
  int *piVar2;
  undefined1 *puVar3;
  uint *puVar4;
  
  puVar3 = DAT_060153d0;
  piVar1 = DAT_060153c4;
  *DAT_060153c8 = *DAT_060153c4;
  puVar4 = DAT_060153d4;
  piVar2 = DAT_060153cc;
  *DAT_060153cc = *piVar1;
  *puVar3 = 1;
  while (*puVar4 < param_1) {
    *(undefined1 *)*piVar2 = *(undefined1 *)*puVar4;
    *piVar2 = *piVar2 + 1;
    *puVar4 = *puVar4 + 2;
  }
  return puVar3;
}
