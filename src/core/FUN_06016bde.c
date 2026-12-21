/* ROM 0x06016BDE  FUN_06016bde  size=0xC2 */
// @func 0x06016BDE DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06016bde(int param_1)

{
  uint uVar1;
  int iVar2;
  uint *puVar3;
  undefined *puVar4;
  int *piVar5;
  
  piVar5 = *(int **)(param_1 + 0x78);
  puVar3 = *(uint **)(param_1 + 0x7c);
  if (*(int *)(param_1 + 0xa4) == 4) {
    uVar1 = (**(code **)(param_1 + 0x94))(*(undefined4 *)(param_1 + 0x90),piVar5[3]);
    if ((int)uVar1 < 0) {
      piVar5[2] = uVar1;
      return 0;
    }
    piVar5[3] = uVar1;
    puVar3[3] = uVar1;
    uVar1 = uVar1 * *(int *)(param_1 + 0x98);
    piVar5[2] = uVar1;
    puVar3[2] = uVar1;
    *(uint *)(param_1 + 0x8c) = uVar1;
  }
  else {
    if ((*(int *)(param_1 + 0x8c) == 0) &&
       (iVar2 = (*(code *)PTR_FUN_06016d50)(piVar5,param_1 + 0xc), iVar2 == 0)) {
      return 0;
    }
    iVar2 = *(int *)(param_1 + 0xa4);
    uVar1 = puVar3[2];
    if ((iVar2 == 0) &&
       (((puVar4 = (undefined *)(DAT_06016d38 & *puVar3), PTR_DAT_06016d3c <= puVar4 &&
         (puVar4 < (undefined *)(DAT_06016d40))) || (((undefined *)(DAT_06016d44) <= puVar4 && (puVar4 < (undefined *)(DAT_06016d48))))))) {
      iVar2 = 3;
    }
    (**(code **)(PTR_PTR_06016d54 + (char)((char)iVar2 * '\f')))
              (*puVar3,puVar3[1],piVar5[1] * *(int *)(param_1 + 0x8c) + *piVar5,piVar5[1],uVar1);
    *(uint *)(param_1 + 0x8c) = *(int *)(param_1 + 0x8c) + uVar1;
  }
  return 1;
}
