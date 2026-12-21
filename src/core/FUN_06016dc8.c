/* ROM 0x06016DC8  FUN_06016dc8  size=0x8A */
// @func 0x06016DC8 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06016dc8(undefined4 param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  piVar1 = DAT_06016ee0;
  *(uint *)(*DAT_06016ee0 + (int)DAT_06016ed6) =
       *(uint *)(*DAT_06016ee0 + (int)DAT_06016ed6) & 0xfffffffe;
  iVar2 = (*(code *)PTR_FUN_06016ee4)(*piVar1 + (int)DAT_06016ed8,param_1);
  if (iVar2 == 0) {
    iVar3 = *piVar1;
    *(uint *)(iVar3 + DAT_06016ed6) = *(uint *)(iVar3 + DAT_06016ed6) | 1;
  }
  if (iVar2 == -0x10) {
    return 0xffffffe7;
  }
  if (iVar2 == -0xf) {
    return 0xfffffffd;
  }
  if (iVar2 == -0xe) {
    return 0xfffffffe;
  }
  if (iVar2 == -0xd) {
    return 0xffffffe9;
  }
  if (iVar2 == 0) {
    return 0;
  }
  return 0xffffffff;
}
