/* ROM 0x0601534A  FUN_0601534a  size=0x54 */
// @func 0x0601534A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_0601534a(void)

{
  undefined2 uVar1;
  undefined1 *puVar2;
  undefined4 *puVar3;
  int *piVar4;
  
  puVar2 = DAT_060153f0;
  *DAT_060153e8 = 1;
  *DAT_060153ec = 0;
  *puVar2 = 0;
  puVar2 = DAT_060153f8;
  *DAT_060153f4 = 0;
  *puVar2 = 0;
  puVar2 = DAT_06015400;
  *DAT_060153fc = 0;
  *puVar2 = 0;
  puVar3 = DAT_06015404;
  *DAT_060153e0 = 0;
  *puVar3 = 0;
  puVar3 = DAT_0601540c;
  *DAT_06015408 = 0;
  *puVar3 = 0;
  uVar1 = DAT_060153c2;
  *DAT_06015410 = 0;
  piVar4 = DAT_06015414;
  *(char *)*DAT_06015414 = (char)uVar1;
  *(undefined1 *)(*piVar4 + 1) = 0;
  *(char *)(*piVar4 + 2) = (char)uVar1;
  *(undefined1 *)(*piVar4 + 3) = 0;
  return;
}
