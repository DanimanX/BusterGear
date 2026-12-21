/* ROM 0x06015302  FUN_06015302  size=0x48 */
// @func 0x06015302 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06015302(void)

{
  int *piVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  int *piVar5;
  int *piVar6;
  uint uVar7;
  
  piVar6 = (int *)(DAT_060153e4);
  piVar5 = DAT_060153e0;
  pbVar4 = (byte *)(DAT_060153dc);
  pbVar3 = (byte *)(DAT_060153d8);
  pbVar2 = DAT_060153d0;
  piVar1 = DAT_060153c8;
  for (uVar7 = 0; uVar7 < *pbVar3; uVar7 = uVar7 + 1) {
    *(undefined1 *)((*pbVar4 + 2) * *piVar5 + *piVar6 + uVar7 + 2) =
         *(undefined1 *)(*piVar1 + *pbVar2 * uVar7);
  }
  return;
}
