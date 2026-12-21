/* ROM 0x060172F6  FUN_060172f6  size=0xC0 */
// @func 0x060172F6 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_060172f6(undefined4 *param_1, uint *param_2)

{
  uint uVar1;
  byte bVar2;
  byte local_10 [8];
  undefined4 uStack_8;
  
  uVar1 = (*(code *)PTR_FUN_060173cc)(local_10);
  if (param_2 != (uint *)0x0) {
    *param_2 = uVar1;
  }
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = uStack_8;
  }
  if ((uVar1 & 0x20) != 0) {
    return 3;
  }
  bVar2 = local_10[0] & 0xf;
  if ((local_10[0] & 0xf) == 0) {
    return 2;
  }
  if ((bVar2 == 1) || (bVar2 == 2)) {
    return 0;
  }
  if (bVar2 != 3) {
    if (bVar2 == 4) {
      return 2;
    }
    if (bVar2 == 5) {
      return 1;
    }
    if (bVar2 == 6) {
      return 3;
    }
    if (bVar2 == 7) {
      return 4;
    }
    if (bVar2 != 8) {
      if ((bVar2 == 9) || (bVar2 != 10)) {
        return 5;
      }
      return 6;
    }
  }
  return 1;
}
