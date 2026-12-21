/* ROM 0x06010710  FUN_06010710  size=0x100 */
// @func 0x06010710 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

/* WARNING: Switch with 1 destination removed at 0x060107f8 */

int FUN_06010710(void)

{
  byte bVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined *puVar5;
  undefined *puVar6;
  int *piVar7;
  byte *pbVar8;
  undefined1 *puVar9;
  int in_r0;
  undefined1 uVar11;
  int iVar10;
  int iVar12;
  uint uVar13;
  char cVar14;
  int iVar15;
  uint uVar16;
  int iVar17;
  char cStack_44;
  byte bStack_43;
  undefined1 uStack_42;
  char cStack_41;
  char cStack_40;
  undefined1 auStack_3c [12];
  undefined1 auStack_30 [8];
  uint local_28;
  int iStack_24;
  int local_20;
  
  puVar5 = PTR_FUN_0601082c;
  uVar4 = DAT_06010828;
  puVar2 = DAT_06010820;
  if (*DAT_0601081c < 0) {
    return in_r0;
  }
  *DAT_06010820 = DAT_06010824;
  (*(code *)puVar5)(puVar2 + 1,uVar4,0x34);
  uVar13 = 0;
  do {
    local_28 = 0;
    cVar14 = '\0';
    iVar15 = ((uVar13 & 0xffff) * 0x78 & 0xff) + DAT_06010830;
    uVar16 = (uVar13 & 0xffff) * 100 & 0xff;
    do {
      iStack_24 = (int)cVar14;
      *(byte *)((int)puVar2 + iStack_24 + uVar16 + 0x41) =
           *(char *)(iVar15 + 9) + (char)DAT_06010814 & 7U | (*(byte *)(iVar15 + 10) & 7) << 3 |
           *(char *)(iVar15 + 0xb) << 6;
      (*(code *)PTR_FUN_0601082c)((int)puVar2 + iStack_24 + uVar16 + 0x38,iVar15,4);
      (*(code *)PTR_FUN_0601082c)((int)puVar2 + iStack_24 + uVar16 + 0x3c,iVar15 + 4,5);
      puVar3 = DAT_06010820;
      cVar14 = cVar14 + '\n';
      local_28 = local_28 + 1;
      iVar15 = iVar15 + 0xc;
    } while (local_28 < 10);
    uVar13 = uVar13 + 1;
  } while (uVar13 < 2);
  iVar15 = (int)DAT_06010818;
  *(undefined1 *)((int)puVar2 + (int)DAT_06010816) = 0;
  uVar11 = FUN_060105b2(puVar3,iVar15);
  *(undefined1 *)((int)DAT_06010816 + (int)puVar2) = uVar11;
  piVar7 = DAT_06010fb0;
  puVar6 = PTR_s_HYPERDUEL_0_06010838;
  puVar5 = PTR_DAT_06010834;
  puVar2 = DAT_06010820;
  iVar15 = (int)DAT_06010818;
  iVar17 = *DAT_06010fa8;
  if (*(short *)(iVar17 * 4 + DAT_06010fac) == 0) {
    iVar10 = 1;
  }
  else {
    iVar10 = (**(code **)(*DAT_06010fb0 + 0xc))
                       (iVar17,iVar15,(char)((char)iVar17 * '\x18') + DAT_06010fb4);
    if (iVar10 == 0) {
      if (*(int *)((char)((char)iVar17 * '\x18') + DAT_06010fb8) == 0) {
        iVar10 = 4;
      }
      else {
        iVar10 = *DAT_06010fbc;
        bStack_43 = *(byte *)(iVar10 + 4) & 0xf;
        iVar12 = ((int)(uint)*(byte *)(iVar10 + 3) >> 4) * 10 +
                 ((int)(short)(ushort)*(byte *)(iVar10 + 3) & 0xfU);
        cStack_41 = (char)((int)(uint)*(byte *)(iVar10 + 2) >> 4) * '\n' +
                    (*(byte *)(iVar10 + 2) & 0xf);
        bVar1 = *(byte *)(iVar10 + 1);
        cStack_44 = (char)((int)(uint)*(byte *)(iVar10 + 6) >> 4) * (char)DAT_06010fa6 +
                    (*(byte *)(iVar10 + 6) & 0xf) * 'd' +
                    (char)((int)(uint)*(byte *)(iVar10 + 5) >> 4) * '\n' +
                    (*(byte *)(iVar10 + 5) & 0xf) + 'D';
        cStack_40 = (char)((int)(uint)bVar1 >> 4) * '\n' + (bVar1 & 0xf);
        uStack_42 = (undefined1)iVar12;
        (*(code *)PTR_FUN_06010fc0)(auStack_3c,puVar6,0xc,iVar12,(uint)bVar1);
        (*(code *)PTR_FUN_06010fc0)(auStack_30,puVar5,0xb);
        local_28 = local_28 & 0xffffff00;
        iStack_24 = (**(code **)(*piVar7 + 0x28))(&cStack_44);
        puVar9 = DAT_060110fc;
        pbVar8 = DAT_06010fc4;
        do {
        } while ((*DAT_06010fc4 & 1) == 1);
        *DAT_06010fc4 = 1;
        *puVar9 = 0x1a;
        do {
        } while ((*pbVar8 & 1) != 0);
        local_20 = iVar15;
        iVar10 = (**(code **)(*piVar7 + 0x10))(iVar17,auStack_3c,puVar2,0);
        puVar9 = DAT_060110fc;
        do {
        } while ((*pbVar8 & 1) == 1);
        *pbVar8 = 1;
        *puVar9 = 0x19;
        do {
        } while ((*pbVar8 & 1) != 0);
      }
    }
  }
  return iVar10;
}
