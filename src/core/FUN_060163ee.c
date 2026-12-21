/* ROM 0x060163EE  FUN_060163ee  size=0x46 */
// @func 0x060163EE DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_060163ee(int param_1, int param_2, undefined4 param_3)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  
  puVar1 = PTR_FUN_0601642c;
  iVar3 = 0;
  if (0 < param_2) {
    do {
      iVar2 = (*(code *)puVar1)(param_1 + 0xc,param_3,0xc);
      if (iVar2 == 0) {
        return param_1;
      }
      iVar3 = iVar3 + 1;
      param_1 = param_1 + 0x18;
    } while (iVar3 < param_2);
  }
  return 0;
}
