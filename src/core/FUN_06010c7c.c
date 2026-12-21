/* ROM 0x06010C7C  FUN_06010c7c  size=0x56 */
// @func 0x06010C7C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

void FUN_06010c7c(undefined4 param_1, undefined4 param_2)

{
  byte *pbVar1;
  
  pbVar1 = DAT_06010df4;
  do {
  } while ((*DAT_06010df4 & 1) == 1);
  *DAT_06010df4 = 1;
  *DAT_06010df8 = 0x1a;
  do {
  } while ((*pbVar1 & 1) != 0);
  (*(code *)*DAT_06010dfc)(param_1,param_2,DAT_06010e00);
  do {
  } while ((*pbVar1 & 1) == 1);
  *pbVar1 = 1;
  *DAT_06010df8 = 0x19;
  do {
  } while ((*pbVar1 & 1) != 0);
  *DAT_06010e04 = 0;
  return;
}
