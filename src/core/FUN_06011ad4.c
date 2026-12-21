/* ROM 0x06011AD4  FUN_06011ad4  size=0x54 */
// @func 0x06011AD4 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

uint FUN_06011ad4(void)

{
  byte *pbVar1;
  undefined1 *puVar2;
  int iVar3;
  uint in_sr;
  uint uVar4;
  
  puVar2 = DAT_06011b30;
  pbVar1 = DAT_06011b2c;
  uVar4 = in_sr & (int)DAT_06011b28 & 0xfff0fff | 0xf0;
  do {
    uVar4 = uVar4 & 0xfffffffe | (uint)((*DAT_06011b2c & 1) == 1);
  } while (((byte)uVar4 & 1) == 1);
  *DAT_06011b2c = 1;
  *puVar2 = 3;
  do {
    uVar4 = uVar4 & 0xfffffffe;
  } while ((*pbVar1 & 1) != 0);
  for (iVar3 = (int)DAT_06011b2a; uVar4 = uVar4 & 0xfffffffe | (uint)(iVar3 == 0), (iVar3 == 0) == 0
      ; iVar3 = iVar3 + -1) {
  }
  return (in_sr >> 4 & 0xf) << 4 | uVar4 & (int)DAT_06011b28;
}
