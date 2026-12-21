/* ROM 0x06015D94  FUN_06015d94  size=0xC4 */
// @func 0x06015D94 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06015d94(int *param_1, int param_2, uint param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  if (*param_1 == 0) {
    (*(code *)PTR_FUN_06015dfc)(param_2,0,param_3);
  }
  else {
    iVar3 = (int)DAT_06015dec;
    if ((param_1[2] == -1) || ((int)DAT_06015dec <= param_1[2])) {
      iVar1 = (*(code *)PTR_FUN_06015e00)(*param_1,1,param_1[1],iVar3);
      if (iVar1 != iVar3) {
        if (iVar1 < 0) {
          return iVar1;
        }
        return -1;
      }
      param_1[2] = 0;
    }
    uVar2 = iVar3 - param_1[2];
    if (uVar2 < param_3) {
    }
    else {
      uVar2 = param_3;
    }
    (*(code *)PTR_FUN_06015f88)(param_2,param_1[1] + param_1[2],uVar2);
    param_1[2] = param_1[2] + uVar2;
    if (uVar2 < param_3) {
      iVar1 = (*(code *)PTR_FUN_06015f8c)(*param_1,1,param_1[1],iVar3);
      if (iVar1 != iVar3) {
        if (iVar1 < 0) {
          return iVar1;
        }
        return -1;
      }
      (*(code *)PTR_FUN_06015f88)(uVar2 + param_2,param_1[1],param_3 - uVar2);
      param_1[2] = param_3 - uVar2;
    }
  }
  return 0;
}
