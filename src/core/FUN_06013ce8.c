/* ROM 0x06013CE8  FUN_06013ce8  size=0xC0 */
// @func 0x06013CE8 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06013ce8(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined1 auStack_28 [8];
  int iStack_20;
  int local_1c;
  int iStack_18;
  undefined1 uStack_14;
  undefined1 uStack_13;
  undefined1 uStack_12;
  undefined1 uStack_11;
  
  iVar1 = (*(code *)PTR_FUN_06013d2c)(0);
  if (iVar1 == 4) {
    iVar1 = -2;
  }
  else if (iVar1 == 5) {
    iVar1 = -1;
  }
  else if (iVar1 == 6) {
    iVar1 = -0x19;
  }
  else {
    local_1c = (*(code *)PTR_FUN_06013e38)();
    iVar1 = (int)DAT_06013e2e;
    local_1c = local_1c + DAT_06013e2c;
    uStack_12 = 0;
    uStack_11 = 0;
    uStack_14 = 0;
    uStack_13 = 0;
    iStack_18 = iVar1;
    uVar2 = (undefined4)(FUN_06013aa8());
    iVar3 = FUN_06013c58(uVar2,&local_1c,0);
    if (iVar3 != 0) {
      iVar4 = FUN_0601319a(iVar3,1,param_1,iVar1);
      if (iVar4 != iVar1) {
        return -1;
      }
      FUN_0601383e(auStack_28);
      iVar1 = iStack_20;
    }
    if ((iVar1 == 0) &&
       (iVar4 = (*(code *)PTR_FUN_06013e40)(param_1,PTR_DAT_06013e3c,6), iVar4 != 0)) {
      iVar1 = -3;
    }
    FUN_06012e92(iVar3);
  }
  return iVar1;
}
