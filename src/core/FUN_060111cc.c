/* ROM 0x060111CC  FUN_060111cc  size=0x56 */
// @func 0x060111CC DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060111cc(void)

{
  undefined *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  int iVar4;
  
  puVar1 = PTR_FUN_06011244;
  *DAT_06011240 = 0;
  uVar3 = (*(code *)puVar1)();
  if ((uVar3 & 0x20) != 0) {
    FUN_0601141a();
  }
  iVar4 = (*(code *)PTR_FUN_06011248)(0,0,5,0xf);
  if (iVar4 != 0) {
    FUN_0601141a();
  }
  iVar4 = (*(code *)PTR_FUN_06011250)(DAT_0601124c);
  if (iVar4 != 0) {
    FUN_0601141a();
  }
  puVar2 = DAT_06011254;
  *DAT_0601122c = 0;
  *puVar2 = 0;
  puVar2 = DAT_06011258;
  *DAT_06011238 = 0;
  *puVar2 = 1;
  return;
}
