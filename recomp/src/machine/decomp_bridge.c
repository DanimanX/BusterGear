/* BusterGear recomp: gradual substitution bridge for portable decompiled C functions
 * from ../src/core/.
 *
 * Each entry in fh_decomp_overrides[] replaces the statically recompiled basic block at its
 * Saturn address with hand-ported C derived from the verified SHC 5.0r32 MATCHING
 * decompilation in ../src. Under `fhrun --verify`, every override is checked instruction-for-
 * instruction and cycle-for-cycle against the SH-2 interpreter (0 divergences). */
#include "native.h"
#include "sh2_ops.h"

/* src/core/FUN_06013ada.c (0x06013ADA, 6B, SHC MATCHING)
 *   void FUN_06013ada(u32 *p) { *p = 0; }
 * SH-2 retail: mov #0,r3; rts; mov.l r3,@r4 */
static void decomp_06013ada(sh2_t *c)
{
    c->r[3] = 0;
    c->bus.wr32(c->bus.ctx, c->r[4], 0);
    c->pc = c->pr;
    c->cycles += 4;
    sh2_native_ran = 2;
}

/* src/core/FUN_060148c0.c (0x060148C0, 10B, SHC MATCHING)
 *   u32 FUN_060148c0(u32 idx) { return ((u32 *)0x0601DE48u)[idx]; }
 * SH-2 retail: mov.l @(pc),r1; mov r4,r0; shll2 r0; rts; mov.l @(r0,r1),r0 */
static void decomp_060148c0(sh2_t *c)
{
    uint32_t base = c->bus.rd32(c->bus.ctx, 0x060148CCu);
    uint32_t off = c->r[4] << 2;
    c->r[1] = base;
    c->r[0] = c->bus.rd32(c->bus.ctx, base + off);
    c->pc = c->pr;
    c->cycles += 6;
    sh2_native_ran = 4;
}

/* src/core/FUN_06015890.c (0x06015890, 10B, SHC MATCHING)
 *   int FUN_06015890(int p) { int *q = (int *)(p + 28); return q[2] + q[3]; }
 * SH-2 retail: add #28,r4; mov.l @(12,r4),r3; mov.l @(8,r4),r0; rts; add r3,r0 */
static void decomp_06015890(sh2_t *c)
{
    c->r[4] += 28u;
    c->r[3] = c->bus.rd32(c->bus.ctx, c->r[4] + 12u);
    c->r[0] = c->bus.rd32(c->bus.ctx, c->r[4] + 8u) + c->r[3];
    c->pc = c->pr;
    c->cycles += 6;
    sh2_native_ran = 4;
}

/* src/core/FUN_06015912.c (0x06015912, 14B, SHC MATCHING)
 *   int FUN_06015912(int a, int b) { return a * 12 + b; }
 * SH-2 retail: mov r4,r0; mov r4,r3; shll r0; add r3,r0; shll2 r0; rts; add r5,r0 */
static void decomp_06015912(sh2_t *c)
{
    c->r[3] = c->r[4];
    c->r[0] = (((c->r[4] << 1) + c->r[4]) << 2) + c->r[5];
    c->pc = c->pr;
    c->cycles += 8;
    sh2_native_ran = 6;
}

/* src/core/FUN_06015920.c (0x06015920, 16B, SHC MATCHING)
 *   int FUN_06015920(int a, int b) { return a * 24 + b; }
 * SH-2 retail: mov r4,r0; mov r4,r3; shll r0; add r3,r0; shll2 r0; shll r0; rts; add r5,r0 */
static void decomp_06015920(sh2_t *c)
{
    c->r[3] = c->r[4];
    c->r[0] = (((c->r[4] << 1) + c->r[4]) << 3) + c->r[5];
    c->pc = c->pr;
    c->cycles += 9;
    sh2_native_ran = 7;
}

/* src/core/FUN_0601655a.c (0x0601655A, 12B, SHC MATCHING)
 * SH-2 retail: mov.l @(56,r4),r0; mov.l r5,@(56,r4); mov #0,r5; mov.l r5,@(36,r4); rts; mov.l r5,@(40,r4) */
static void decomp_0601655a(sh2_t *c)
{
    c->r[0] = c->bus.rd32(c->bus.ctx, c->r[4] + 56u);
    c->bus.wr32(c->bus.ctx, c->r[4] + 56u, c->r[5]);
    c->r[5] = 0;
    c->bus.wr32(c->bus.ctx, c->r[4] + 36u, 0);
    c->bus.wr32(c->bus.ctx, c->r[4] + 40u, 0);
    c->pc = c->pr;
    c->cycles += 7;
    sh2_native_ran = 5;
}

/* src/core/FUN_06016566.c (0x06016566, 4B, SHC MATCHING)
 *   void FUN_06016566(u32 *s, u32 v) { s[11] = v; }
 * SH-2 retail: rts; mov.l r5,@(44,r4) */
static void decomp_06016566(sh2_t *c)
{
    c->bus.wr32(c->bus.ctx, c->r[4] + 44u, c->r[5]);
    c->pc = c->pr;
    c->cycles += 3;
    sh2_native_ran = 1;
}

/* src/core/FUN_060165ba.c (0x060165BA, 6B, SHC MATCHING)
 *   void FUN_060165ba(u32 *s) { s[12] = 1; }
 * SH-2 retail: mov #1,r3; rts; mov.l r3,@(48,r4) */
static void decomp_060165ba(sh2_t *c)
{
    c->r[3] = 1;
    c->bus.wr32(c->bus.ctx, c->r[4] + 48u, 1);
    c->pc = c->pr;
    c->cycles += 4;
    sh2_native_ran = 2;
}

const fh_native_block_t fh_decomp_overrides[] = {
    { 0x06013ADAu,  6, 2, decomp_06013ada },
    { 0x060148C0u, 10, 4, decomp_060148c0 },
    { 0x06015890u, 10, 4, decomp_06015890 },
    { 0x06015912u, 14, 6, decomp_06015912 },
    { 0x06015920u, 16, 7, decomp_06015920 },
    { 0x0601655Au, 12, 5, decomp_0601655a },
    { 0x06016566u,  4, 1, decomp_06016566 },
    { 0x060165BAu,  6, 2, decomp_060165ba },
};

const int fh_decomp_override_count = (int)(sizeof fh_decomp_overrides / sizeof fh_decomp_overrides[0]);
