/* ROM 0x06016524  FUN_06016524  size=0x36 */
// @func 0x06016524 DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 * FUN_06016524(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 1;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  FUN_06016566(param_1,1);
  param_1[0xd] = 0;
  FUN_0601655a(param_1,3);
  return param_1;
}
