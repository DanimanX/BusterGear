/* ROM 0x06013944  FUN_06013944  size=0x40 */
// @func 0x06013944 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06013944(void)

{
  int *piVar1;
  undefined *puVar2;
  int iVar3;
  
  puVar2 = PTR_LAB_060139a0;
  piVar1 = DAT_06013994;
  iVar3 = *DAT_06013994;
  *(undefined **)(iVar3 + 4) = PTR_LAB_0601399c;
  *(undefined **)(iVar3 + 8) = puVar2;
  puVar2 = PTR_LAB_060139a8;
  *(undefined **)(iVar3 + 0xc) = PTR_LAB_060139a4;
  *(undefined **)(iVar3 + 0x10) = puVar2;
  puVar2 = PTR_LAB_060139b0;
  iVar3 = *piVar1;
  *(undefined **)(iVar3 + 0x14) = PTR_LAB_060139ac;
  *(undefined **)(iVar3 + 0x18) = puVar2;
  puVar2 = PTR_FUN_060139b8;
  *(undefined **)(iVar3 + 0x1c) = PTR_FUN_060139b4;
  *(undefined **)(iVar3 + 0x20) = puVar2;
  puVar2 = PTR_LAB_060139c0;
  iVar3 = *piVar1;
  *(undefined **)(iVar3 + 0x24) = PTR_LAB_060139bc;
  *(undefined **)(iVar3 + 0x28) = puVar2;
  puVar2 = PTR_FUN_060139c8;
  *(undefined **)(iVar3 + 0x2c) = PTR_FUN_060139c4;
  *(undefined **)(iVar3 + 0x30) = puVar2;
  return;
}
