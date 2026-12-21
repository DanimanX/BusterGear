/* ROM 0x060134D6  FUN_060134d6  size=0xA4 */
// @func 0x060134D6 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_060134d6(int param_1)

{
  int iVar1;
  undefined1 auStack_c [8];
  
  if (param_1 == 0) {
    iVar1 = FUN_06013b6a(0xfffffff5);
    return iVar1;
  }
  if (*(int *)(param_1 + 8) != 0) {
    if ((*DAT_06013628 == 1) && ((*(code *)PTR_FUN_0601362c)(param_1,auStack_c), *DAT_06013628 == 1)
       ) {
      return *(int *)(param_1 + 8);
    }
    if (*(int *)(param_1 + 8) == -1) {
      iVar1 = FUN_060134ac(param_1);
      return iVar1;
    }
    iVar1 = FUN_06013ee2(param_1);
    if (iVar1 < 0) {
      return iVar1;
    }
    iVar1 = FUN_06013f92(param_1);
    if (iVar1 == 6) {
      iVar1 = FUN_06013ee2(param_1);
      if (iVar1 < 0) {
        return iVar1;
      }
      iVar1 = FUN_0601417a(param_1);
      if (iVar1 != 0) {
        *(undefined4 *)(param_1 + 4) = 0;
        *(undefined4 *)(param_1 + 8) = 0;
        FUN_06013c0c(param_1);
      }
    }
  }
  FUN_06013b6a(0);
  return *(int *)(param_1 + 8);
}
