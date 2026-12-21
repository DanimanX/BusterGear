/* ROM 0x0601699C  FUN_0601699c  size=0xE4 */
// @func 0x0601699C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_0601699c(undefined4 param_1, int param_2, int param_3, int param_4, int param_5, uint param_6)

{
  uint *puVar1;
  uint uVar2;
  int iStack_54;
  int iStack_50;
  uint uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  int iStack_40;
  int iStack_3c;
  undefined4 uStack_38;
  int iStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  
  uVar2 = param_6 >> 2;
  if (uVar2 != 0) {
    (*(code *)PTR_FUN_06016a34)(param_1);
    uStack_2c = 0;
    uStack_28 = 1;
    uStack_24 = 0xf;
    (*(code *)PTR_FUN_06016a38)(&uStack_2c);
    if (param_3 < 1) {
      if (param_3 < 0) {
        uStack_48 = 2;
      }
      else {
        uStack_48 = 0;
      }
    }
    else {
      uStack_48 = 1;
    }
    if (param_5 < 1) {
      if (param_5 < 0) {
        uStack_44 = 2;
      }
      else {
        uStack_44 = 0;
      }
    }
    else {
      uStack_44 = 1;
    }
    iStack_40 = (int)DAT_06016b70;
    iStack_3c = (int)DAT_06016b72;
    uStack_38 = 0;
    iStack_30 = (int)DAT_06016b74;
    iStack_54 = param_4;
    iStack_50 = param_2;
    uStack_4c = uVar2;
    (*(code *)PTR_FUN_06016b78)(&iStack_54,param_1);
    (*(code *)PTR_FUN_06016b7c)(param_1);
    (*(code *)PTR_FUN_06016b80)(param_2,param_6);
  }
  puVar1 = DAT_06016b84;
  *DAT_06016b84 = param_6 & 3;
  puVar1[2] = param_3 * uVar2 * 4 + param_2;
  puVar1[1] = param_5 * uVar2 * 4 + param_4;
  return;
}
