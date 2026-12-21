/* ROM 0x06017DDE  FUN_06017dde  size=0x74 */
// @func 0x06017DDE DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

undefined4 FUN_06017dde(int param_1)

{
  int iVar1;
  
  if ((param_1 < 0) || (0x17 < param_1)) {
    return 0xfffffffa;
  }
  if (*(char *)(param_1 + *DAT_06017f18) != '\x01') {
    return 0xfffffff9;
  }
  FUN_06018186(param_1,0,0xffffffff);
  FUN_060187ea(PTR_DAT_06017f1c);
  while( true ) {
    iVar1 = FUN_06018628();
    if (iVar1 == 3) {
      return 0xfffffff4;
    }
    if (iVar1 == 2) break;
    iVar1 = FUN_060181f6(param_1);
    if (iVar1 == 1) {
      FUN_060187ea(0);
      *(undefined1 *)(param_1 + *DAT_06017f18) = 0;
      return 0;
    }
  }
  return 0xfffffff0;
}
