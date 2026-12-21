/* ROM 0x06016B8C  FUN_06016b8c  size=0x4E */
// @func 0x06016B8C DECOMPILED
#include "ghidra_types.h"
#include "saturn_hw.h"
#include "kernel_syms.h"

u32 FUN_06016b8c(u32 *ctx, u32 a2, u32 a3)
{
    u32 mode = ctx[14];
    u32 *dst_ptr = (u32 *)ctx[4];
    u32 dst = *dst_ptr;

    if (mode == 0) {
        u32 phys = dst & 0x0FFFFFFFu;
        if ((phys >= 0x00200000u && phys < 0x00300000u) ||
            (phys >= 0x02000000u && phys < 0x05900000u)) {
            mode = 3;
        }
    } else if (mode == 4) {
        return 1;
    }

    {
        s8 off = (s8)((mode * 3u) << 2);
        code *fn = *(code **)((u8 *)0x0601AB3Cu + (int)off);
        return ((u32 (*)(u32 *, u32, u32))fn)(dst_ptr, dst, a3);
    }
}
