/* ROM 0x06017B2C  FUN_06017b2c  size=0x1D8 */
// @func 0x06017B2C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06017b2c(int param_1, undefined4 param_2)

{
  bool bVar1;
  int *piVar2;
  undefined4 *puVar3;
  undefined *puVar4;
  byte bVar9;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar10;
  int local_38;
  undefined4 uStack_34;
  byte local_30 [4];
  byte local_2c [16];
  
  puVar4 = PTR_FUN_06017bfc;
  puVar3 = DAT_06017bf8;
  piVar2 = DAT_06017bf4;
  *DAT_06017bf4 = param_1;
  *puVar3 = 0;
  uStack_34 = param_2;
  (*(code *)puVar4)();
  FUN_06017b04(uStack_34);
  FUN_06018214(local_2c);
  bVar9 = local_2c[0] & 0xf;
  if (bVar9 == 6) {
    return 0xfffffff3;
  }
  if (bVar9 == 7) {
    return 0xfffffff2;
  }
  if (bVar9 == 9) {
    return 0xfffffff6;
  }
  if (bVar9 == 10) {
    return 0xfffffff0;
  }
  uVar5 = (*(code *)PTR_FUN_06017c00)();
  if ((uVar5 & 0x20) != 0) {
    return 0xfffffff3;
  }
  (*(code *)PTR_FUN_06017c04)();
  iVar6 = (*(code *)PTR_FUN_06017c08)(0,0,4,0xf);
  puVar4 = PTR_FUN_06017c0c;
  if (iVar6 != 0) {
    return 0xfffffffe;
  }
  iVar6 = 0;
  local_38 = 0;
  while (iVar7 = (*(code *)puVar4)(0,0xffffffff), iVar7 != 0) {
    if ((iVar7 != -1) || ((int)PTR_DAT_06017c10 < iVar6)) {
      return 0xfffffffe;
    }
    iVar6 = iVar6 + 1;
    local_38 = -1;
  }
  *(undefined **)(*piVar2 + 0x3c) = PTR_DAT_06017c10;
  local_38 = 0;
  while (iVar6 = (*(code *)PTR_FUN_06017cf4)(0x40), puVar4 = PTR_FUN_06017cf8, iVar6 == 0) {
    iVar6 = *(int *)(*piVar2 + 0x3c) + -1;
    *(int *)(*piVar2 + 0x3c) = iVar6;
    if (iVar6 == 0) {
      return 0xfffffffe;
    }
  }
  *(undefined4 *)(*piVar2 + 0x3c) = 0;
  (*(code *)puVar4)(0xffffffe7);
  iVar6 = (int)DAT_06017cea;
  iVar10 = 0;
  iVar7 = (int)DAT_06017cec;
  bVar1 = false;
  do {
    while( true ) {
      do {
        if (bVar1) {
          (*(code *)PTR_FUN_06017cfc)(&local_38);
          iVar6 = (int)DAT_06017cf0;
          iVar7 = *DAT_06017d00;
          local_38 = (*(code *)PTR_FUN_06017d04)(iVar7 + iVar6);
          if (local_38 != 0) {
            return 0xfffffffe;
          }
          (*(code *)PTR_FUN_06017d08)(0,local_30);
          (*(code *)PTR_FUN_06017d08)(local_30[0],local_30);
          if ((DAT_06017d0c & *(uint *)(iVar7 + iVar6 + (local_30[0] - 1) * 4)) == 0) {
            return 0xfffffff1;
          }
          local_38 = (*(code *)PTR_FUN_06017d10)(DAT_06017cf2 + -3);
          *(undefined **)(*piVar2 + 0x3c) = PTR_DAT_06017d14;
          do {
            iVar6 = (*(code *)PTR_FUN_06017f14)(0x40);
            if (iVar6 != 0) {
              *(undefined4 *)(*piVar2 + 0x3c) = 0;
              FUN_06018214(*piVar2 + 0x40);
              return 0;
            }
            iVar6 = *(int *)(*piVar2 + 0x3c) + -1;
            *(int *)(*piVar2 + 0x3c) = iVar6;
          } while (iVar6 != 0);
          return 0xfffffffe;
        }
        iVar8 = (*(code *)PTR_FUN_06017cf4)((int)DAT_06017cee);
      } while (iVar8 == 0);
      (*(code *)PTR_FUN_06017cf8)(iVar6);
      iVar10 = iVar10 + 1;
      if (iVar7 < iVar10) {
        return 0xfffffffe;
      }
      FUN_06018214(local_2c);
      bVar9 = local_2c[0] & 0xf;
      if ((bVar9 != 1) && (bVar9 != 2)) break;
      bVar1 = true;
    }
    if (bVar9 == 9) {
      return 0xfffffff6;
    }
  } while (bVar9 != 10);
  return 0xfffffff0;
}
