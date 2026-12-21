/* ROM 0x0601539E  FUN_0601539e  size=0x4A */
// @func 0x0601539E DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_0601539e(void)

{
  char *pcVar1;
  byte *pbVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  
  pbVar2 = (byte *)(DAT_0601541c);
  pcVar1 = DAT_06015418;
  if (*DAT_06015418 == '\x04') {
    return 1;
  }
  *DAT_06015418 = '\x03';
  if ((*pbVar2 & 1) == 1) {
    return 1;
  }
  *pbVar2 = 1;
  puVar4 = DAT_0601553c;
  puVar3 = DAT_06015534;
  *DAT_06015538 = *DAT_06015534;
  puVar5 = DAT_06015540;
  *puVar4 = puVar3[1];
  *puVar5 = puVar3[2];
  *DAT_06015544 = 0x10;
  *pcVar1 = '\x02';
  return 0;
}
