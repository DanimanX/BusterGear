/* ROM 0x060185F8  FUN_060185f8  size=0x30 */
// @func 0x060185F8 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_060185f8(void)

{
  int iVar1;
  undefined4 local_10;
  undefined1 auStack_c [4];
  undefined1 auStack_8 [8];
  
  iVar1 = (*(code *)PTR_FUN_060186c0)(auStack_c,auStack_8,&local_10);
  if (iVar1 == 0) {
    FUN_06019218();
    return local_10;
  }
  return 0xfffffff6;
}
