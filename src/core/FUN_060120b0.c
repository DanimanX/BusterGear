/* ROM 0x060120B0  FUN_060120b0  size=0x9C */
// @func 0x060120B0 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

uint FUN_060120b0(void)

{
  undefined2 *puVar1;
  ushort *puVar2;
  ushort *puVar3;
  undefined4 *puVar4;
  uint uVar5;
  uint in_sr;
  
  puVar3 = DAT_06012160;
  puVar2 = DAT_0601215c;
  puVar1 = DAT_06012158;
  *DAT_06012154 = *DAT_06012154 & 0xf7;
  *puVar1 = 0;
  puVar1 = DAT_06012164;
  uVar5 = (uint)DAT_0601214c;
  *puVar3 = *puVar2 >> 3 & 0xc | 3;
  *puVar1 = 0;
  puVar4 = DAT_06012168;
  uVar5 = in_sr & 0xfffffffe & uVar5 & 0xfff0fff | 0xf0;
  (*(code *)*DAT_06012168)(0xffffffff,(int)DAT_0601214e);
  (*(code *)PTR_FUN_06012170)(0x41,PTR_LAB_0601216c);
  (*(code *)*puVar4)(0xfffffffd,0);
  uVar5 = uVar5 & (int)DAT_0601214c & 0xfff0fff;
  *DAT_06012150 = 1;
  do {
    uVar5 = uVar5 & 0xfffffffe | (uint)(*DAT_06012150 == 0);
  } while ((*DAT_06012150 == 0) == 0);
  uVar5 = uVar5 & (int)DAT_0601214c | 0xf0;
  (*(code *)*puVar4)(0xffffffff,2);
  return (uint)((ushort)(in_sr >> 4) & 0xf) << 4 | uVar5 & (int)DAT_0601214c;
}
