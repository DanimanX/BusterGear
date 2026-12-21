/* ROM 0x06010024  FUN_06010024  size=0x46E */
// @func 0x06010024 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06010024(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  int *piVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int *piVar7;
  int *piVar8;
  undefined2 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  undefined *puVar12;
  int iVar13;
  uint uVar14;
  byte bVar16;
  undefined2 uVar15;
  undefined4 uVar17;
  byte *pbVar18;
  
  puVar6 = DAT_0601014c;
  puVar5 = DAT_06010148;
  puVar4 = DAT_06010144;
  piVar3 = DAT_06010140;
  uVar15 = DAT_06010136;
  *DAT_06010140 = 1;
  *puVar4 = 1;
  *puVar5 = 0;
  *puVar6 = 1;
  piVar7 = (int *)(DAT_06010154);
  *DAT_06010150 = 0;
  *piVar7 = 0;
  puVar9 = DAT_0601015c;
  piVar8 = DAT_06010158;
  *DAT_06010158 = 0;
  *puVar9 = 0;
  puVar9[1] = 0;
  puVar9[3] = 0;
  puVar9[2] = 0;
  puVar9[4] = 0;
  puVar9[5] = 0;
  puVar9[6] = 0;
  *(undefined4 *)(puVar9 + 0x18) = 0;
  *(undefined4 *)(puVar9 + 0x1a) = 0;
  puVar9[0x17] = 0;
  uVar2 = DAT_0601013a;
  uVar1 = DAT_06010138;
  puVar9[7] = uVar15;
  puVar9[8] = uVar1;
  puVar9[9] = uVar2;
  puVar9[10] = DAT_0601013c;
  puVar9[0xf] = uVar15;
  puVar9[0x10] = uVar1;
  uVar15 = DAT_0601013c;
  puVar9[0x11] = uVar2;
  puVar9[0x12] = uVar15;
  *DAT_06010160 = 0xbf;
  puVar10 = DAT_06010164;
  *DAT_06010164 = 0xff;
  puVar11 = DAT_06010168;
  *DAT_06010168 = 0xff;
  uVar17 = DAT_06010178;
  puVar12 = PTR_FUN_06010174;
  *DAT_0601016c = 0xff;
  puVar10[3] = 0;
  puVar11[3] = 0;
  *DAT_06010170 = 0;
  (*(code *)puVar12)(uVar17,0,4);
  (*(code *)puVar12)(DAT_0601017c,0,4);
  (*(code *)puVar12)(DAT_06010180,0,4);
  (*(code *)puVar12)(DAT_06010184,0,4);
  iVar13 = DAT_06010194;
  puVar5 = DAT_0601018c;
  puVar4 = DAT_06010188;
  *DAT_06010188 = 0;
  *puVar5 = 0;
  puVar6 = DAT_06010190;
  puVar4[2] = 0;
  *puVar6 = 0;
  puVar4[4] = 0;
  puVar5[4] = 0;
  puVar6[3] = 0;
  (*(code *)puVar12)(iVar13,0,0x78);
  (*(code *)puVar12)(iVar13 + 0x78,0,0x78);
  (*(code *)PTR_FUN_060101a0)(DAT_0601019c,DAT_06010198);
  puVar12 = PTR_FUN_060101a4;
  iVar13 = (*(code *)PTR_FUN_060101a4)(0);
  if (iVar13 == 2) {
    *piVar7 = -1;
  }
  else {
    iVar13 = (*(code *)PTR_FUN_060101b0)(PTR_s_HYPERDUEL_0_060101ac,DAT_060101a8);
    if (iVar13 == 0) {
      *piVar7 = 1;
    }
    else {
      iVar13 = (*(code *)PTR_FUN_0601024c)((int)DAT_06010248);
      if (iVar13 == 0) {
        *piVar7 = 1;
      }
    }
  }
  iVar13 = (*(code *)puVar12)(1);
  if (iVar13 == 2) {
    *piVar8 = -1;
  }
  else {
    iVar13 = (*(code *)PTR_FUN_06010258)(PTR_s_HYPERDUEL_0_06010254,DAT_06010250);
    if (iVar13 == 0) {
      *piVar8 = 1;
    }
    else {
      iVar13 = (*(code *)PTR_FUN_0601024c)((int)DAT_06010248);
      if (iVar13 == 0) {
        *piVar8 = 1;
      }
    }
  }
  if ((*piVar7 == -1) || (*DAT_06010260 == -1)) {
    *DAT_0601025c = 0xffffffff;
    *piVar3 = -2;
  }
  else {
    if (*piVar7 == 1) {
      *DAT_0601025c = 0;
      uVar17 = 0;
    }
    else {
      if (*piVar8 != 1) {
        *DAT_0601025c = 0xffffffff;
        *piVar3 = -2;
        goto LAB_06010230;
      }
      *DAT_0601025c = 1;
      uVar17 = 1;
    }
    (*(code *)puVar12)(uVar17);
  }
LAB_06010230:
  FUN_060105f4();
  uVar14 = (*(code *)PTR_FUN_06010264)();
  if (((int)DAT_0601024a & uVar14) == 0) {
    bVar16 = *DAT_060102e0 | 4;
    pbVar18 = DAT_060102e0;
  }
  else {
    bVar16 = *DAT_06010268 & 0xfb;
    pbVar18 = DAT_06010268;
  }
  *pbVar18 = bVar16;
  iVar13 = (*(code *)PTR_FUN_060102ec)(DAT_060102e8,PTR_s_DEBUG_060102e4,5);
  if (iVar13 == 0) {
    *piVar3 = 0;
    *DAT_060102f0 = 0;
  }
  do {
    (*(code *)PTR_FUN_060102fc)();
    (*(code *)PTR_FUN_06010304)(DAT_06010300,(int)DAT_060102dc);
    if (*DAT_060102f0 != 0) {
      uVar17 = *DAT_06010308;
      iVar13 = (*(code *)PTR_FUN_0601030c)();
      if (iVar13 == 0) {
        puVar9[1] = 0;
        puVar9[3] = 0;
        puVar9[2] = 0;
        uVar15 = 1;
      }
      else if (iVar13 == 1) {
        puVar9[1] = 0;
        puVar9[3] = 1;
        puVar9[2] = 0;
        uVar15 = 2;
      }
      else {
        if (iVar13 != 2) goto LAB_0601031e;
        puVar9[1] = 0;
        puVar9[3] = 2;
        uVar15 = 0;
        puVar9[2] = 0;
      }
      puVar9[4] = uVar15;
    }
LAB_0601031e:
    *puVar9 = *DAT_06010354;
    if (*piVar3 == 0) {
      *puVar9 = (undefined2)(DAT_06010350);
    }
    if (*piVar3 + 2U < 0xc) {
                    /* WARNING: Could not recover jumptable at 0x0601034c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((int)&DAT_06010350 +
                (int)((short *)0x0601035Cu)[*piVar3 + 2U]))();
      return;
    }
  } while( true );
}
