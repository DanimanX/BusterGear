/* ROM 0x0601319A  FUN_0601319a  size=0x64 */
// @func 0x0601319A DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

int FUN_0601319a(int param_1)

{
  int iVar1;
  int iVar2;
  int local_14;
  undefined1 auStack_10 [8];
  
  if (param_1 == 0) {
    local_14 = FUN_06013b6a(0xfffffff5);
  }
  else {
    iVar1 = FUN_06013278(param_1);
    if (iVar1 == 0) {
      iVar1 = FUN_060136aa(param_1,DAT_060131e8);
      iVar2 = FUN_06013210(param_1);
      if (iVar2 < 0) {
        local_14 = FUN_06013b6a();
      }
      else {
        FUN_0601344a(param_1,auStack_10,&local_14);
        FUN_06013b6a(0);
      }
      if (-1 < iVar1) {
        FUN_060136aa(param_1,iVar1);
      }
    }
    else {
      local_14 = iVar1;
    }
  }
  return local_14;
}
