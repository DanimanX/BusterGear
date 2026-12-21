/* ROM 0x06010A48  FUN_06010a48  size=0x72 */
// @func 0x06010A48 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined8 FUN_06010a48(undefined4 param_1, undefined4 param_2)

{
  undefined *puVar1;
  undefined4 uVar2;
  int iVar3;
  uint in_sr;
  uint uVar4;
  uint uVar5;
  
  FUN_06010840();
  puVar1 = PTR_FUN_06010adc;
  *DAT_06010ad8 = in_sr >> 4 & 0xf;
  uVar2 = (*(code *)puVar1)();
  *DAT_06010ae0 = uVar2;
  FUN_060108c8();
  iVar3 = (*(code *)PTR_FUN_06010ae8)(DAT_06010ae4);
  uVar4 = in_sr & 0xfffffffe | (uint)(iVar3 == 0);
  if ((iVar3 == 0) != 0) {
    uVar2 = (*(code *)PTR_FUN_06010aec)(param_1,param_2);
    *DAT_06010af0 = uVar2;
  }
  FUN_060109ca();
  uVar5 = uVar4 & (int)DAT_06010ad6 & 0xfff0fff | 0xf0;
  (*(code *)PTR_FUN_06010af4)(*DAT_06010ae0);
  uVar4 = *DAT_06010ad8;
  return CONCAT44(uVar5 & (int)DAT_06010ad6,*DAT_06010af0);
}
