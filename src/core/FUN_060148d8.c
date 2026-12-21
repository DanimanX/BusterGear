/* ROM 0x060148D8  FUN_060148d8  size=0x18A */
// @func 0x060148D8 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_060148d8(u32 param_1, u32 param_2, undefined4 param_3, int param_4, u32 param_5)

{
  char cVar1;
  undefined4 *puVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  char *pcVar5;
  byte *pbVar6;
  ushort *puVar7;
  int *piVar8;
  int *piVar9;
  int iVar10;
  int *piVar11;
  undefined1 uVar12;
  undefined1 *puVar13;
  uint in_sr;
  int iVar14;
  
  puVar2 = DAT_06014994;
  puVar13 = DAT_06014990;
  *DAT_0601498c = 0;
  *puVar13 = 0;
  *puVar2 = 0;
  puVar13 = DAT_06014998;
  *DAT_06014998 = 0;
  puVar13[1] = 0;
  puVar4 = DAT_060149a0;
  puVar3 = DAT_0601499c;
  uVar12 = (undefined1)DAT_06014986;
  puVar13[2] = uVar12;
  *puVar3 = 0;
  *puVar4 = 0;
  pcVar5 = (char *)(DAT_060149a8);
  *DAT_060149a4 = 0;
  puVar3[4] = 0;
  *pcVar5 = param_1;
  puVar3 = DAT_060149ac;
  cVar1 = *pcVar5;
  if (cVar1 == '\0') {
    *puVar13 = 1;
    puVar13[1] = 0;
    *puVar3 = 0;
    (*(code *)PTR_FUN_060149b4)(0x47,PTR_LAB_060149b0,param_3,param_4,in_sr >> 4 & 0xf);
    (*(code *)*DAT_060149b8)((int)DAT_0601498a,0);
    *DAT_060149bc = 0;
    FUN_0601539e();
    return;
  }
  if (cVar1 == '\x01') {
    *puVar13 = 0;
    puVar13[1] = 8;
  }
  else if (cVar1 == '\x02') {
    *puVar13 = 1;
    puVar3 = DAT_06014acc;
    puVar13[1] = 8;
    *puVar3 = 0;
  }
  puVar3 = DAT_06014ad8;
  puVar7 = DAT_06014ad4;
  pbVar6 = DAT_06014ad0;
  *DAT_06014ad0 = (byte)param_3;
  *puVar7 = param_2;
  piVar8 = (int *)(DAT_06014adc);
  *puVar3 = param_5;
  *piVar8 = param_4;
  *DAT_06014ae0 = 0;
  if (0xf < *pbVar6) {
    puVar13[1] = puVar13[1] | 0x50;
  }
  piVar9 = (int *)(DAT_06014aec);
  iVar14 = DAT_06014ae4;
  *DAT_06014ae8 = DAT_06014ae4;
  piVar11 = (int *)(DAT_06014af4);
  iVar10 = DAT_06014af0;
  *piVar9 = iVar14 + 7;
  *piVar11 = iVar10;
  piVar9 = DAT_06014af8;
  puVar13 = (undefined1 *)(iVar10 + 4);
  *DAT_06014af8 = (int)puVar13;
  *puVar13 = uVar12;
  *(undefined1 *)(*piVar9 + 1) = 0;
  *(undefined1 *)(*piVar9 + 2) = uVar12;
  *(undefined1 *)(*piVar9 + 3) = 0;
  *DAT_06014afc = *piVar8;
  piVar9 = (int *)(DAT_06014b04);
  iVar14 = (*pbVar6 + 2) * (uint)*DAT_06014ad4;
  *DAT_06014b00 = *piVar8 + iVar14;
  puVar13 = DAT_06014b08;
  *piVar9 = iVar14 * 2 + *piVar8;
  *puVar13 = 0;
  FUN_0601534a();
  (*(code *)PTR_FUN_06014b10)(0x47,PTR_LAB_06014b0c);
  (*(code *)*DAT_06014b14)((int)DAT_06014aca,0);
  *DAT_06014b18 = 0;
  FUN_0601539e();
  return;
}
