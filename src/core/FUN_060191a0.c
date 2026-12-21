/* ROM 0x060191A0  FUN_060191a0  size=0x78 */
// @func 0x060191A0 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060191a0(void)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  
  piVar1 = DAT_060192a4;
  iVar3 = 0;
  do {
    *(undefined1 *)(iVar3 + *piVar1) = 0;
    puVar2 = (undefined1 *)(*piVar1 + 0x18 + iVar3);
    iVar3 = iVar3 + 1;
    *puVar2 = 0;
  } while (iVar3 < 0x17);
  *(undefined4 *)(*piVar1 + 0x30) = 0;
  *(undefined4 *)(*piVar1 + 0x34) = 0xffffffff;
  *(undefined4 *)(*piVar1 + 0x38) = 0xffffffff;
  *(undefined4 *)(*piVar1 + 0x3c) = 0;
  *(undefined4 *)(*piVar1 + 0x4c) = 0;
  *(undefined4 *)(*piVar1 + 0x50) = 0;
  *(undefined4 *)(*piVar1 + 0x54) = 0;
  *(undefined4 *)(*piVar1 + 0x58) = 0;
  iVar3 = (int)DAT_06019298;
  *(undefined4 *)(*piVar1 + iVar3) = 0;
  *(undefined4 *)(*piVar1 + iVar3 + 8) = 0;
  *(undefined4 *)(*piVar1 + iVar3 + 0x24) = 0;
  *(undefined4 *)(*piVar1 + iVar3 + 0x34) = 0;
  *(undefined4 *)(*piVar1 + iVar3 + 0x44) = 0;
  *(undefined4 *)(*piVar1 + iVar3 + 0x5c) = 0;
  iVar3 = (int)DAT_0601929a;
  *(undefined4 *)(*piVar1 + iVar3) = 0;
  *(undefined4 *)(*piVar1 + iVar3 + 4) = 0;
  return;
}
