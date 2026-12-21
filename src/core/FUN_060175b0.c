/* ROM 0x060175B0  FUN_060175b0  size=0xD0 */
// @func 0x060175B0 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_060175b0(int param_1)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined1 local_14;
  undefined1 uStack_13;
  undefined1 uStack_12;
  undefined1 uStack_11;
  undefined1 uStack_10;
  undefined1 uStack_f;
  
  *(undefined4 *)(param_1 + 0x1c) = 0;
  *(undefined4 *)(param_1 + 0x34) = 1;
  local_14 = *(undefined1 *)(param_1 + 0xe);
  uStack_13 = 0;
  uStack_12 = 0;
  uStack_11 = 0;
  uStack_10 = 0;
  uStack_f = 0;
  (*(code *)PTR_FUN_060176d8)();
  puVar1 = PTR_FUN_060176dc;
  *(undefined4 *)(param_1 + 0x38) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x40) = 0;
  *(undefined4 *)(param_1 + 0x3c) = 0;
  *(undefined4 *)(param_1 + 0x48) = 0;
  *(undefined4 *)(param_1 + 0x44) = 0;
  iVar2 = (*(code *)puVar1)(&uStack_18);
  if (iVar2 == 0) {
    *(undefined4 *)(param_1 + 0x20) = uStack_18;
    iVar2 = (*(code *)PTR_FUN_060176e0)(&local_1c);
    puVar1 = PTR_FUN_060176e8;
    if (iVar2 == 0) {
      *(undefined4 *)(param_1 + 0x28) = local_1c;
      iVar2 = (*(code *)puVar1)(local_1c,*(undefined4 *)(param_1 + 0x34),&local_14,0,0);
      if (iVar2 == 0) {
        iVar2 = (*(code *)PTR_FUN_060176ec)(local_1c,uStack_18,(int)DAT_060176d6);
        if (iVar2 == 0) {
          iVar2 = (*(code *)PTR_FUN_060176f0)();
          if (iVar2 == 0) {
            uVar3 = 1;
          }
          else {
            uVar3 = 0;
          }
        }
        else {
          uVar3 = 0;
        }
      }
      else {
        uVar3 = 0;
      }
    }
    else {
      (*(code *)PTR_FUN_060176e4)(uStack_18);
      uVar3 = 0;
    }
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}
