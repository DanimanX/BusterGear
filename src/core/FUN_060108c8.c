/* ROM 0x060108C8  FUN_060108c8  size=0x102 */
// @func 0x060108C8 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

uint FUN_060108c8(void)

{
  undefined *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  uint in_sr;
  uint uVar4;
  
  uVar4 = in_sr & (int)DAT_06010a04 & 0xfff0fff | 0xf0;
  (*(code *)*DAT_06010a08)(PTR_DAT_06010a0c);
  puVar1 = PTR_FUN_06010a10;
  (*(code *)PTR_FUN_06010a10)(0x4d,0);
  (*(code *)puVar1)(0x4c,0);
  (*(code *)puVar1)(0x4b,0);
  (*(code *)puVar1)(0x4a,0);
  (*(code *)puVar1)(0x49,0);
  (*(code *)puVar1)(0x48,0);
  (*(code *)puVar1)(0x47,0);
  (*(code *)puVar1)(0x46,0);
  (*(code *)puVar1)(0x45,0);
  (*(code *)puVar1)(0x44,0);
  (*(code *)puVar1)(0x43,0);
  (*(code *)puVar1)(0x42,0);
  (*(code *)puVar1)(0x41,0);
  (*(code *)puVar1)(0x40,0);
  puVar2 = DAT_06010a14;
  (*(code *)*DAT_06010a14)(0x60,0);
  (*(code *)*puVar2)(0x61,0);
  (*(code *)*puVar2)(0x62,0);
  (*(code *)*puVar2)(99,0);
  (*(code *)*puVar2)(100,0);
  (*(code *)*puVar2)(0x65,0);
  (*(code *)*puVar2)(0x66,0);
  (*(code *)*puVar2)(0x68,0);
  (*(code *)*puVar2)(0x69,0);
  (*(code *)*puVar2)(0x6c,0);
  (*(code *)*puVar2)(0x6d,0);
  (*(code *)*puVar2)(0x6e,0);
  (*(code *)PTR_FUN_06010a18)();
  (*(code *)PTR_FUN_06010a1c)();
  (*(code *)PTR_FUN_06010a20)();
  (*(code *)PTR_FUN_06010a24)();
  (*(code *)PTR_FUN_06010a28)();
  uVar3 = (uint)DAT_06010a04;
  *DAT_06010a2c = 0;
  return uVar4 & uVar3;
}
