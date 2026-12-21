/* ROM 0x06010B04  FUN_06010b04  size=0xC2 */
// @func 0x06010B04 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

uint FUN_06010b04(void)

{
  undefined4 *puVar1;
  char *pcVar2;
  int *piVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  uint in_sr;
  uint uVar7;
  
  uVar7 = in_sr & (int)DAT_06010c14 & 0xfff0fff | 0xf0;
  uVar5 = *DAT_06010c1c;
  uVar4 = (*(code *)PTR_FUN_06010c20)(0x41);
  puVar1 = DAT_06010c24;
  (*(code *)*DAT_06010c24)(0xffffffff,(int)DAT_06010c16);
  (*(code *)PTR_FUN_06010c2c)(0x41,PTR_LAB_06010c28);
  (*(code *)*puVar1)(0xfffffffd,0);
  uVar7 = uVar7 & (int)DAT_06010c14 & 0xfff0fff;
  *DAT_06010c18 = 1;
  do {
    uVar7 = uVar7 & 0xfffffffe;
  } while (*DAT_06010c18 != 0);
  (*(code *)PTR_FUN_06010c30)(0,0,0,0,0);
  piVar3 = (int *)(DAT_06010c38);
  pcVar2 = (char *)(DAT_06010c34);
  do {
    if (*pcVar2 == '\0') {
      iVar6 = 0;
    }
    else {
      iVar6 = DAT_06010c3c;
    }
    uVar7 = uVar7 & 0xfffffffe | (uint)(iVar6 == 0);
    *piVar3 = iVar6;
  } while (((byte)uVar7 & 1) == 1);
  uVar7 = uVar7 & (int)DAT_06010c14 & 0xfff0fff | 0xf0;
  (*(code *)*puVar1)(0xffffffff,2);
  (*(code *)PTR_FUN_06010c2c)(0x41,uVar4);
  (*(code *)*DAT_06010c40)(uVar5);
  return (in_sr >> 4 & 0xf) << 4 | uVar7 & (int)DAT_06010c14;
}
