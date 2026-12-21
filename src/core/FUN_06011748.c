/* ROM 0x06011748  FUN_06011748  size=0x162 */
// @func 0x06011748 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06011748(undefined4 param_1, code *param_2, undefined4 param_3, undefined4 param_4)

{
  undefined *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  (*(code *)PTR_FUN_060118ac)();
  (*(code *)PTR_FUN_060118b0)(param_1,param_2);
  puVar1 = PTR_FUN_060118b8;
  uVar4 = *DAT_060118b4;
  uVar2 = (*(code *)PTR_FUN_060118b8)(0x4d);
  *DAT_060118bc = uVar2;
  uVar2 = (*(code *)puVar1)(0x4c);
  *DAT_060118c0 = uVar2;
  uVar2 = (*(code *)puVar1)(0x4b);
  *DAT_060118c4 = uVar2;
  uVar2 = (*(code *)puVar1)(0x4a);
  *DAT_060118c8 = uVar2;
  uVar2 = (*(code *)puVar1)(0x49);
  *DAT_060118cc = uVar2;
  uVar2 = (*(code *)puVar1)(0x48);
  *DAT_060118d0 = uVar2;
  uVar2 = (*(code *)puVar1)(0x47);
  *DAT_060118d4 = uVar2;
  uVar2 = (*(code *)puVar1)(0x46);
  *DAT_060118d8 = uVar2;
  uVar2 = (*(code *)puVar1)(0x45);
  *DAT_060118dc = uVar2;
  uVar2 = (*(code *)puVar1)(0x43);
  *DAT_060118e0 = uVar2;
  uVar2 = (*(code *)puVar1)(0x44);
  *DAT_060118e4 = uVar2;
  uVar2 = (*(code *)puVar1)(0x42);
  *DAT_060118e8 = uVar2;
  uVar2 = (*(code *)puVar1)(0x41);
  *DAT_060118ec = uVar2;
  uVar2 = (*(code *)puVar1)(0x40);
  puVar1 = PTR_FUN_060118f4;
  *DAT_060118f0 = uVar2;
  uVar2 = (*(code *)puVar1)();
  uVar3 = (*param_2)(param_3,param_4);
  (*(code *)PTR_FUN_060118f8)(uVar2);
  puVar1 = PTR_FUN_060118fc;
  (*(code *)PTR_FUN_060118fc)(0x4d,*DAT_060118bc);
  (*(code *)puVar1)(0x4c,*DAT_060118c0);
  (*(code *)puVar1)(0x4b,*DAT_060118c4);
  (*(code *)puVar1)(0x4a,*DAT_060118c8);
  (*(code *)puVar1)(0x49,*DAT_060118cc);
  (*(code *)puVar1)(0x48,*DAT_060118d0);
  (*(code *)puVar1)(0x47,*DAT_060118d4);
  (*(code *)puVar1)(0x46,*DAT_060118d8);
  (*(code *)puVar1)(0x45,*DAT_060118dc);
  (*(code *)puVar1)(0x43,*DAT_060118e0);
  (*(code *)puVar1)(0x44,*DAT_060118e4);
  (*(code *)puVar1)(0x42,*DAT_060118e8);
  (*(code *)puVar1)(0x41,*DAT_060118ec);
  (*(code *)puVar1)(0x40,*DAT_060118f0);
  (*(code *)*DAT_06011900)(uVar4);
  (*(code *)PTR_FUN_060118ac)();
  return uVar3;
}
