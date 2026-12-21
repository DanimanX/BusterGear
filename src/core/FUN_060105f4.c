/* ROM 0x060105F4  FUN_060105f4  size=0xF8 */
// @func 0x060105F4 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060105f4(void)

{
  byte bVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  char cVar6;
  uint uVar7;
  uint local_28;
  
  if ((((-1 < *DAT_060106f0) &&
       (iVar3 = (*(code *)PTR_FUN_060106fc)(PTR_s_HYPERDUEL_0_060106f8,DAT_060106f4),
       piVar2 = DAT_060106f4, iVar3 == 0)) && (*DAT_060106f4 == DAT_06010700)) &&
     (iVar3 = FUN_060105b2(DAT_060106f4,(int)DAT_060106ec), iVar3 == 0)) {
    (*(code *)PTR_FUN_06010708)(DAT_06010704,piVar2 + 1,0x34);
    uVar5 = 0;
    do {
      local_28 = 0;
      cVar6 = '\0';
      iVar3 = ((uVar5 & 0xffff) * 0x78 & 0xff) + DAT_0601070c;
      uVar7 = (uVar5 & 0xffff) * 100 & 0xff;
      do {
        iVar4 = (int)cVar6;
        bVar1 = *(byte *)((int)piVar2 + iVar4 + uVar7 + 0x41);
        *(byte *)(iVar3 + 9) = (bVar1 & 7) + 1;
        *(byte *)(iVar3 + 10) = (byte)((int)(uint)bVar1 >> 3) & 7;
        *(char *)(iVar3 + 0xb) = (char)((int)(uint)bVar1 >> 6);
        (*(code *)PTR_FUN_06010708)(iVar3,(int)piVar2 + iVar4 + uVar7 + 0x38,4);
        (*(code *)PTR_FUN_06010708)(iVar3 + 4,(int)piVar2 + iVar4 + uVar7 + 0x3c,5);
        iVar3 = iVar3 + 0xc;
        local_28 = local_28 + 1;
        cVar6 = cVar6 + '\n';
      } while (local_28 < 10);
      uVar5 = uVar5 + 1;
    } while (uVar5 < 2);
  }
  return;
}
