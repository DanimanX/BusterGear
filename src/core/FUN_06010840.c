/* ROM 0x06010840  FUN_06010840  size=0x5E */
// @func 0x06010840 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06010840(void)

{
  undefined1 uVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  
  puVar2 = PTR_DAT_060108a0;
  for (puVar4 = *(undefined1 **)PTR_DAT_060108a4; puVar3 = PTR_DAT_060108a8,
      puVar4 < *(undefined1 **)puVar2; puVar4 = puVar4 + 1) {
    *puVar4 = 0;
  }
  puVar5 = *(undefined1 **)PTR_PTR_060108b0;
  for (puVar4 = *(undefined1 **)PTR_DAT_060108ac; puVar2 = PTR_DAT_060108b4,
      puVar4 < *(undefined1 **)puVar3; puVar4 = puVar4 + 1) {
    uVar1 = *puVar5;
    puVar5 = puVar5 + 1;
    *puVar4 = uVar1;
  }
  for (puVar4 = *(undefined1 **)PTR_DAT_060108b8; puVar3 = PTR_DAT_060108bc,
      puVar4 < *(undefined1 **)puVar2; puVar4 = puVar4 + 1) {
    *puVar4 = 0;
  }
  puVar5 = *(undefined1 **)PTR_PTR_060108c4;
  for (puVar4 = *(undefined1 **)PTR_DAT_060108c0; puVar4 < *(undefined1 **)puVar3;
      puVar4 = puVar4 + 1) {
    uVar1 = *puVar5;
    puVar5 = puVar5 + 1;
    *puVar4 = uVar1;
  }
  return;
}
