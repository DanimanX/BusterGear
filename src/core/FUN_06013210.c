/* ROM 0x06013210  FUN_06013210  size=0x68 */
// @func 0x06013210 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_06013210(int param_1)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  uint local_18 [2];
  
  FUN_0601307e(param_1,0,0,0,local_18);
  puVar1 = PTR_DAT_060133fc;
  if ((local_18[0] & 0x40) == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = -1;
  }
  do {
    iVar2 = FUN_060134d6(param_1);
    if (((iVar2 == 0) || (iVar2 < 0)) || (*(int *)(param_1 + 0xa0) == 6)) {
      return iVar2;
    }
  } while (((*(int *)(param_1 + 0x74) != 0) || (iVar3 < 0)) ||
          (iVar3 = iVar3 + 1, iVar3 <= (int)puVar1));
  return -0x16;
}
