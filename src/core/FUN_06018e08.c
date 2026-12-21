/* ROM 0x06018E08  FUN_06018e08  size=0x1C6 */
// @func 0x06018E08 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06018e08(int *param_1)

{
  undefined *puVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  int local_30;
  int iStack_2c;
  undefined1 auStack_28 [4];
  byte local_24 [16];
  
  piVar2 = DAT_06018eb0;
  puVar1 = PTR_FUN_06018eac;
  if (*(int *)((int)DAT_06018ea8 + *DAT_06018eb0) == 1) {
    iVar3 = (*(code *)PTR_FUN_06018eac)(&local_30,&iStack_2c,auStack_28);
    if (iVar3 != 0) {
      iVar3 = (int)DAT_06018ea8;
      *(undefined4 *)(*piVar2 + iVar3) = 0;
      **(undefined4 **)(*piVar2 + iVar3 + 8) = 0xffffffff;
      return 0xfffffff5;
    }
    *param_1 = *param_1 + 1;
    iVar3 = (int)*(short *)(*piVar2 + (int)DAT_06018eaa);
    if (((iVar3 == 0) || (iVar3 == 1)) || ((local_30 <= iVar3 && (iVar3 < local_30 + iStack_2c)))) {
      *(undefined4 *)(*piVar2 + (int)DAT_06018ea8) = 3;
    }
    else {
      iVar3 = (*(code *)PTR_FUN_06018eb4)(0x17,(int)*(short *)(*piVar2 + (int)DAT_06018eaa));
      if (iVar3 != 0) {
        iVar3 = (int)DAT_06018ea8;
        *(undefined4 *)(*piVar2 + iVar3) = 0;
        **(undefined4 **)(*piVar2 + iVar3 + 8) = 0xffffffff;
        return 0xfffffff5;
      }
      *param_1 = *param_1 + 1;
      *(undefined4 *)(*piVar2 + (int)DAT_06018f70) = 2;
    }
  }
  if ((*(int *)((int)DAT_06018f70 + *piVar2) == 2) &&
     (iVar3 = FUN_06019170((int)DAT_06018f72), iVar3 != 0)) {
    iVar3 = (*(code *)puVar1)(&local_30,&iStack_2c,auStack_28);
    if ((iVar3 != 0) ||
       ((*(short *)(*DAT_06018f78 + (int)DAT_06018f74) < local_30 &&
        (local_30 + iStack_2c <= (int)*(short *)((int)DAT_06018f74 + *DAT_06018f78))))) {
      iVar3 = (int)DAT_06018f70;
      *(undefined4 *)(*piVar2 + iVar3) = 0;
      **(undefined4 **)(*piVar2 + iVar3 + 8) = 0xffffffff;
      return 0xfffffff5;
    }
    *(undefined4 *)(*piVar2 + (int)DAT_06018f70) = 3;
  }
  if (*(int *)((int)DAT_06018f70 + *piVar2) == 3) {
    uVar4 = FUN_06018214(local_24);
    if ((uVar4 & 0x20) != 0) {
      return 0xfffffff3;
    }
    if ((local_24[0] & 0xf) == 7) {
      return 0xfffffff2;
    }
    iVar3 = (*(code *)PTR_FUN_06018f7c)
                      ((int)*(short *)(*piVar2 + DAT_06018f74 + 2),
                       (int)*(short *)(*piVar2 + (int)DAT_06018f74));
    if (iVar3 != 0) {
      return 1;
    }
    FUN_06019218();
    *param_1 = *param_1 + 1;
    *(undefined4 *)(*piVar2 + (int)DAT_0601906c) = 4;
  }
  if ((*(int *)((int)DAT_0601906c + *piVar2) == 4) &&
     (iVar3 = FUN_06019170((int)DAT_0601906e), iVar3 != 0)) {
    *(undefined4 *)(*piVar2 + (int)DAT_0601906c) = 0;
    iVar3 = (*(code *)puVar1)(&local_30,&iStack_2c,auStack_28);
    if (iVar3 != 0) {
      iVar3 = (int)DAT_0601906c;
      *(undefined4 *)(*piVar2 + iVar3) = 0;
      **(undefined4 **)(*piVar2 + iVar3 + 8) = 0xffffffff;
      return 0xfffffff5;
    }
    **(int **)(*piVar2 + (int)DAT_06019070) = iStack_2c;
  }
  return *(undefined4 *)((int)DAT_0601906c + *piVar2);
}
