// Hand-written game functions 0x311680 to 0x317470 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x311680 ComputeMassProperties
//   0x311EC8 ComputeInertiaTensor
//   0x312048 CloseStream
//   0x3120A0 CreateSemaphore
//   0x3120E8 CreateStreamThread
//   0x3121C8 StartWithArg
//   0x312208 RunJobAndSignal
//   0x312268 getreent
//   0x312278 memchr
//   0x312364 memcmp
//   0x3123F8 memmove
//   0x3124F4 memset
//   0x3125AC strcat
//   0x3126DC strchr
//   0x31287C strcmp
//   0x3129C8 strcpy
//   0x312AE0 strlen
//   0x312C28 strncat
//   0x312DE0 strncmp
//   0x312FA8 strncpy
//   0x313170 fclose
//   0x313228 fflush
//   0x313338 FileNo313338
//   0x313390 InitFile313390
//   0x3133F8 sinit
//   0x313498 Call313A38WithHandler
//   0x3134B8 Call313498WithReent
//   0x3134E0 CopyBytes3134E0
//   0x313510 fread
//   0x313628 _fseek_r
//   0x313A38 _fwalk
//   0x313AD0 fwrite
//   0x313B58 smakebuf
//   0x313C28 Printf
//   0x313C98 fflushWrapper
//   0x313CB8 __srefill
//   0x313E20 ReadByte
//   0x313E68 snprintf
//   0x313F10 sprintf
//   0x313F90 ReturnFalse313F90
//   0x313F98 sscanf
//   0x314030 StreamRead
//   0x314098 StreamWrite
//   0x314118 StreamSeek
//   0x314180 ForwardField54WithId
//   0x3141A0 svfscanf
//   0x314CB0 __sccl
//   0x314DA0 VsprintfTo
//   0x314E00 sprintfWide
//   0x314EA8 Abort
//   0x314EB8 atexit
//   0x314F58 Call316FB8WithZero
//   0x314F78 ParseDecimal
//   0x314FA0 WithMallocLock31E1F0
//   0x315008 CallWithReent315030
//   0x315030 _findenv_r
//   0x315168 WithMallocLock31E2B0
//   0x3151C8 Malloc
//   0x315218 Free
//   0x315260 _mbtowc_r
//   0x3155B0 MallocLock
//   0x315610 ReleaseRecursiveLock
//   0x315650 qsort
//   0x316030 rand
//   0x316060 WithMallocLock31DC70
//   0x3160C0 strtod_r
//   0x316FB8 Call3160C0WithReent
//   0x316FF0 _strtoul_r
//   0x317200 ReentWrapper316FF0
//   0x317238 index
//   0x317258 strcasecmp
//   0x3172D8 strlwr
//   0x317358 strncasecmp
//   0x317420 strrchr
//   0x317470 strstr

// ===== 0x311680 ComputeMassProperties (was 00311680_ComputeMassProperties.cpp) =====
// 0x311680 ComputeMassProperties (poly, moment1, moment2, products): for each face of poly (+0x1E count, +0xC normals,
// +0x10 u16 edge starts, +0x14 12-byte edges with vertex indices at +4 / +6, +4 vertices): its dominant axis C (0x2B47D0)
// and A = (1 << C) & 3, B = (1 << A) & 3; the projection integrals over its edges; each scaled through double (0x1F8150,
// 0x1F76C8, 0x1F7E60) by 0.5 and the constants at 0x6B1188..0x6B11C8; then sums the volume and the first, second and
// product moments into the three vectors (zeroed first), which end scaled by 0.5, gp-0x7C90 and 0.5. Returns the
// volume in f0 and v0 = moment1 + 4A of the last face (0 with no faces)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00311680 {
PS2X_DECOMP(0x311680, ComputeMassProperties, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t poly = arg(ctx, 0), moment1 = arg(ctx, 1), moment2 = arg(ctx, 2), products = arg(ctx, 3);
    const uint32_t gp = reg(ctx, 28);
    float *const f = ctx->f;
    float saved[12]; // f20-f31 are callee-saved
    for (int k = 0; k < 12; ++k)
        saved[k] = f[20 + k];
    const Frame frame(ctx, 0x120);
    f[0] = 0.0f;
    float volume = 0.0f, p1 = 0.0f, pAAB = 0.0f;
    g.stf(products + 8, 0.0f);
    g.stf(products + 4, 0.0f);
    g.stf(products + 0, 0.0f);
    g.stf(moment2 + 8, 0.0f);
    g.stf(moment2 + 4, 0.0f);
    g.stf(moment2 + 0, 0.0f);
    uint32_t result = g.ld16(poly + 0x1E), i = 0;
    g.stf(moment1 + 8, 0.0f);
    g.stf(moment1 + 4, 0.0f);
    g.stf(moment1 + 0, 0.0f);
    bool more = result != 0;
    while (more)
    {
        // the face: its normal (+0xC, 12 bytes each) and its run of edges (+0x10 starts, +0x14 entries of 12 bytes)
        const uint32_t idx = g.ld32(poly + 0x10) + 2 * i;
        const uint32_t start = g.ld16(idx);
        const uint32_t normal = g.ld32(poly + 0xC) + 12 * i;
        ++i;
        const uint32_t list = g.ld32(poly + 0x14);
        const uint32_t entry = start * 12 + list;
        const uint32_t verts = g.ld32(poly + 4);
        const uint32_t edges = g.ld16(idx + 2) - start;
        const uint32_t first = g.ld16(entry + 4) * 12 + verts;
        f[21] = 0.0f;
        f[24] = f[21];
        f[1] = g.ldf(normal + 0x0);
        f[4] = g.ldf(normal + 0x4);
        f[25] = f[24];
        f[5] = g.ldf(normal + 0x8);
        f[30] = f[21];
        f[28] = f[21];
        f[27] = f[21];
        f[31] = f[21];
        f[2] = g.ldf(first + 0x0);
        f[26] = f[24];
        f[3] = g.ldf(first + 0x4);
        f[29] = f[24];
        p1 = f[25];
        f[1] = mul_s(f[1], f[2]);
        f[4] = mul_s(f[4], f[3]);
        f[0] = g.ldf(first + 0x8);
        f[1] = add_s(f[1], f[4]);
        f[5] = mul_s(f[5], f[0]);
        f[1] = add_s(f[1], f[5]);
        f[20] = neg_s(f[1]);
        // f20 = -(normal . first vertex): the plane distance
        setReg(ctx, 4, normal);
        setReg(ctx, 5, entry);
        setReg(ctx, 6, idx);
        setReg(ctx, 7, start);
        setReg(ctx, 8, list);
        setReg(ctx, 9, verts);
        const uint32_t axisC = jal(rdram, ctx, runtime, 0x2B47D0u); // the normal's dominant axis
        const uint32_t axisA = (1u << (axisC & 31)) & 3, axisB = (1u << (axisA & 31)) & 3;
        const uint32_t a4 = axisA << 2, b4 = axisB << 2, c4 = axisC << 2;
        setReg(ctx, 8, 0);
        if (edges != 0)
        {
            const uint32_t list2 = g.ld32(poly + 0x14);
            const uint32_t idx2 = g.ld32(poly + 0x10) + 2 * (i - 1);
            const uint32_t verts2 = g.ld32(poly + 4);
            uint32_t e = g.ld16(idx2) * 12 + list2 + 6;
            f[23] = 3.0f;
            f[22] = 4.0f;
            uint32_t n = 0, bB = 0, aB = 0;
            do // the edge integrals projected on the (A, B) plane
            {
                const uint32_t vB = g.ld16(e) * 12 + verts2;
                const uint32_t vA = g.ld16(e - 2) * 12 + verts2;
                ++n;
                e += 12;
                bB = b4 + vB;
                aB = b4 + vA;
                const uint32_t bA = a4 + vB, aA = a4 + vA;
                f[0] = g.ldf(bB);
                f[2] = g.ldf(bA);
                f[9] = g.ldf(aB);
                f[3] = mul_s(f[0], f[0]);
                f[11] = mul_s(f[2], f[2]);
                f[14] = g.ldf(aA);
                f[1] = add_s(f[2], f[2]);
                f[5] = mul_s(f[9], f[23]);
                f[10] = mul_s(f[11], f[23]);
                f[1] = mul_s(f[1], f[14]);
                f[4] = mul_s(f[9], f[9]);
                f[7] = mul_s(f[3], f[0]);
                f[19] = add_s(f[2], f[14]);
                f[12] = add_s(f[3], f[3]);
                f[16] = add_s(f[0], f[9]);
                f[6] = mul_s(f[14], f[14]);
                f[15] = add_s(f[11], f[1]);
                f[3] = mul_s(f[3], f[5]);
                f[10] = add_s(f[10], f[1]);
                f[18] = mul_s(f[2], f[19]);
                f[16] = mul_s(f[0], f[16]);
                f[12] = mul_s(f[12], f[9]);
                f[8] = mul_s(f[4], f[23]);
                f[5] = mul_s(f[7], f[22]);
                f[1] = add_s(f[0], f[0]);
                f[13] = mul_s(f[6], f[23]);
                f[18] = add_s(f[18], f[6]);
                f[16] = add_s(f[16], f[4]);
                f[10] = add_s(f[10], f[6]);
                f[1] = mul_s(f[1], f[4]);
                f[8] = mul_s(f[0], f[8]);
                f[5] = add_s(f[5], f[3]);
                f[7] = add_s(f[7], f[12]);
                f[4] = mul_s(f[4], f[9]);
                f[15] = add_s(f[15], f[13]);
                f[6] = mul_s(f[6], f[14]);
                f[11] = mul_s(f[11], f[2]);
                f[5] = add_s(f[5], f[1]);
                f[7] = add_s(f[7], f[8]);
                f[3] = mul_s(f[4], f[22]);
                f[12] = mul_s(f[2], f[18]);
                f[13] = mul_s(f[0], f[16]);
                f[1] = mul_s(f[2], f[15]);
                f[11] = mul_s(f[11], f[22]);
                f[17] = mul_s(f[6], f[22]);
                f[8] = mul_s(f[14], f[10]);
                f[12] = add_s(f[12], f[6]);
                f[13] = add_s(f[13], f[4]);
                f[7] = add_s(f[7], f[3]);
                f[8] = add_s(f[8], f[11]);
                f[5] = add_s(f[5], f[4]);
                f[1] = add_s(f[1], f[17]);
                f[3] = mul_s(f[2], f[12]);
                f[11] = mul_s(f[0], f[13]);
                f[8] = mul_s(f[0], f[8]);
                f[1] = mul_s(f[9], f[1]);
                f[5] = mul_s(f[2], f[5]);
                f[10] = mul_s(f[0], f[10]);
                f[7] = mul_s(f[14], f[7]);
                f[6] = mul_s(f[6], f[14]);
                f[0] = sub_s(f[0], f[9]);
                f[15] = mul_s(f[9], f[15]);
                f[4] = mul_s(f[4], f[9]);
                f[2] = sub_s(f[2], f[14]);
                f[8] = add_s(f[8], f[1]);
                f[3] = add_s(f[3], f[6]);
                f[1] = p1;
                f[5] = add_s(f[5], f[7]);
                f[19] = mul_s(f[0], f[19]);
                f[10] = add_s(f[10], f[15]);
                f[11] = add_s(f[11], f[4]);
                f[8] = mul_s(f[0], f[8]);
                f[5] = mul_s(f[2], f[5]);
                f[18] = mul_s(f[0], f[18]);
                f[12] = mul_s(f[0], f[12]);
                f[3] = mul_s(f[0], f[3]);
                f[16] = mul_s(f[2], f[16]);
                f[13] = mul_s(f[2], f[13]);
                f[2] = mul_s(f[2], f[11]);
                f[0] = mul_s(f[0], f[10]);
                f[1] = add_s(f[1], f[19]);
                f[25] = add_s(f[25], f[18]);
                f[26] = add_s(f[26], f[12]);
                p1 = f[1];
                f[27] = add_s(f[27], f[3]);
                f[29] = add_s(f[29], f[16]);
                f[31] = add_s(f[31], f[13]);
                f[30] = add_s(f[30], f[2]);
                f[24] = add_s(f[24], f[0]);
                f[28] = add_s(f[28], f[8]);
                f[21] = add_s(f[21], f[5]);
            } while (n < edges);
            setReg(ctx, 4, bB);
            setReg(ctx, 5, aB);
            setReg(ctx, 6, 0);
            setReg(ctx, 7, e);
            setReg(ctx, 8, edges);
            setReg(ctx, 9, b4);
            setReg(ctx, 10, verts2);
            setReg(ctx, 11, a4);
        }
        // each sum goes through double: (double)x * k back to float (0.5, then the constants at 0x6B1188..)
        auto scale = [&](float x, uint64_t k) {
            f[12] = x;
            jal(rdram, ctx, runtime, 0x1F8150u);
            setReg64(ctx, 4, reg64(ctx, 2));
            setReg64(ctx, 5, k);
            jal(rdram, ctx, runtime, 0x1F76C8u);
            setReg64(ctx, 4, reg64(ctx, 2));
            jal(rdram, ctx, runtime, 0x1F7E60u);
            return f[0];
        };
        p1 = scale(p1, 0x3FE0000000000000ull);
        f[25] = scale(f[25], g.ld64(0x6B1188u));
        f[26] = scale(f[26], g.ld64(0x6B1190u));
        f[27] = scale(f[27], g.ld64(0x6B1198u));
        f[29] = scale(f[29], g.ld64(0x6B11A0u));
        f[31] = scale(f[31], g.ld64(0x6B11A8u));
        f[30] = scale(f[30], g.ld64(0x6B11B0u));
        f[24] = scale(f[24], g.ld64(0x6B11B8u));
        f[28] = scale(f[28], g.ld64(0x6B11C0u));
        scale(f[21], g.ld64(0x6B11C8u));
        // the face integrals, then this face's share of volume and the three moments
        f[3] = g.ldf(normal + a4);
        f[21] = f[0]; // the last scaled sum
        f[8] = g.ldf(normal + b4);
        f[12] = add_s(f[3], f[3]);
        f[7] = mul_s(f[3], f[3]);
        f[1] = 3.0f;
        f[15] = mul_s(f[8], f[8]);
        f[12] = mul_s(f[12], f[8]);
        f[14] = mul_s(f[7], f[26]);
        f[6] = mul_s(f[8], f[1]);
        f[5] = 3.0f;
        f[0] = mul_s(f[12], f[24]);
        f[1] = g.ldf(normal + c4);
        f[4] = mul_s(f[7], f[3]);
        f[17] = g.ldf(normal);
        f[2] = mul_s(f[15], f[5]);
        f[14] = add_s(f[14], f[0]);
        f[0] = 1.0f;
        f[6] = mul_s(f[7], f[6]);
        f[2] = mul_s(f[3], f[2]);
        f[1] = div_s(f[0], f[1]);
        f[6] = mul_s(f[6], f[28]);
        f[4] = mul_s(f[4], f[27]);
        f[2] = mul_s(f[2], f[21]);
        f[9] = mul_s(f[8], f[29]);
        f[4] = add_s(f[4], f[6]);
        f[0] = mul_s(f[1], f[28]);
        f[11] = mul_s(f[3], f[25]);
        f[4] = add_s(f[4], f[2]);
        pAAB = f[0];
        f[10] = mul_s(f[8], f[24]);
        f[0] = mul_s(f[15], f[31]);
        f[2] = p1;
        f[5] = mul_s(f[3], f[26]);
        f[11] = add_s(f[11], f[9]);
        f[16] = mul_s(f[20], f[2]);
        f[14] = add_s(f[14], f[0]);
        f[2] = 3.0f;
        f[5] = add_s(f[5], f[10]);
        f[0] = mul_s(f[15], f[8]);
        f[9] = mul_s(f[14], f[2]);
        f[10] = mul_s(f[11], f[2]);
        f[12] = mul_s(f[12], f[28]);
        f[2] = mul_s(f[20], f[25]);
        f[7] = mul_s(f[7], f[27]);
        f[5] = add_s(f[5], f[5]);
        f[13] = mul_s(f[1], f[1]);
        f[0] = mul_s(f[0], f[30]);
        f[6] = add_s(f[11], f[11]);
        f[7] = add_s(f[7], f[12]);
        f[5] = add_s(f[5], f[2]);
        f[15] = mul_s(f[15], f[21]);
        f[8] = mul_s(f[8], f[30]);
        f[3] = mul_s(f[3], f[21]);
        f[12] = mul_s(f[13], f[1]);
        f[4] = add_s(f[4], f[0]);
        f[10] = add_s(f[10], f[16]);
        f[6] = add_s(f[6], f[16]);
        f[9] = mul_s(f[20], f[9]);
        f[2] = mul_s(f[20], f[20]);
        f[22] = mul_s(f[1], f[26]);
        f[5] = mul_s(f[20], f[5]);
        f[0] = mul_s(f[20], f[31]);
        f[18] = mul_s(f[1], f[25]);
        f[19] = mul_s(f[1], f[29]);
        f[23] = mul_s(f[1], f[31]);
        f[24] = mul_s(f[1], f[27]);
        f[26] = mul_s(f[1], f[30]);
        f[3] = add_s(f[3], f[8]);
        f[7] = add_s(f[7], f[15]);
        f[2] = mul_s(f[2], f[10]);
        f[1] = mul_s(f[12], f[1]);
        f[4] = add_s(f[4], f[9]);
        f[6] = mul_s(f[20], f[6]);
        f[3] = add_s(f[3], f[0]);
        f[13] = neg_s(f[13]);
        f[7] = add_s(f[7], f[5]);
        f[4] = add_s(f[4], f[2]);
        f[14] = add_s(f[14], f[6]);
        f[1] = neg_s(f[1]);
        f[11] = add_s(f[11], f[16]);
        f[5] = mul_s(f[12], f[7]);
        f[2] = mul_s(f[13], f[3]);
        f[12] = mul_s(f[12], f[14]);
        f[3] = mul_s(f[1], f[4]);
        f[0] = mul_s(f[13], f[11]);
        if (axisA == 0)
            f[0] = mul_s(f[17], f[18]);
        else if (axisB != 0)
            f[0] = mul_s(f[17], f[0]);
        else
            f[0] = mul_s(f[17], f[19]);
        f[1] = volume;
        f[1] = add_s(f[1], f[0]);
        volume = f[1];
        f[0] = g.ldf(normal + a4);
        f[1] = g.ldf(moment1 + a4);
        f[0] = mul_s(f[0], f[22]);
        f[1] = add_s(f[1], f[0]);
        more = i < g.ld16(poly + 0x1E); // read before the first store, as the game does
        g.stf(moment1 + a4, f[1]);
        f[0] = g.ldf(normal + b4);
        f[1] = g.ldf(moment1 + b4);
        f[0] = mul_s(f[0], f[23]);
        f[1] = add_s(f[1], f[0]);
        g.stf(moment1 + b4, f[1]);
        f[0] = g.ldf(normal + c4);
        f[1] = g.ldf(moment1 + c4);
        f[0] = mul_s(f[0], f[12]);
        f[1] = add_s(f[1], f[0]);
        g.stf(moment1 + c4, f[1]);
        f[0] = g.ldf(normal + a4);
        f[1] = g.ldf(moment2 + a4);
        f[0] = mul_s(f[0], f[24]);
        f[1] = add_s(f[1], f[0]);
        g.stf(moment2 + a4, f[1]);
        f[0] = g.ldf(normal + b4);
        f[1] = g.ldf(moment2 + b4);
        f[0] = mul_s(f[0], f[26]);
        f[1] = add_s(f[1], f[0]);
        g.stf(moment2 + b4, f[1]);
        f[0] = g.ldf(normal + c4);
        f[1] = g.ldf(moment2 + c4);
        f[0] = mul_s(f[0], f[3]);
        f[1] = add_s(f[1], f[0]);
        g.stf(moment2 + c4, f[1]);
        f[0] = g.ldf(normal + a4);
        f[3] = pAAB;
        f[1] = g.ldf(products + a4);
        f[0] = mul_s(f[0], f[3]);
        f[1] = add_s(f[1], f[0]);
        g.stf(products + a4, f[1]);
        f[0] = g.ldf(normal + b4);
        f[1] = g.ldf(products + b4);
        f[0] = mul_s(f[0], f[2]);
        f[1] = add_s(f[1], f[0]);
        g.stf(products + b4, f[1]);
        f[0] = g.ldf(normal + c4);
        f[1] = g.ldf(products + c4);
        f[0] = mul_s(f[0], f[5]);
        f[1] = add_s(f[1], f[0]);
        g.stf(products + c4, f[1]);
        setReg(ctx, 10, b4 + moment2);
        setReg(ctx, 11, c4 + moment2);
        result = a4 + moment1;
    }
    f[3] = g.ldf(moment1 + 0);
    f[1] = g.ldf(moment1 + 4);
    f[2] = g.ldf(moment1 + 8);
    f[5] = 0.5f;
    f[0] = volume;
    f[3] = mul_s(f[3], f[5]);
    f[4] = g.ldf(gp - 0x7C90);
    f[1] = mul_s(f[1], f[5]);
    f[2] = mul_s(f[2], f[5]);
    g.stf(moment1 + 0, f[3]);
    g.stf(moment1 + 4, f[1]);
    g.stf(moment1 + 8, f[2]);
    f[1] = g.ldf(moment2 + 0);
    f[2] = g.ldf(moment2 + 4);
    f[3] = g.ldf(moment2 + 8);
    f[1] = mul_s(f[1], f[4]);
    f[2] = mul_s(f[2], f[4]);
    f[3] = mul_s(f[3], f[4]);
    g.stf(moment2 + 0, f[1]);
    g.stf(moment2 + 4, f[2]);
    g.stf(moment2 + 8, f[3]);
    f[1] = g.ldf(products + 0);
    f[2] = g.ldf(products + 4);
    f[3] = g.ldf(products + 8);
    f[1] = mul_s(f[1], f[5]);
    f[2] = mul_s(f[2], f[5]);
    f[3] = mul_s(f[3], f[5]);
    g.stf(products + 0, f[1]);
    g.stf(products + 4, f[2]);
    g.stf(products + 8, f[3]);
    for (int k = 0; k < 12; ++k)
        f[20 + k] = saved[k];
    ret(ctx, result);
}
} // namespace fn_00311680

// ===== 0x311EC8 ComputeInertiaTensor (was 00311ec8_ComputeInertiaTensor.cpp) =====
// 0x311EC8 ComputeInertiaTensor (obj, com, tensor, &mass): 0x311680(obj, &first, &second, &cross) gives the mass (f0, stored to *mass) and the summed
// moments; com = first / mass; tensor (3x3) = the inertia about com: diagonal (yy + zz, zz + xx, xx + yy) / mass minus the
// squared com terms, off-diagonal -cross / mass plus the com products; returns 1
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00311ec8 {
PS2X_DECOMP(0x311EC8, ComputeInertiaTensor, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), com = arg(ctx, 1), t = arg(ctx, 2), massOut = arg(ctx, 3);
    jal(rdram, ctx, runtime, 0x311680u, {arg(ctx, 0), sp, sp + 0x10, sp + 0x20});
    const float mass = ctx->f[0];
    g.stf(massOut, mass);
    const float inv = div_s(fbits(0x3F800000u), mass);
    {
        const float x = mul_s(g.ldf(sp), inv), y = mul_s(g.ldf(sp + 4), inv), z = mul_s(g.ldf(sp + 8), inv);
        g.stf(com, x);
        g.stf(com + 4, y);
        g.stf(com + 8, z);
    }
    const float xx = g.ldf(sp + 0x10), yy = g.ldf(sp + 0x14), zz = g.ldf(sp + 0x18);
    const float ninv = neg_s(inv);
    const float xy = mul_s(ninv, g.ldf(sp + 0x20)), xz = mul_s(ninv, g.ldf(sp + 0x28));
    float dx = mul_s(inv, add_s(yy, zz)), dy = mul_s(inv, add_s(zz, xx));
    g.stf(t + 0xC, xy);
    const float yz = mul_s(ninv, g.ldf(sp + 0x24));
    g.stf(t + 4, xy);
    float dz = mul_s(inv, add_s(xx, yy));
    g.stf(t, dx);
    g.stf(t + 0x10, dy);
    g.stf(t + 0x1C, yz);
    g.stf(t + 0x20, dz);
    g.stf(t + 0x14, yz);
    g.stf(t + 8, xz);
    g.stf(t + 0x18, xz);
    auto sq = [&](uint32_t a, uint32_t b) { const float u = g.ldf(a), w = g.ldf(b); return add_s(mul_s(u, u), mul_s(w, w)); };
    dx = sub_s(dx, sq(com + 4, com + 8));
    g.stf(t, dx);
    dy = sub_s(dy, sq(com + 8, com));
    g.stf(t + 0x10, dy);
    dz = sub_s(dz, sq(com, com + 4));
    g.stf(t + 0x20, dz);
    auto prod = [&](uint32_t a, uint32_t b) { const float u = g.ldf(a), w = g.ldf(b); return mul_s(w, u); };
    const float pxy = add_s(xy, prod(com + 4, com));
    g.stf(t + 4, pxy);
    g.stf(t + 0xC, pxy);
    const float pyz = add_s(yz, prod(com + 8, com + 4));
    g.stf(t + 0x14, pyz);
    g.stf(t + 0x1C, pyz);
    ctx->f[0] = prod(com, com + 8);
    const float pxz = add_s(xz, ctx->f[0]);
    g.stf(t + 8, pxz);
    g.stf(t + 0x18, pxz);
    ret(ctx, 1);
}
} // namespace fn_00311ec8

// ===== 0x312048 CloseStream (was 00312048_CloseStream.cpp) =====
// 0x312048 CloseStream (s): frees its buffer (0x2DC200(s->+0x10)) unless s->+0xC says it is not owned, then 0x321170(s->+0) and
// 0x321130(s->+0) (delete the thread / semaphore it holds); returns what the last gave
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00312048 {
PS2X_DECOMP(0x312048, CloseStream, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    if (g.ld32(s + 0xC) == 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {g.ld32(s + 0x10)});
    jal(rdram, ctx, runtime, 0x321170u, {g.ld32(s)});
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321130u, {g.ld32(s)})), retVoid(ctx));
}
} // namespace fn_00312048

// ===== 0x3120A0 CreateSemaphore (was 003120a0_CreateSemaphore.cpp) =====
// 0x3120A0 CreateSemaphore (out, max, init): CreateSema (0x321320) with a SemaParam in a 0x40-byte stack frame (+4 init count, +8 max count);
// *out = the id; returns out, or 0 when the id is -1
#include "decomp_d.h"
namespace fn_003120a0 {
PS2X_DECOMP(0x3120A0, CreateSemaphore, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint64_t out = reg64(ctx, 4);
    const uint32_t max = arg(ctx, 1), init = arg(ctx, 2);
    g.st32(frame.at(8), max);
    g.st32(frame.at(4), init);
    jal(rdram, ctx, runtime, 0x321320u, {frame.at(0)});
    const uint64_t id = reg64(ctx, 2);
    g.st32(static_cast<uint32_t>(out), static_cast<uint32_t>(id));
    setReg64(ctx, 2, ~id != 0 ? out : 0);
    retVoid(ctx);
}
} // namespace fn_003120a0

// ===== 0x3120E8 CreateStreamThread (was 003120e8_CreateStreamThread.cpp) =====
// 0x3120E8 CreateStreamThread (s, arg, priority, stackSize): the stack is s->+0x10 when set (+0xC = 1, not owned), else a new one from 0x2DC258(stackSize,
// 0x30800) (+0xC = 0); 0 without one; then CreateThread (0x321120) with a ThreadParam in a 0x80-byte stack frame (entry
// 0x312208, stack, size, gp 0x6BB070, priority): s->+4 = arg, s->+0 = the id; returns s when the id is above 0, else
// frees an owned stack (0x2DC200) and returns 0
#include "decomp_d.h"
namespace fn_003120e8 {
PS2X_DECOMP(0x3120E8, CreateStreamThread, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = arg(ctx, 0), argument = arg(ctx, 1), priority = arg(ctx, 2), stackSize = arg(ctx, 3);
    const uint32_t param = frame.at(0);
    const uint32_t old = g.ld32(s + 0x10);
    if (old == 0)
    {
        const uint32_t stack = jal(rdram, ctx, runtime, 0x2DC258u, {stackSize, 0x30800u});
        g.st32(s + 0xC, 0);
        g.st32(s + 0x10, stack);
        g.st32(param + 8, stack);
    }
    else
    {
        g.st32(param + 8, old);
        g.st32(s + 0xC, 1);
    }
    const uint32_t stack = g.ld32(param + 8);
    g.st32(param + 0x10, 0x6BB070u);
    g.st32(param + 4, 0x312208u);
    g.st32(param + 0x14, priority);
    g.st32(param + 0xC, stackSize);
    if (stack == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t id = jal(rdram, ctx, runtime, 0x321120u, {param});
    g.st32(s + 4, argument);
    g.st32(s, id);
    if (static_cast<int64_t>(reg64(ctx, 2)) > 0)
    {
        setReg64(ctx, 2, s64);
        retVoid(ctx);
        return;
    }
    if (g.ld32(s + 0xC) == 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {g.ld32(s + 0x10)});
    ret(ctx, 0);
}
} // namespace fn_003120e8

// ===== 0x3121C8 StartWithArg (was 003121c8_StartWithArg.cpp) =====
// 0x3121C8 StartWithArg (obj, x): obj->+8 = x; returns 0 if 0x322228(obj->+0, obj) returns -1, else obj
#include "decomp_d.h"
namespace fn_003121c8 {
PS2X_DECOMP(0x3121C8, StartWithArg, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 8, arg(ctx, 1));
    const uint32_t r = jal(rdram, ctx, runtime, 0x322228u, {g.ld32(obj), obj});
    ret(ctx, r == 0xFFFFFFFFu ? 0u : obj);
}
} // namespace fn_003121c8

// ===== 0x312208 RunJobAndSignal (was 00312208_RunJobAndSignal.cpp) =====
// 0x312208 RunJobAndSignal (job): r = job->fn (+4)(job->arg (+8)); r == 0: 0x321160(0); else 0x321340(r->+0) (SignalSema) when the
// state word at gp-0x726C is 2, then 0x321240()
#include "decomp_d.h"
namespace fn_00312208 {
PS2X_DECOMP(0x312208, RunJobAndSignal, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t job = arg(ctx, 0);
    const uint32_t r = jal(rdram, ctx, runtime, g.ld32(job + 4), {g.ld32(job + 8)});
    const uint64_t r64 = reg64(ctx, 2);
    if (r64 == 0)
    {
        jal(rdram, ctx, runtime, 0x321160u, {0u});
        retVoid(ctx);
        return;
    }
    if (g.ld32(reg(ctx, 28) - 0x726C) == 2)
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(r)});
    else
        setReg64(ctx, 4, r64);
    jal(rdram, ctx, runtime, 0x321240u);
    retVoid(ctx);
}
} // namespace fn_00312208

// ===== 0x312268 getreent (was 00312268_getreent.cpp) =====
// 0x312268 __getreent(): newlib's per-thread C library state (errno, rand's seed at +0x58 ...): the one at 0x686CCC.
#include "ps2x_decomp.h"
namespace fn_00312268 {
PS2X_DECOMP(0x312268, getreent, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x686CCCu));
}
} // namespace fn_00312268

// ===== 0x312278 memchr (was 00312278_memchr.cpp) =====
// 0x312278 memchr(p, c, n): the address of the first byte c in the n bytes at p, or 0. newlib's.
#include "ps2x_decomp.h"
namespace fn_00312278 {
PS2X_DECOMP(0x312278, memchr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0), n = arg(ctx, 2);
    const uint8_t c = static_cast<uint8_t>(arg(ctx, 1));
    for (uint32_t i = 0; i < n; ++i)
        if (g.ld8(p + i) == c)
            return ret(ctx, p + i);
    ret(ctx, 0);
}
} // namespace fn_00312278

// ===== 0x312364 memcmp (was 00312364_memcmp.cpp) =====
// 0x312364 memcmp(a, b, n): 0 when the n bytes match, else the first differing byte of a minus b's (as unsigned
// bytes). newlib's.
#include "ps2x_decomp.h"
namespace fn_00312364 {
PS2X_DECOMP(0x312364, memcmp, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), n = arg(ctx, 2);
    for (uint32_t i = 0; i < n; ++i)
    {
        const uint32_t ca = g.ld8(a + i), cb = g.ld8(b + i);
        if (ca != cb)
            return ret(ctx, ca - cb);
    }
    ret(ctx, 0);
}
} // namespace fn_00312364

// ===== 0x3123F8 memmove (was 003123f8_memmove.cpp) =====
// 0x3123F8 memmove(dst, src, n): copies n bytes, right even when they overlap (backwards when dst is inside the
// source), returns dst. newlib's. (One difference: the same RAM reached through two mirrors, say 0x00400000 and
// 0x20400000, overlapping: the game's can't tell and smears the bytes, this one copies them right.)
#include "ps2x_decomp.h"
namespace fn_003123f8 {
PS2X_DECOMP(0x3123F8, memmove, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1), n = arg(ctx, 2);
    uint8_t *d = g.ram(dst, n);
    const uint8_t *s = g.ram(src, n);
    if (d && s)
        std::memmove(d, s, n);
    else if (src < dst && dst < src + n) // overlapping, dst after src: from the end
        for (uint32_t i = n; i-- > 0;)
            g.st8(dst + i, g.ld8(src + i));
    else
        for (uint32_t i = 0; i < n; ++i)
            g.st8(dst + i, g.ld8(src + i));
    ret(ctx, dst);
}
} // namespace fn_003123f8

// ===== 0x3124F4 memset (was 003124f4_memset.cpp) =====
// 0x3124F4 memset(dst, c, n): fills n bytes with c, returns dst. newlib's (the EE build: 16 / 8 bytes at a time
// when dst is 16-aligned); 611 call sites, the most called function in the game.
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version
namespace fn_003124f4 {
PS2X_DECOMP(0x3124F4, memset, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        return ret(ctx, shoMemset9903(&sg, arg(ctx, 0), arg(ctx, 1), arg(ctx, 2)));
    }
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), n = arg(ctx, 2);
    const uint8_t c = static_cast<uint8_t>(arg(ctx, 1));
    if (uint8_t *p = g.ram(dst, n))
        std::memset(p, c, n);
    else
        for (uint32_t i = 0; i < n; ++i)
            g.st8(dst + i, c);
    ret(ctx, dst);
}
} // namespace fn_003124f4

// ===== 0x3125AC strcat (was 003125ac_strcat.cpp) =====
// 0x3125AC strcat (dst, src): newlib's strcat: finds dst's end (16 or 8 bytes at a time with the has-a-zero-byte test
// while dst is aligned, then byte by byte) and copies src there with strcpy (0x3129C8); returns dst. The scan leaves
// a2 (the first doubleword, or the chunk address the loop stopped at), a3 (0x0101...) and t0 (0x8080...) for that call
#include "decomp_d.h"
namespace fn_003125ac {
PS2X_DECOMP(0x3125AC, strcat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t dstReg = reg64(ctx, 4);
    const uint32_t dst = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    const uint64_t ones = 0x0101010101010101ull, highs = 0x8080808080808080ull;
    auto hasZero = [&](uint64_t x) { return ((x - ones) & ~x & highs) != 0; };
    uint32_t end = dst;
    if ((dst & 7) == 0)
    {
        setReg64(ctx, 6, g.ld64(dst));
        setReg64(ctx, 7, ones);
        setReg64(ctx, 8, highs);
        const uint32_t step = (dst & 0xF) == 0 ? 16 : 8;
        auto chunkHasZero = [&](uint32_t p) {
            if (step == 8)
                return hasZero(g.ld64(p));
            p &= ~15u; // lq
            return hasZero(g.ld64(p)) || hasZero(g.ld64(p + 8));
        };
        if (!chunkHasZero(dst))
        {
            uint32_t p = dst + step;
            while (!chunkHasZero(p))
                p += step;
            setReg(ctx, 6, p);
            end = p;
        }
    }
    while (static_cast<int8_t>(g.ld8(end)) != 0)
        ++end;
    jal(rdram, ctx, runtime, 0x3129C8u, {end});
    setReg64(ctx, 2, dstReg);
    retVoid(ctx);
}
} // namespace fn_003125ac

// ===== 0x3126DC strchr (was 003126dc_strchr.cpp) =====
// 0x3126DC strchr(s, c): the address of the first character c in the string (c = 0: its ending 0), or 0. newlib's.
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version
namespace fn_003126dc {
PS2X_DECOMP(0x3126DC, strchr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        return ret(ctx, shoStrchr9903(&sg, arg(ctx, 0), arg(ctx, 1)));
    }
    const Guest g{rdram, ctx, runtime};
    const uint8_t c = static_cast<uint8_t>(arg(ctx, 1));
    for (uint32_t s = arg(ctx, 0);; ++s)
    {
        const uint8_t ch = g.ld8(s);
        if (ch == c)
            return ret(ctx, s);
        if (ch == 0)
            return ret(ctx, 0);
    }
}
} // namespace fn_003126dc

// ===== 0x31287C strcmp (was 0031287c_strcmp.cpp) =====
// 0x31287C strcmp(a, b): 0 when the strings match, else the first differing character of a minus b's (as unsigned
// bytes; the end of a string counts as 0). newlib's.
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version
namespace fn_0031287c {
PS2X_DECOMP(0x31287C, strcmp, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        return ret(ctx, shoStrcmp9903(&sg, arg(ctx, 0), arg(ctx, 1)));
    }
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    while (g.ld8(a) != 0 && g.ld8(a) == g.ld8(b))
    {
        ++a;
        ++b;
    }
    ret(ctx, static_cast<uint32_t>(g.ld8(a)) - g.ld8(b));
}
} // namespace fn_0031287c

// ===== 0x3129C8 strcpy (was 003129c8_strcpy.cpp) =====
// 0x3129C8 strcpy(dst, src): copies the string at src, its ending 0 too, to dst; returns dst. newlib's.
#include "ps2x_decomp.h"
namespace fn_003129c8 {
PS2X_DECOMP(0x3129C8, strcpy, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    for (uint32_t i = 0;; ++i)
    {
        const uint8_t c = g.ld8(src + i);
        g.st8(dst + i, c);
        if (c == 0)
            break;
    }
    ret(ctx, dst);
}
} // namespace fn_003129c8

// ===== 0x312AE0 strlen (was 00312ae0_strlen.cpp) =====
// 0x312AE0 strlen(s): the number of characters before the string's ending 0. newlib's.
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version
namespace fn_00312ae0 {
PS2X_DECOMP(0x312AE0, strlen, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        return ret(ctx, shoStrlen9903(&sg, arg(ctx, 0)));
    }
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    uint32_t n = 0;
    while (g.ld8(s + n) != 0)
        ++n;
    ret(ctx, n);
}
} // namespace fn_00312ae0

// ===== 0x312C28 strncat (was 00312c28_strncat.cpp) =====
// 0x312C28 strncat (dst, src, n): newlib's strncat: dst's end is found by scanning (16 or 8 bytes at a time with the
// has-a-zero-byte test while dst is aligned, then byte by byte: the same end as a plain scan), then up to n bytes of
// src are copied; a 0 is added when src was not done; returns dst
#include "decomp_d.h"
namespace fn_00312c28 {
PS2X_DECOMP(0x312C28, strncat, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t dstReg = reg64(ctx, 4);
    uint32_t d = arg(ctx, 0), s = arg(ctx, 1);
    int32_t n = static_cast<int32_t>(arg(ctx, 2));
    while (static_cast<int8_t>(g.ld8(d)) != 0)
        ++d;
    --n;
    if (n != -1)
    {
        uint8_t c = g.ld8(s++);
        g.st8(d++, c);
        while (c != 0)
        {
            if (n == 0)
                g.st8(d, 0);
            --n;
            if (n == -1)
                break;
            c = g.ld8(s++);
            g.st8(d++, c);
        }
    }
    setReg64(ctx, 2, dstReg);
    retVoid(ctx);
}
} // namespace fn_00312c28

// ===== 0x312DE0 strncmp (was 00312de0_strncmp.cpp) =====
// 0x312DE0 strncmp(a, b, n): strcmp for at most the first n characters (0 when they match). newlib's.
#include "ps2x_decomp.h"
namespace fn_00312de0 {
PS2X_DECOMP(0x312DE0, strncmp, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), n = arg(ctx, 2);
    for (uint32_t i = 0; i < n; ++i)
    {
        const uint32_t ca = g.ld8(a + i), cb = g.ld8(b + i);
        if (ca != cb)
            return ret(ctx, ca - cb);
        if (ca == 0)
            break;
    }
    ret(ctx, 0);
}
} // namespace fn_00312de0

// ===== 0x312FA8 strncpy (was 00312fa8_strncpy.cpp) =====
// 0x312FA8 strncpy(dst, src, n): copies the string at src to dst, at most n bytes, and fills the rest of the n
// with 0s (no ending 0 when src is n long or longer); returns dst. newlib's.
#include "ps2x_decomp.h"
#include "sho_c_9903.h" // port 9903: the plain-C version
namespace fn_00312fa8 {
PS2X_DECOMP(0x312FA8, strncpy, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    if (shoPlainC9903On()) // port 9903: the plain-C version (native/sho_libc_9903.c); PS2X_9903_OFF=1: the code below
    {
        const ShoGuest sg{rdram, ctx, runtime};
        return ret(ctx, shoStrncpy9903(&sg, arg(ctx, 0), arg(ctx, 1), arg(ctx, 2)));
    }
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1), n = arg(ctx, 2);
    uint32_t i = 0;
    for (; i < n; ++i)
    {
        const uint8_t c = g.ld8(src + i);
        g.st8(dst + i, c);
        if (c == 0)
            break;
    }
    for (; i < n; ++i)
        g.st8(dst + i, 0);
    ret(ctx, dst);
}
} // namespace fn_00312fa8

// ===== 0x313170 fclose (was 00313170_fclose.cpp) =====
// 0x313170 fclose (fp) (newlib fclose.c, without the buffer free): picks the reent (fp->_data, else _impure_ptr at 0x686CCC),
// runs __sinit (0x3133F8) when not done (+0x38); a FILE not in use (_flags +0xC) gives 0; else flushes a write stream
// (flag 8, fflush 0x313228), calls _close (+0x2C) on the cookie (+0x1C) when there is one (a negative result gives -1),
// clears _flags and returns the flush result
#include "decomp_d.h"
namespace fn_00313170 {
PS2X_DECOMP(0x313170, fclose, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t fp64 = reg64(ctx, 4);
    const uint32_t fp = static_cast<uint32_t>(fp64);
    if (fp64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(fp + 0x54) == 0)
        g.st32(fp + 0x54, g.ld32(0x686CCCu));
    const uint32_t data = g.ld32(fp + 0x54);
    setReg(ctx, 4, data);
    if (g.ld32(data + 0x38) == 0)
        jal(rdram, ctx, runtime, 0x3133F8u);
    if (static_cast<int16_t>(g.ld16(fp + 0xC)) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint64_t result = 0;
    if ((g.ld16(fp + 0xC) & 8) != 0)
    {
        setReg64(ctx, 4, fp64);
        jal(rdram, ctx, runtime, 0x313228u);
        result = reg64(ctx, 2);
    }
    const uint32_t close = g.ld32(fp + 0x2C);
    if (close != 0)
    {
        setReg(ctx, 4, g.ld32(fp + 0x1C));
        jal(rdram, ctx, runtime, close);
        if (!(static_cast<int64_t>(reg64(ctx, 2)) > -1))
            result = 0xFFFFFFFFFFFFFFFFull;
    }
    g.st16(fp + 0xC, 0);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_00313170

// ===== 0x313228 fflush (was 00313228_fflush.cpp) =====
// 0x313228 fflush (fp) (newlib fflush.c): no fp flushes every open FILE (_fwalk(_impure_ptr, fflush)); else gives fp its reent
// (_impure_ptr) when it has none, runs __sinit (0x3133F8) once, and for a write stream (_flags bit 3) with a buffer
// writes out _p - _base through _write (+0x24, cookie +0x1C), resetting _p and _w (_bf._size, or 0 when line / not
// buffered); a write of 0 or less sets __SERR (0x40) and returns -1; else 0
#include "decomp_d.h"
namespace fn_00313228 {
PS2X_DECOMP(0x313228, fflush, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
    {
        jal(rdram, ctx, runtime, 0x313A38u, {g.ld32(0x686CCCu), 0x313228u});
        retVoid(ctx);
        return;
    }
    if (g.ld32(fp + 0x54) == 0)
        g.st32(fp + 0x54, g.ld32(0x686CCCu));
    const uint32_t reent = g.ld32(fp + 0x54);
    if (g.ld32(reent + 0x38) == 0)
        jal(rdram, ctx, runtime, 0x3133F8u, {reent});
    const uint16_t flags = g.ld16(fp + 0xC);
    uint32_t p = g.ld32(fp + 0x10);
    if ((flags & 8) == 0 || p == 0)
    {
        ret(ctx, 0);
        return;
    }
    int32_t n = static_cast<int32_t>(g.ld32(fp) - p);
    g.st32(fp, p);
    g.st32(fp + 8, (flags & 3) != 0 ? 0u : g.ld32(fp + 0x14));
    while (n > 0)
    {
        const uint32_t write = g.ld32(fp + 0x24);
        const uint32_t done = jal(rdram, ctx, runtime, write, {g.ld32(fp + 0x1C), p, static_cast<uint32_t>(n)});
        if (static_cast<int32_t>(done) <= 0)
        {
            g.st16(fp + 0xC, g.ld16(fp + 0xC) | 0x40);
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        n -= static_cast<int32_t>(done);
        p += done;
    }
    ret(ctx, 0);
}
} // namespace fn_00313228

// ===== 0x313338 FileNo313338 (was 00313338_FileNo313338.cpp) =====
// 0x313338 FileNo313338 (fp): newlib-style: fp->+0x54 (its reent) = _impure_ptr (0x686CCC) when 0; if that reent's +0x38 is 0,
// 0x3133F8(reent) (its init); returns fp->+0xE (16-bit, signed: the file number)
#include "decomp_d.h"
namespace fn_00313338 {
PS2X_DECOMP(0x313338, FileNo313338, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    if (g.ld32(fp + 0x54) == 0)
        g.st32(fp + 0x54, g.ld32(0x686CCCu));
    const uint32_t reent = g.ld32(fp + 0x54);
    if (g.ld32(reent + 0x38) == 0)
        jal(rdram, ctx, runtime, 0x3133F8u, {reent});
    ret(ctx, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(fp + 0xE)))));
}
} // namespace fn_00313338

// ===== 0x313390 InitFile313390 (was 00313390_InitFile313390.cpp) =====
// 0x313390 InitFile313390 (fp, flags, file, reent): newlib's std(): fp's fields cleared, flags / file number at +0xC / +0xE, the
// reent at +0x54, cookie (+0x1C) = fp and the read / write / seek / close functions 0x314030 0x314098 0x314118
// 0x314180. Returns 0x314030 (left in v0)
#include "decomp_d.h"
namespace fn_00313390 {
PS2X_DECOMP(0x313390, InitFile313390, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    g.st32(fp + 0x54, arg(ctx, 3));
    g.st16(fp + 0xC, static_cast<uint16_t>(arg(ctx, 1)));
    g.st16(fp + 0xE, static_cast<uint16_t>(arg(ctx, 2)));
    g.st32(fp + 0x20, 0x314030u);
    g.st32(fp + 0x24, 0x314098u);
    g.st32(fp + 0x28, 0x314118u);
    g.st32(fp + 0x2C, 0x314180u);
    g.st32(fp, 0);
    g.st32(fp + 4, 0);
    g.st32(fp + 8, 0);
    g.st32(fp + 0x10, 0);
    g.st32(fp + 0x18, 0);
    g.st32(fp + 0x1C, fp);
    ret(ctx, 0x314030u);
}
} // namespace fn_00313390

// ===== 0x3133F8 sinit (was 003133f8_sinit.cpp) =====
// 0x3133F8 sinit (reent): newlib's __sinit: reent->+0x3C = 0x313498 (its cleanup), +0x38 = 1, the three std streams
// (0x313390(reent + 0x1E4 / 0x23C / 0x294, flags 4 / 9 / 0xA, file 0 / 1 / 2, reent)), then the stream list
// (+0x1E0 = the first, +0x1DC = 3, +0x1D8 = 0); returns 3
#include "decomp_d.h"
namespace fn_003133f8 {
PS2X_DECOMP(0x3133F8, sinit, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = arg(ctx, 0);
    g.st32(r + 0x3C, 0x313498u);
    g.st32(r + 0x38, 1);
    jal(rdram, ctx, runtime, 0x313390u, {r + 0x1E4, 4u, 0u, r});
    jal(rdram, ctx, runtime, 0x313390u, {r + 0x23C, 9u, 1u, r});
    jal(rdram, ctx, runtime, 0x313390u, {r + 0x294, 0xAu, 2u, r});
    g.st32(r + 0x1E0, r + 0x1E4);
    g.st32(r + 0x1DC, 3);
    g.st32(r + 0x1D8, 0);
    ret(ctx, 3);
}
} // namespace fn_003133f8

// ===== 0x313498 Call313A38WithHandler (was 00313498_Call313A38WithHandler.cpp) =====
// 0x313498 Call313A38WithHandler (a): returns 0x313A38(a, 0x313228) (a handler function)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00313498 {
PS2X_DECOMP(0x313498, Call313A38WithHandler, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x313A38u, {arg(ctx, 0), 0x313228u})), retVoid(ctx));
}
} // namespace fn_00313498

// ===== 0x3134B8 Call313498WithReent (was 003134b8_Call313498WithReent.cpp) =====
// 0x3134B8 Call313498WithReent (...): returns 0x313498(the reent pointer at 0x686CCC)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_003134b8 {
PS2X_DECOMP(0x3134B8, Call313498WithReent, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    (static_cast<void>(jal(rdram, ctx, runtime, 0x313498u, {g.ld32(0x686CCCu)})), retVoid(ctx));
}
} // namespace fn_003134b8

// ===== 0x3134E0 CopyBytes3134E0 (was 003134e0_CopyBytes3134E0.cpp) =====
// 0x3134E0 CopyBytes3134E0 (dst, src, n): copies n bytes forwards, one at a time; v0 = the last byte (left as it was for n = 0)
#include "decomp_d.h"
namespace fn_003134e0 {
PS2X_DECOMP(0x3134E0, CopyBytes3134E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    if (reg64(ctx, 6) == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t left = arg(ctx, 2) - 1, b = 0;
    do
    {
        b = g.ld8(src++);
        g.st8(dst++, static_cast<uint8_t>(b));
    } while (left-- != 0);
    ret(ctx, b);
}
} // namespace fn_003134e0

// ===== 0x313510 fread (was 00313510_fread.cpp) =====
// 0x313510 fread (buf, size, count, fp) (newlib fread.c): copies size * count bytes from fp's buffer (_p +0, _r +4; a negative _r
// counts as 0) with memcpy (0x3134E0), refilling with __srefill (0x313CB8) whenever it runs dry; when a refill fails
// returns the whole items read so far ((total - left) / size); else count
#include "decomp_d.h"
namespace fn_00313510 {
PS2X_DECOMP(0x313510, fread, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 3);
    const uint64_t size = reg64(ctx, 5), count = reg64(ctx, 6);
    uint32_t buf = arg(ctx, 0);
    const uint32_t total = arg(ctx, 2) * arg(ctx, 1);
    if (total == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (static_cast<int32_t>(g.ld32(fp + 4)) < 0)
        g.st32(fp + 4, 0);
    uint32_t left = total;
    for (uint32_t avail = g.ld32(fp + 4); sext(avail) < sext(left); avail = g.ld32(fp + 4))
    {
        left -= avail;
        jal(rdram, ctx, runtime, 0x3134E0u, {buf, g.ld32(fp), avail});
        buf += avail;
        g.st32(fp, g.ld32(fp) + avail);
        jal(rdram, ctx, runtime, 0x313CB8u, {fp});
        if (reg64(ctx, 2) != 0)
        {
            if (size == 0)
                divZeroBreak(rdram, ctx, runtime);
            ret(ctx, divuLo(ctx, total - left, static_cast<uint32_t>(size)));
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x3134E0u, {buf, g.ld32(fp), left});
    const uint32_t r = g.ld32(fp + 4), p = g.ld32(fp);
    g.st32(fp + 4, r - left);
    g.st32(fp, p + left);
    setReg64(ctx, 2, count);
    retVoid(ctx);
}
} // namespace fn_00313510

// ===== 0x313628 _fseek_r (was 00313628__fseek_r.cpp) =====
// 0x313628 _fseek_r (fp, offset, whence): newlib's fseek (ptr = fp->_data +0x54, set from _impure_ptr 0x686CCC when 0; __sinit
// 0x3133F8 when not done): flushes a written-to stream, -1 / errno 29 without a seek function (+0x28), -1 / errno 22 for a bad whence;
// SEEK_CUR works out the current position (the cached +0x50 offset with flag 0x1000, else seek(cookie, 0, 1)) less the unread +4 / +0x3C
// or plus the written bytes; then, for a read-only regular file (flag 0x400 after a _fstat_r 0x31F5B8 check of the file at +0xE) whose
// target lies in the buffer, just moves _p / _r there; else seeks to the block start and refills (0x313CB8) to the target; otherwise
// ("dumb") flushes and seeks(cookie, offset, whence), clears EOF (0x20) and empties the buffer; returns 0 or -1
#include "decomp_d.h"
namespace fn_00313628 {
PS2X_DECOMP(0x313628, _fseek_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x100);
    const uint32_t sp = reg(ctx, 29), fp = arg(ctx, 0);
    int64_t offset = static_cast<int64_t>(reg64(ctx, 5));
    int64_t whence = static_cast<int64_t>(reg64(ctx, 6));
    // the FILE fields
    const uint32_t pAt = fp, rAt = fp + 4, flagsAt = fp + 0xC, fileAt = fp + 0xE, baseAt = fp + 0x10, cookieAt = fp + 0x1C;
    const uint32_t seekAt = fp + 0x28, ubBaseAt = fp + 0x30, upAt = fp + 0x38, urAt = fp + 0x3C, blksizeAt = fp + 0x4C;
    const uint32_t offsetAt = fp + 0x50, dataAt = fp + 0x54;
    const auto fflush = [&] { return jal(rdram, ctx, runtime, 0x313228u, {fp}) != 0; };
    const auto zext = [](uint32_t v) { return static_cast<int64_t>(static_cast<uint64_t>(v)); };
    const auto sext = [](uint32_t v) { return static_cast<int64_t>(static_cast<int32_t>(v)); };

    if (g.ld32(dataAt) == 0)
        g.st32(dataAt, g.ld32(0x686CCCu));
    if (g.ld32(g.ld32(dataAt) + 0x38) == 0)
        jal(rdram, ctx, runtime, 0x3133F8u, {g.ld32(dataAt)});
    const uint32_t ptr = g.ld32(dataAt);
    if ((g.ld32(flagsAt) & 0x108) == 0x108)
        fflush();
    const uint32_t seekfn = g.ld32(seekAt);
    const auto seek = [&](int64_t at, uint32_t how) {
        setReg64(ctx, 5, static_cast<uint64_t>(at)); // a 64-bit position
        setReg(ctx, 6, how);
        jal(rdram, ctx, runtime, seekfn, {g.ld32(cookieAt)});
        return static_cast<int64_t>(reg64(ctx, 2));
    };
    if (seekfn == 0)
    {
        g.st32(ptr, 29); // ESPIPE
        ret(ctx, 0xFFFFFFFFu);
        return;
    }

    bool havePos = false;
    int64_t curoff = 0;
    if (whence == 1)
    {
        // SEEK_CUR: make it a SEEK_SET from the current position
        fflush();
        if ((g.ld16(flagsAt) & 0x1000) != 0)
            curoff = sext(g.ld32(offsetAt));
        else
        {
            curoff = seek(0, 1);
            if (curoff == -1)
            {
                ret(ctx, 0xFFFFFFFFu);
                return;
            }
        }
        const uint32_t flags = g.ld16(flagsAt);
        if ((flags & 4) != 0)
        {
            curoff -= sext(g.ld32(rAt));
            if (g.ld32(ubBaseAt) != 0)
                curoff -= sext(g.ld32(urAt));
        }
        else if ((flags & 8) != 0 && g.ld32(pAt) != 0)
            curoff += sext(g.ld32(pAt) - g.ld32(baseAt));
        offset += curoff;
        whence = 0;
        havePos = true;
    }
    else if (whence != 0 && whence != 2)
    {
        g.st32(ptr, 22); // EINVAL
        ret(ctx, 0xFFFFFFFFu);
        return;
    }

    // try to stay inside the buffer
    setReg(ctx, 6, g.ld32(baseAt));
    if (g.ld32(baseAt) == 0)
        jal(rdram, ctx, runtime, 0x313B58u, {fp});
    bool dumb = (g.ld16(flagsAt) & 0x81A) != 0;
    if (!dumb && (g.ld16(flagsAt) & 0x400) == 0)
    {
        // first time: only regular files through __sseek can be optimised
        bool regular = false;
        if (seekfn == 0x314118u && static_cast<int16_t>(g.ld16(fileAt)) >= 0)
        {
            setReg64(ctx, 5, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(g.ld16(fileAt)))));
            setReg(ctx, 6, sp);
            jal(rdram, ctx, runtime, 0x31F5B8u, {ptr});
            if (reg64(ctx, 2) == 0 && (g.ld32(sp + 4) & 0xF000) == 0x8000)
                regular = true;
        }
        if (regular)
        {
            g.st32(blksizeAt, 0x400);
            g.st16(flagsAt, g.ld16(flagsAt) | 0x400);
        }
        else
        {
            g.st16(flagsAt, g.ld16(flagsAt) | 0x800);
            dumb = true;
        }
    }

    int64_t target = 0;
    if (!dumb)
    {
        if (whence != 0)
        {
            setReg64(ctx, 5, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(g.ld16(fileAt)))));
            setReg(ctx, 6, sp);
            jal(rdram, ctx, runtime, 0x31F5B8u, {ptr});
            if (reg64(ctx, 2) != 0)
                dumb = true;
            else
                target = static_cast<int64_t>(g.ld64(sp + 0x10)) + offset;
        }
        else
            target = offset;
    }
    if (!dumb)
    {
        if (!havePos)
        {
            if ((g.ld16(flagsAt) & 0x1000) != 0)
                curoff = sext(g.ld32(offsetAt));
            else
            {
                curoff = seek(0, 1);
                if (curoff == -1)
                    dumb = true;
            }
            if (!dumb)
            {
                curoff -= sext(g.ld32(rAt));
                if (g.ld32(ubBaseAt) != 0)
                    curoff -= sext(g.ld32(urAt));
            }
        }
    }
    if (!dumb)
    {
        // n = the bytes the buffer holds, curoff = the file position of its start
        uint32_t n;
        if (g.ld32(ubBaseAt) != 0)
        {
            const uint32_t up = g.ld32(upAt) - g.ld32(baseAt);
            curoff += sext(g.ld32(rAt));
            n = up + g.ld32(urAt);
            curoff -= zext(up);
        }
        else
        {
            const uint32_t used = g.ld32(pAt) - g.ld32(baseAt);
            n = used + g.ld32(rAt);
            curoff -= zext(used);
        }
        const uint32_t base = g.ld32(baseAt);
        const uint32_t flags = g.ld16(flagsAt);
        if ((flags & 0x2000) == 0 && !(target < curoff) && target < curoff + zext(n))
        {
            const uint32_t o = static_cast<uint32_t>(target - curoff);
            g.st16(flagsAt, flags & 0xFFDF);
            g.st32(rAt, n - o);
            g.st32(pAt, base + o);
            ret(ctx, 0);
            return;
        }
        // seek to the block start and read up to the target
        const int64_t block = target & sext(0u - g.ld32(blksizeAt));
        if (seek(block, 0) != -1)
        {
            const uint32_t skip = static_cast<uint32_t>(target - block);
            g.st32(rAt, 0);
            g.st16(flagsAt, g.ld16(flagsAt) & 0xFFDF);
            if (skip == 0)
            {
                ret(ctx, 0);
                return;
            }
            if (jal(rdram, ctx, runtime, 0x313CB8u, {fp}) == 0 && !(g.ld32(rAt) < skip))
            {
                g.st32(rAt, g.ld32(rAt) - skip);
                g.st32(pAt, g.ld32(pAt) + skip);
                ret(ctx, 0);
                return;
            }
        }
    }

    // dumb: flush and seek
    if (fflush())
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (seek(offset, static_cast<uint32_t>(whence)) == -1)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st16(flagsAt, g.ld16(flagsAt) & 0xFFDF);
    g.st32(rAt, 0);
    g.st32(pAt, g.ld32(baseAt));
    ret(ctx, 0);
}
} // namespace fn_00313628

// ===== 0x313A38 _fwalk (was 00313a38__fwalk.cpp) =====
// 0x313A38 _fwalk (reent, fn) (newlib fwalk.c): calls fn(fp) for every FILE in use (_flags at +0xC not 0) in the glue blocks
// from reent+0x1D8 (next +0, count +4, FILEs of 0x58 bytes at +8); returns the results or'd together
#include "decomp_d.h"
namespace fn_00313a38 {
PS2X_DECOMP(0x313A38, _fwalk, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t fn64 = reg64(ctx, 5);
    uint64_t all = 0;
    for (uint32_t glue = arg(ctx, 0) + 0x1D8; glue != 0; glue = g.ld32(glue))
    {
        uint32_t fp = g.ld32(glue + 8);
        for (int32_t n = static_cast<int32_t>(g.ld32(glue + 4)) - 1; n >= 0; n--, fp += 0x58)
        {
            if (static_cast<int16_t>(g.ld16(fp + 0xC)) == 0)
                continue;
            setReg(ctx, 4, fp);
            jal(rdram, ctx, runtime, static_cast<uint32_t>(fn64));
            all |= reg64(ctx, 2);
        }
    }
    setReg64(ctx, 2, all);
    retVoid(ctx);
}
} // namespace fn_00313a38

// ===== 0x313AD0 fwrite (was 00313ad0_fwrite.cpp) =====
// 0x313AD0 fwrite (buf, size, count, fp): newlib fwrite: one iovec {buf, size * count} in a 0x60-byte stack frame for __sfvwrite
// (0x31F798(fp, &uio)); returns count when that works, else (total - what is left) / size
#include "decomp_d.h"
namespace fn_00313ad0 {
PS2X_DECOMP(0x313AD0, fwrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t buf = arg(ctx, 0), size = arg(ctx, 1), count = arg(ctx, 2), fp = arg(ctx, 3);
    const uint32_t total = count * size;
    const uint32_t uio = frame.at(0), iov = frame.at(0x10);
    g.st32(iov, buf);
    g.st32(uio, iov);
    g.st32(uio + 4, 1);
    g.st32(iov + 4, total);
    g.st32(uio + 8, total);
    jal(rdram, ctx, runtime, 0x31F798u, {fp, uio});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, count);
        return;
    }
    const uint32_t left = g.ld32(uio + 8);
    if (size == 0)
        divZeroBreak(rdram, ctx, runtime);
    ret(ctx, divuLo(ctx, total - left, size));
}
} // namespace fn_00313ad0

// ===== 0x313B58 smakebuf (was 00313b58_smakebuf.cpp) =====
// 0x313B58 smakebuf (fp): newlib's __smakebuf as this game has it (never allocates): unbuffered streams (flag 2) just get the
// 1-byte buffer fp + 0x43 (size 1) and return 1. Else fstat_r (0x31F5B8) on fp's file (a 0x90-byte frame, stat at
// its bottom): a regular file (mode 0x8000) whose seek function (+0x28) is 0x314118 gets +0x4C = 0x400 and flag 0x400,
// anything else (or a failed fstat / negative file number) flag 0x800; then the same 1-byte buffer and flag 2.
// Returns the new flags
#include "decomp_d.h"
namespace fn_00313b58 {
PS2X_DECOMP(0x313B58, smakebuf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    if ((g.ld16(fp + 0xC) & 2u) != 0)
    {
        g.st32(fp + 0x14, 1);
        g.st32(fp + 0x10, fp + 0x43);
        g.st32(fp, fp + 0x43);
        ret(ctx, 1);
        return;
    }
    const Frame frame(ctx, 0x90);
    const uint32_t sp = frame.at(0);
    const uint32_t file = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(fp + 0xE))));
    bool regular = false;
    if (static_cast<int32_t>(file) >= 0)
    {
        jal(rdram, ctx, runtime, 0x31F5B8u, {g.ld32(fp + 0x54), file, sp});
        if (static_cast<int64_t>(reg64(ctx, 2)) >= 0 && (g.ld32(sp + 4) & 0xF000u) == 0x8000u && g.ld32(fp + 0x28) == 0x314118u)
            regular = true;
    }
    if (regular)
    {
        g.st32(fp + 0x4C, 0x400);
        g.st16(fp + 0xC, static_cast<uint16_t>(g.ld16(fp + 0xC) | 0x400u));
    }
    else
        g.st16(fp + 0xC, static_cast<uint16_t>(g.ld16(fp + 0xC) | 0x800u));
    const uint32_t flags = g.ld16(fp + 0xC) | 2u;
    g.st32(fp + 0x10, fp + 0x43);
    g.st32(fp + 0x14, 1);
    g.st16(fp + 0xC, static_cast<uint16_t>(flags));
    g.st32(fp, fp + 0x43);
    ret(ctx, flags);
}
} // namespace fn_00313b58

// ===== 0x313C28 Printf (was 00313c28_Printf.cpp) =====
// 0x313C28 Printf (fmt, ...): newlib printf: the register arguments go to a 0x90-byte stack frame (a1-t3 64-bit at +0x58,
// f12 f14 f16 f18 at +0x48), stdout's reent is set, then returns 0x317F90(stdout, fmt, the list) (vfprintf)
#include "decomp_d.h"
namespace fn_00313c28 {
PS2X_DECOMP(0x313C28, Printf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t fmt = arg(ctx, 0);
    for (int i = 0; i < 7; ++i)
        g.st64(frame.at(0x58 + 8 * i), reg64(ctx, 5 + i));
    for (int i = 0; i < 4; ++i)
        g.stf(frame.at(0x48 + 4 * i), ctx->f[12 + 2 * i]);
    const uint32_t reent = g.ld32(0x686CCCu);
    g.st32(g.ld32(reent + 8) + 0x54, reent);
    const uint32_t out = g.ld32(g.ld32(0x686CCCu) + 8);
    jal(rdram, ctx, runtime, 0x317F90u, {out, fmt, frame.at(0x58)});
    retVoid(ctx);
}
} // namespace fn_00313c28

// ===== 0x313C98 fflushWrapper (was 00313c98_fflushWrapper.cpp) =====
// 0x313C98 fflushWrapper(stream): fflush (0x313228) with the same arguments
#include "ps2x_decomp.h"
namespace fn_00313c98 {
PS2X_DECOMP(0x313C98, fflushWrapper, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x313228u);
    retVoid(ctx);
}
} // namespace fn_00313c98

// ===== 0x313CB8 __srefill (was 00313cb8___srefill.cpp) =====
// 0x313CB8 __srefill (fp) (newlib refill.c): gives fp its reent and runs __sinit when needed; _r = 0; at end of file (__SEOF) or not
// readable gives -1; a read/write stream that was writing is flushed (fflush) and switched to reading; pushed-back data
// (_ub) is used first when there is some; else makes a buffer when there is none (__smakebuf 0x313B58), flushes line /
// unbuffered output streams (_fwalk with 0x313C98) and reads one buffer (_read +0x20, cookie +0x1C, _bf +0x10 / +0x14);
// a read of 0 sets __SEOF, an error __SERR, both returning -1; else 0
#include "decomp_d.h"
namespace fn_00313cb8 {
PS2X_DECOMP(0x313CB8, __srefill, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    if (g.ld32(fp + 0x54) == 0)
        g.st32(fp + 0x54, g.ld32(0x686CCCu));
    const uint32_t reent = g.ld32(fp + 0x54);
    if (g.ld32(reent + 0x38) == 0)
        jal(rdram, ctx, runtime, 0x3133F8u, {reent});
    const uint16_t flags = g.ld16(fp + 0xC);
    g.st32(fp + 4, 0);
    if (flags & 0x20)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if ((flags & 4) == 0)
    {
        if ((flags & 0x10) == 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if (flags & 8)
        {
            jal(rdram, ctx, runtime, 0x313228u, {fp});
            if (reg64(ctx, 2) != 0)
            {
                ret(ctx, 0xFFFFFFFFu);
                return;
            }
            const uint16_t now = g.ld16(fp + 0xC);
            g.st32(fp + 8, 0);
            g.st32(fp + 0x18, 0);
            g.st16(fp + 0xC, now & 0xFFF7);
        }
        g.st16(fp + 0xC, g.ld16(fp + 0xC) | 4);
    }
    else if (g.ld32(fp + 0x30) != 0)
    {
        const uint32_t ur = g.ld32(fp + 0x3C);
        g.st32(fp + 4, ur);
        if (ur != 0)
        {
            g.st32(fp, g.ld32(fp + 0x38));
            ret(ctx, 0);
            return;
        }
    }
    if (g.ld32(fp + 0x10) == 0)
        jal(rdram, ctx, runtime, 0x313B58u, {fp});
    if (g.ld16(fp + 0xC) & 3)
        jal(rdram, ctx, runtime, 0x313A38u, {g.ld32(fp + 0x54), 0x313C98u});
    const uint32_t base = g.ld32(fp + 0x10), read = g.ld32(fp + 0x20), cookie = g.ld32(fp + 0x1C), size = g.ld32(fp + 0x14);
    g.st32(fp, base);
    jal(rdram, ctx, runtime, read, {cookie, base, size});
    const uint64_t got = reg64(ctx, 2);
    uint16_t now = g.ld16(fp + 0xC);
    g.st32(fp + 4, static_cast<uint32_t>(got));
    now &= 0xDFFF;
    g.st16(fp + 0xC, now);
    if (static_cast<int32_t>(got) > 0)
    {
        ret(ctx, 0);
        return;
    }
    now |= got != 0 ? 0x40 : 0x20;
    g.st32(fp + 4, 0);
    g.st16(fp + 0xC, now);
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_00313cb8

// ===== 0x313E20 ReadByte (was 00313e20_ReadByte.cpp) =====
// 0x313E20 ReadByte (stream): -1 when 0x313CB8(stream) says there is nothing to read, else takes one byte: count (+4) -= 1,
// returns the byte at the read pointer (+0) and moves it on
#include "decomp_d.h"
namespace fn_00313e20 {
PS2X_DECOMP(0x313E20, ReadByte, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x313CB8u, {stream});
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t count = g.ld32(stream + 4) - 1;
    const uint32_t p = g.ld32(stream);
    g.st32(stream + 4, count);
    const uint32_t byte = g.ld8(p);
    g.st32(stream, p + 1);
    ret(ctx, byte);
}
} // namespace fn_00313e20

// ===== 0x313E68 snprintf (was 00313e68_snprintf.cpp) =====
// 0x313E68 snprintf (str, size, fmt, ...) (newlib snprintf.c, the game's version): a string FILE on the stack (_p = _bf._base = str,
// _w = _bf._size = size, _flags 0x208, _data = _impure_ptr at 0x686CCC) printed into by 0x317F90 with the register
// arguments saved as the va_list; ends the text with 0 only when the result is below size; returns the result, or -1
// when it is above size
#include "decomp_d.h"
namespace fn_00313e68 {
PS2X_DECOMP(0x313E68, snprintf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xF0);
    const uint32_t sp = reg(ctx, 29), str = arg(ctx, 0), fmt = arg(ctx, 2);
    const uint64_t size = reg64(ctx, 5);
    const uint32_t impure = g.ld32(0x686CCCu);
    for (int i = 0; i < 5; i++) // a3, t0-t3: the va_list
        g.st64(sp + 0xC8 + i * 8, reg64(ctx, 7 + i));
    g.stf(sp + 0xB8, ctx->f[12]);
    g.stf(sp + 0xBC, ctx->f[14]);
    g.stf(sp + 0xC0, ctx->f[16]);
    g.stf(sp + 0xC4, ctx->f[18]);
    g.st16(sp + 0xC, 0x208);
    g.st32(sp + 0x10, str);
    g.st32(sp + 0x54, impure);
    g.st32(sp, str);
    g.st32(sp + 8, static_cast<uint32_t>(size));
    g.st32(sp + 0x14, static_cast<uint32_t>(size));
    setReg(ctx, 12, impure); // t4, as the game leaves it
    jal(rdram, ctx, runtime, 0x317F90u, {sp, fmt, sp + 0xC8});
    uint64_t n = reg64(ctx, 2);
    if (n < size)
        g.st8(g.ld32(sp), 0);
    else if (size < n)
        n = ~0ull;
    setReg64(ctx, 2, n);
    retVoid(ctx);
}
} // namespace fn_00313e68

// ===== 0x313F10 sprintf (was 00313f10_sprintf.cpp) =====
// 0x313F10 sprintf (buf, fmt, ...): newlib sprintf: a string FILE in a 0xE0-byte stack frame (_p = _bf._base = buf, _w = _bf._size
// = 0x7FFFFFFF, flags 0x208, _data = _impure_ptr); the other arguments saved after it (a2-t3 as doublewords, f12-f18);
// r = 0x317F90(&file, fmt, &args), then *_p = 0; returns r
#include "decomp_d.h"
namespace fn_00313f10 {
PS2X_DECOMP(0x313F10, sprintf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0);
    const uint32_t buf = arg(ctx, 0), fmt = arg(ctx, 1);
    const uint32_t file = frame.at(0), args = frame.at(0xB0);
    const uint32_t reent = g.ld32(0x686CCCu);
    for (int i = 2; i < 8; ++i)
        g.st64(args + 8 * (i - 2), reg64(ctx, 4 + i));
    g.st32(file + 0x14, 0x7FFFFFFFu);
    g.st32(file + 8, 0x7FFFFFFFu);
    for (int i = 0; i < 4; ++i)
        g.stf(frame.at(0xA0 + 4 * i), ctx->f[12 + 2 * i]);
    g.st16(file + 0xC, 0x208);
    g.st32(file + 0x10, buf);
    g.st32(file + 0x54, reent);
    g.st32(file, buf);
    const uint32_t r = jal(rdram, ctx, runtime, 0x317F90u, {file, fmt, args});
    g.st8(g.ld32(file), 0);
    ret(ctx, r);
}
} // namespace fn_00313f10

// ===== 0x313F90 ReturnFalse313F90 (was 00313f90_ReturnFalse313F90.cpp) =====
// 0x313F90 ReturnFalse313F90 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_00313f90 {
PS2X_DECOMP(0x313F90, ReturnFalse313F90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_00313f90

// ===== 0x313F98 sscanf (was 00313f98_sscanf.cpp) =====
// 0x313F98 sscanf (str, fmt, ...) (newlib sscanf.c): saves the variable arguments (a2-t3, f12/f14/f16/f18) in the frame, makes a
// read-only string FILE on the stack (flags 4, _p = _bf._base = str, _r = _bf._size = strlen 0x312AE0, _read = 0x313F90,
// no ungetc or line buffers, _data = the reent at 0x686CCC) and returns __svfscanf (0x3141A0)(&file, fmt, args)
#include "decomp_d.h"
namespace fn_00313f98 {
PS2X_DECOMP(0x313F98, sscanf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xF0);
    const uint64_t str64 = reg64(ctx, 4), fmt64 = reg64(ctx, 5);
    const uint32_t str = static_cast<uint32_t>(str64);
    const uint32_t file = frame.at(0), args = frame.at(0xC0);
    g.st64(args, reg64(ctx, 6));
    g.st16(file + 0xC, 4);
    g.st64(args + 8, reg64(ctx, 7));
    g.st64(args + 0x10, reg64(ctx, 8));
    g.st64(args + 0x18, reg64(ctx, 9));
    g.st64(args + 0x20, reg64(ctx, 10));
    g.st64(args + 0x28, reg64(ctx, 11));
    g.stf(frame.at(0xB0), ctx->f[12]);
    g.stf(frame.at(0xB4), ctx->f[14]);
    g.stf(frame.at(0xB8), ctx->f[16]);
    g.stf(frame.at(0xBC), ctx->f[18]);
    g.st32(file, str);
    g.st32(file + 0x10, str);
    setReg64(ctx, 4, str64);
    jal(rdram, ctx, runtime, 0x312AE0u);
    const uint32_t len = static_cast<uint32_t>(reg64(ctx, 2));
    const uint32_t reent = g.ld32(0x686CCCu);
    g.st32(file + 0x14, len);
    g.st32(file + 0x54, reent);
    g.st32(file + 0x20, 0x313F90u);
    g.st32(file + 4, len);
    g.st32(file + 0x30, 0);
    g.st32(file + 0x44, 0);
    setReg(ctx, 4, file);
    setReg64(ctx, 5, fmt64);
    setReg(ctx, 6, args);
    jal(rdram, ctx, runtime, 0x3141A0u);
    retVoid(ctx);
}
} // namespace fn_00313f98

// ===== 0x314030 StreamRead (was 00314030_StreamRead.cpp) =====
// 0x314030 StreamRead (stream, buf, n): newlib __sread: r = 0x31F678(stream->reent (+0x54), stream->file (+0xE), buf, n); on
// error clears __SOFF (0x1000) in the flags (+0xC), else the offset (+0x50) += r; returns r
#include "decomp_d.h"
namespace fn_00314030 {
PS2X_DECOMP(0x314030, StreamRead, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), buf = arg(ctx, 1), n = arg(ctx, 2);
    const uint32_t file = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(stream + 0xE))));
    const int32_t r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x31F678u, {g.ld32(stream + 0x54), file, buf, n}));
    if (r < 0)
        g.st16(stream + 0xC, static_cast<uint16_t>(g.ld16(stream + 0xC) & 0xEFFFu));
    else
        g.st32(stream + 0x50, g.ld32(stream + 0x50) + static_cast<uint32_t>(r));
    ret(ctx, static_cast<uint32_t>(r));
}
} // namespace fn_00314030

// ===== 0x314098 StreamWrite (was 00314098_StreamWrite.cpp) =====
// 0x314098 StreamWrite (fp, buf, n): newlib __swrite: in append mode (__SAPP, 0x100) first seeks to the end (0x31F618(fp->_data, fp->_file, 0,
// 2)); clears __SOFF (0x1000) and returns 0x31F738(fp->_data (+0x54), fp->_file (+0xE), buf, n) (write)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00314098 {
PS2X_DECOMP(0x314098, StreamWrite, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0), buf = arg(ctx, 1), n = arg(ctx, 2);
    auto file = [&] { return static_cast<uint32_t>(static_cast<int16_t>(g.ld16(fp + 0xE))); };
    if (g.ld16(fp + 0xC) & 0x100)
        jal(rdram, ctx, runtime, 0x31F618u, {g.ld32(fp + 0x54), file(), 0u, 2u});
    g.st16(fp + 0xC, g.ld16(fp + 0xC) & 0xEFFFu);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x31F738u, {g.ld32(fp + 0x54), file(), buf, n})), retVoid(ctx));
}
} // namespace fn_00314098

// ===== 0x314118 StreamSeek (was 00314118_StreamSeek.cpp) =====
// 0x314118 StreamSeek (stream, offset, whence): newlib __sseek: r = 0x31F618(stream->reent (+0x54), stream->file (+0xE), offset,
// whence); -1 clears __SOFF (0x1000) in the flags (+0xC), else the offset (+0x50) = r and __SOFF is set; returns r
#include "decomp_d.h"
namespace fn_00314118 {
PS2X_DECOMP(0x314118, StreamSeek, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), offset = arg(ctx, 1), whence = arg(ctx, 2);
    const uint32_t file = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(stream + 0xE))));
    const uint32_t r = jal(rdram, ctx, runtime, 0x31F618u, {g.ld32(stream + 0x54), file, offset, whence});
    const uint64_t r64 = reg64(ctx, 2);
    uint16_t flags = g.ld16(stream + 0xC);
    if (r64 == ~0ull)
        flags &= 0xEFFF;
    else
    {
        g.st32(stream + 0x50, r);
        flags |= 0x1000;
    }
    g.st16(stream + 0xC, flags);
    setReg64(ctx, 2, r64);
    retVoid(ctx);
}
} // namespace fn_00314118

// ===== 0x314180 ForwardField54WithId (was 00314180_ForwardField54WithId.cpp) =====
// 0x314180 ForwardField54WithId (obj): returns 0x31F560(obj->+0x54, the signed halfword obj->+0xE)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00314180 {
PS2X_DECOMP(0x314180, ForwardField54WithId, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int16_t id = static_cast<int16_t>(g.ld16(obj + 0xE));
    (static_cast<void>(jal(rdram, ctx, runtime, 0x31F560u, {g.ld32(obj + 0x54), static_cast<uint32_t>(static_cast<int32_t>(id))})), retVoid(ctx));
}
} // namespace fn_00314180

// ===== 0x3141A0 svfscanf (was 003141a0_svfscanf.cpp) =====
// 0x3141A0 svfscanf (fp, fmt, ap): newlib's __svfscanf on FILE fp (+0 _p, +4 _r) with the EE's 8-byte va slots: the format is
// read through _mbtowc_r (0x315260; reent 0x686CCC, MB_CUR_MAX 0x687520); white space skips input white space, other
// characters must match; %[*][width][hlL] conversions c s [ (0x314CB0 __sccl) d D i o O u x X p (strtol 0x31E6B0 /
// strtoul 0x317200 on a 349-byte buffer) e E f g G (0x314F58 strtod, 0x1F7E60 to float) n %; refills through
// __srefill (0x313CB8), puts back with ungetc (0x31FB60), reads %c through fread (0x313510). Returns the number of
// assignments, -1 for an input failure before any (or a NUL after '%'), ctype at 0x6B11D1, basefix at 0x6B12F0
#include "decomp_d.h"
namespace fn_003141a0 {
PS2X_DECOMP(0x3141A0, svfscanf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0); // FILE: +0 _p (the next byte), +4 _r (bytes left)
    uint32_t fmt = arg(ctx, 1);
    uint32_t ap = arg(ctx, 2);       // 8-byte slots, each argument pointer in the low word
    const Frame frame(ctx, 0x320);
    const uint32_t sp = frame.at(0);
    const uint32_t ccltab = sp, buf = sp + 0x100, wcp = sp + 0x260, statep = sp + 0x264;
    const uint32_t ctype = 0x6B11D1u;    // _ctype_ + 1: 1 upper, 2 lower, 4 digit, 8 space
    const uint32_t basefix = 0x6B12F0u;  // int16 [17]: 10, 1..16
    const uint32_t kStrtol = 0x31E6B0u, kStrtoul = 0x317200u;
    enum : uint32_t { LONG = 1, LONGDBL = 2, SHORT = 4, SUPPRESS = 8, POINTER = 0x10, NOSKIP = 0x20, SIGNOK = 0x40,
                      NDIGITS = 0x80, PFXOK = 0x100, DPTOK = 0x100, NZDIGITS = 0x200, EXPOK = 0x200 };
    enum { CT_CHAR, CT_CCL, CT_STRING, CT_INT, CT_FLOAT, NEXT };
    g.st32(statep, 0);
    uint32_t nassigned = 0, nread = 0, base = 0, ccfn = 0;
    auto refill = [&]() { return jal(rdram, ctx, runtime, 0x313CB8u, {fp}) != 0; }; // __srefill: true at EOF / error
    auto ungetc = [&](uint32_t c) { jal(rdram, ctx, runtime, 0x31FB60u, {c, fp}); };
    auto isSpace = [&](uint32_t c) { return (g.ld8(ctype + c) & 8) != 0; };
    auto sext8 = [](uint32_t b) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(b))); };
    auto inputFailure = [&]() { ret(ctx, nassigned != 0 ? nassigned : 0xFFFFFFFFu); };
    auto atEnd = [&]() { return static_cast<int32_t>(g.ld32(fp + 4)) <= 0; };
    for (;;)
    {
        const int32_t nbytes = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x315260u,
            {g.ld32(0x686CCCu), wcp, fmt, g.ld32(0x687520u), statep}));
        fmt += nbytes;
        if (g.ld16(wcp) == 0)
        {
            ret(ctx, nassigned);
            return;
        }
        if (nbytes == 1 && isSpace(g.ld16(wcp))) // white space in the format: skip it in the input
        {
            for (;;)
            {
                if (atEnd() && refill())
                {
                    ret(ctx, nassigned);
                    return;
                }
                const uint32_t p = g.ld32(fp);
                if (!isSpace(g.ld8(p)))
                    break;
                const uint32_t r = g.ld32(fp + 4);
                g.st32(fp, p + 1);
                ++nread;
                g.st32(fp + 4, r - 1);
            }
            continue;
        }
        // a literal (its nbytes bytes end at fmt) must match the input; false when the scan ends
        auto literal = [&]() {
            uint32_t lit = fmt - nbytes;
            for (int32_t i = 0; i < nbytes; ++i, ++lit)
            {
                if (atEnd() && refill())
                {
                    inputFailure();
                    return false;
                }
                const uint32_t p = g.ld32(fp);
                if (g.ld8(p) != sext8(g.ld8(lit))) // lbu against lb: bytes from 0x80 never match
                {
                    ret(ctx, nassigned);
                    return false;
                }
                const uint32_t r = g.ld32(fp + 4);
                g.st32(fp, p + 1);
                ++nread;
                g.st32(fp + 4, r - 1);
            }
            return true;
        };
        if (g.ld16(wcp) != '%')
        {
            if (!literal())
                return;
            continue;
        }
        // a conversion: flags, width and type
        uint32_t width = 0, flags = 0;
        int conv = -1;
        while (conv < 0)
        {
            const uint32_t c = sext8(g.ld8(fmt));
            ++fmt;
            switch (static_cast<int32_t>(c))
            {
            case 0:
                ret(ctx, 0xFFFFFFFFu);
                return;
            case '%':
                if (!literal())
                    return;
                conv = NEXT;
                break;
            case '*': flags |= SUPPRESS; break;
            case 'l': flags |= LONG; break;
            case 'L': flags |= LONGDBL; break;
            case 'h': flags |= SHORT; break;
            case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
                width = width * 10 + c - '0';
                break;
            case 'D':
                flags |= LONG;
                [[fallthrough]];
            case 'd':
                conv = CT_INT; ccfn = kStrtol; base = 10;
                break;
            case 'i':
                conv = CT_INT; ccfn = kStrtol; base = 0;
                break;
            case 'O':
                flags |= LONG;
                [[fallthrough]];
            case 'o':
                conv = CT_INT; ccfn = kStrtoul; base = 8;
                break;
            case 'u':
                conv = CT_INT; ccfn = kStrtoul; base = 10;
                break;
            case 'X': case 'x':
                flags |= PFXOK;
                conv = CT_INT; ccfn = kStrtoul; base = 16;
                break;
            case 'p':
                flags |= POINTER | PFXOK;
                conv = CT_INT; ccfn = kStrtoul; base = 16;
                break;
            case 'E': case 'G': case 'e': case 'f': case 'g':
                conv = CT_FLOAT;
                break;
            case 's':
                conv = CT_STRING;
                break;
            case '[':
                flags |= NOSKIP;
                fmt = jal(rdram, ctx, runtime, 0x314CB0u, {ccltab, fmt}); // __sccl: the set, fmt after its ']'
                conv = CT_CCL;
                break;
            case 'c':
                flags |= NOSKIP;
                conv = CT_CHAR;
                break;
            case 'n':
                if (!(flags & SUPPRESS))
                {
                    ap += 8;
                    const uint32_t to = g.ld32(ap - 8);
                    if (flags & SHORT)
                        g.st16(to, static_cast<uint16_t>(nread));
                    else if (flags & LONG)
                        g.st64(to, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(nread))));
                    else
                        g.st32(to, nread);
                }
                conv = NEXT;
                break;
            default: // compat: an upper-case letter means long
                ccfn = kStrtol; base = 10; conv = CT_INT;
                flags |= g.ld8(ctype + c) & 1;
                break;
            }
        }
        if (conv == NEXT)
            continue;
        if (atEnd() && refill())
        {
            inputFailure();
            return;
        }
        if (!(flags & NOSKIP)) // skip leading white space
        {
            uint32_t p = g.ld32(fp);
            if (isSpace(g.ld8(p)))
            {
                uint32_t r = g.ld32(fp + 4);
                for (;;)
                {
                    ++nread;
                    --r;
                    g.st32(fp + 4, r);
                    if (static_cast<int32_t>(r) > 0)
                        g.st32(fp, p + 1);
                    else if (refill())
                    {
                        inputFailure();
                        return;
                    }
                    p = g.ld32(fp);
                    if (!isSpace(g.ld8(p)))
                        break;
                    r = g.ld32(fp + 4);
                }
            }
        }
        switch (conv)
        {
        case CT_CHAR:
            if (width == 0)
                width = 1;
            if (flags & SUPPRESS)
            {
                uint32_t skipped = 0, r = g.ld32(fp + 4);
                for (;;)
                {
                    const uint32_t p = g.ld32(fp);
                    if (r < width)
                    {
                        skipped += r;
                        width -= r;
                        g.st32(fp, p + r);
                        if (refill())
                        {
                            nread += skipped;
                            if (skipped == 0)
                            {
                                inputFailure();
                                return;
                            }
                            break;
                        }
                        r = g.ld32(fp + 4);
                    }
                    else
                    {
                        g.st32(fp + 4, r - width);
                        skipped += width;
                        g.st32(fp, p + width);
                        nread += skipped;
                        break;
                    }
                }
            }
            else
            {
                ap += 8;
                const uint32_t got = jal(rdram, ctx, runtime, 0x313510u, {g.ld32(ap - 8), 1, width, fp}); // fread
                if (got == 0)
                {
                    inputFailure();
                    return;
                }
                nread += got;
                ++nassigned;
            }
            break;
        case CT_CCL:
            if (width == 0)
                width = 0xFFFFFFFFu;
            if (flags & SUPPRESS)
            {
                uint32_t n = 0, p = g.ld32(fp);
                for (;;)
                {
                    if (g.ld8(ccltab + g.ld8(p)) == 0)
                        break;
                    uint32_t r = g.ld32(fp + 4);
                    g.st32(fp, p + 1);
                    ++n;
                    --r;
                    --width;
                    g.st32(fp + 4, r);
                    if (width == 0)
                        break;
                    if (static_cast<int32_t>(r) > 0 || !refill())
                    {
                        p = g.ld32(fp);
                        continue;
                    }
                    if (n == 0)
                    {
                        inputFailure();
                        return;
                    }
                    break;
                }
                if (n == 0)
                {
                    ret(ctx, nassigned);
                    return;
                }
                nread += n;
            }
            else
            {
                ap += 8;
                const uint32_t start = g.ld32(ap - 8);
                uint32_t q = start, p = g.ld32(fp);
                for (;;)
                {
                    if (g.ld8(ccltab + g.ld8(p)) == 0)
                        break;
                    const uint32_t r = g.ld32(fp + 4) - 1;
                    --width;
                    g.st32(fp + 4, r);
                    g.st8(q, g.ld8(p));
                    g.st32(fp, p + 1);
                    ++q;
                    if (width == 0)
                        break;
                    if (!atEnd() || !refill())
                    {
                        p = g.ld32(fp);
                        continue;
                    }
                    if (q == start)
                    {
                        inputFailure();
                        return;
                    }
                    break;
                }
                const uint32_t n = q - start;
                if (n == 0)
                {
                    ret(ctx, nassigned);
                    return;
                }
                g.st8(q, 0);
                ++nassigned;
                nread += n;
            }
            break;
        case CT_STRING:
            if (width == 0)
                width = 0xFFFFFFFFu;
            if (flags & SUPPRESS)
            {
                uint32_t n = 0, p = g.ld32(fp);
                for (;;)
                {
                    if (isSpace(g.ld8(p)))
                        break;
                    uint32_t r = g.ld32(fp + 4);
                    g.st32(fp, p + 1);
                    ++n;
                    --r;
                    --width;
                    g.st32(fp + 4, r);
                    if (width == 0)
                        break;
                    if (static_cast<int32_t>(r) > 0 || !refill())
                    {
                        p = g.ld32(fp);
                        continue;
                    }
                    break;
                }
                nread += n;
            }
            else
            {
                ap += 8;
                const uint32_t start = g.ld32(ap - 8), assigned = nassigned + 1;
                uint32_t q = start, p = g.ld32(fp);
                for (;;)
                {
                    if (isSpace(g.ld8(p)))
                        break;
                    const uint32_t r = g.ld32(fp + 4) - 1;
                    --width;
                    g.st32(fp + 4, r);
                    g.st8(q, g.ld8(p));
                    g.st32(fp, p + 1);
                    ++q;
                    if (width == 0)
                        break;
                    if (!atEnd() || !refill())
                    {
                        p = g.ld32(fp);
                        continue;
                    }
                    break;
                }
                nassigned = assigned;
                nread += q - start;
                g.st8(q, 0);
            }
            break;
        case CT_INT:
        case CT_FLOAT:
        {
            // the longest acceptable number goes into buf (at most 349 bytes), then strtol / strtoul / strtod on it
            const bool isInt = conv == CT_INT;
            --width;
            if (width >= 0x15D)
                width = 0x15C;
            ++width;
            flags |= isInt ? SIGNOK | NDIGITS | NZDIGITS : SIGNOK | NDIGITS | DPTOK | EXPOK;
            uint32_t q = buf;
            if (width != 0)
            {
                uint32_t p = g.ld32(fp);
                for (;;)
                {
                    const uint32_t ch = g.ld8(p);
                    bool ok = false;
                    if (isInt)
                        switch (ch)
                        {
                        case '0':
                            if (base == 0)
                            {
                                base = 8;
                                flags |= PFXOK;
                            }
                            flags &= (flags & NZDIGITS) ? ~(SIGNOK | NZDIGITS | NDIGITS) : ~(SIGNOK | PFXOK | NDIGITS);
                            ok = true;
                            break;
                        case '1': case '2': case '3': case '4': case '5': case '6': case '7':
                            base = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(basefix + base * 2))));
                            flags &= ~(SIGNOK | PFXOK | NDIGITS);
                            ok = true;
                            break;
                        case '8': case '9':
                            base = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(basefix + base * 2))));
                            if (static_cast<int32_t>(base) <= 8)
                                break; // not octal
                            flags &= ~(SIGNOK | PFXOK | NDIGITS);
                            ok = true;
                            break;
                        case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
                        case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
                            if (static_cast<int32_t>(base) <= 10)
                                break; // not hex
                            flags &= ~(SIGNOK | PFXOK | NDIGITS);
                            ok = true;
                            break;
                        case '+': case '-':
                            if (flags & SIGNOK)
                            {
                                flags &= ~SIGNOK;
                                ok = true;
                            }
                            break;
                        case 'x': case 'X':
                            if ((flags & PFXOK) && q == buf + 1)
                            {
                                base = 16;
                                flags &= ~PFXOK;
                                ok = true;
                            }
                            break;
                        }
                    else
                        switch (ch)
                        {
                        case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
                            flags &= ~(SIGNOK | NDIGITS);
                            ok = true;
                            break;
                        case '+': case '-':
                            if (flags & SIGNOK)
                            {
                                flags &= ~SIGNOK;
                                ok = true;
                            }
                            break;
                        case '.':
                            if (flags & DPTOK)
                            {
                                flags &= ~(SIGNOK | DPTOK);
                                ok = true;
                            }
                            break;
                        case 'e': case 'E': // an exponent only after a digit
                            if ((flags & (EXPOK | NDIGITS)) == EXPOK)
                            {
                                flags = (flags & ~(EXPOK | DPTOK)) | SIGNOK | NDIGITS;
                                ok = true;
                            }
                            break;
                        }
                    if (!ok)
                        break;
                    g.st8(q, ch);
                    ++q;
                    const uint32_t r = g.ld32(fp + 4) - 1;
                    g.st32(fp + 4, r);
                    if (static_cast<int32_t>(r) <= 0)
                    {
                        if (refill())
                            break;
                    }
                    else
                        g.st32(fp, g.ld32(fp) + 1);
                    if (--width == 0)
                        break;
                    p = g.ld32(fp);
                }
            }
            if (isInt)
            {
                if (flags & NDIGITS) // no digits: put back what was taken (one byte at most here) and stop
                {
                    if (buf < q)
                        ungetc(sext8(g.ld8(q - 1)));
                    ret(ctx, nassigned);
                    return;
                }
                const uint32_t last = sext8(g.ld8(q - 1));
                if (last == 'x' || last == 'X') // a bare "0x": put the x back
                {
                    --q;
                    ungetc(last);
                }
                if (!(flags & SUPPRESS))
                {
                    g.st8(q, 0);
                    jal(rdram, ctx, runtime, ccfn, {buf, 0, base});
                    const uint64_t value = reg64(ctx, 2);
                    ap += 8;
                    const uint32_t to = g.ld32(ap - 8);
                    if (flags & POINTER)
                        g.st32(to, static_cast<uint32_t>(value));
                    else if (flags & SHORT)
                        g.st16(to, static_cast<uint16_t>(value));
                    else if (flags & LONG)
                        g.st64(to, value);
                    else
                        g.st32(to, static_cast<uint32_t>(value));
                    ++nassigned;
                }
            }
            else
            {
                if (flags & NDIGITS)
                {
                    if (flags & EXPOK) // no digits at all: put everything back and stop
                    {
                        if (!(buf < q))
                        {
                            ret(ctx, nassigned);
                            return;
                        }
                        --q;
                        for (;;)
                        {
                            ungetc(sext8(g.ld8(q)));
                            const bool more = buf < q;
                            --q;
                            if (!more)
                                break;
                        }
                        ret(ctx, nassigned);
                        return;
                    }
                    // "1e" or "1e+" without exponent digits: put back the sign and the e
                    --q;
                    uint32_t ch = sext8(g.ld8(q));
                    if (ch != 'e' && ch != 'E')
                    {
                        ungetc(ch);
                        --q;
                        ch = sext8(g.ld8(q));
                    }
                    ungetc(ch);
                }
                if (!(flags & SUPPRESS))
                {
                    g.st8(q, 0);
                    jal(rdram, ctx, runtime, 0x314F58u, {buf}); // strtod: a double in v0
                    const uint64_t value = reg64(ctx, 2);
                    if (flags & (LONG | LONGDBL))
                    {
                        ap += 8;
                        g.st64(g.ld32(ap - 8), value);
                    }
                    else
                    {
                        setReg64(ctx, 4, value);
                        jal(rdram, ctx, runtime, 0x1F7E60u); // to float
                        ap += 8;
                        g.stf(g.ld32(ap - 8), ctx->f[0]);
                    }
                    ++nassigned;
                }
            }
            nread += q - buf;
            break;
        }
        }
    }
}
} // namespace fn_003141a0

// ===== 0x314CB0 __sccl (was 00314cb0___sccl.cpp) =====
// 0x314CB0 __sccl (tab, fmt) (newlib scanf): builds the 256-entry character class table for a %[ conversion from fmt (just past the '['):
// a leading '^' negates; every listed character and a-z style range gets the "in" value (ranges whose end is ']' or below
// the start mean a plain '-'); stops at ']' (returns the pointer past it) or at the end of the string (returns the pointer
// to the 0). Characters are signed bytes, as in the game
#include "decomp_d.h"
namespace fn_00314cb0 {
PS2X_DECOMP(0x314CB0, __sccl, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0);
    uint32_t fmt = arg(ctx, 1);
    int32_t c = static_cast<int8_t>(g.ld8(fmt++));
    uint8_t v = 0;
    if (c == '^')
    {
        c = static_cast<int8_t>(g.ld8(fmt++));
        v = 1;
    }
    for (int32_t k = 255; k >= 0; --k)
        g.st8(tab + static_cast<uint32_t>(k), v);
    if (c == 0)
    {
        ret(ctx, fmt - 1);
        return;
    }
    v = static_cast<uint8_t>(1 - v);
    for (;;)
    {
        g.st8(tab + static_cast<uint32_t>(c), v);
    next:
        const int32_t n = static_cast<int8_t>(g.ld8(fmt++));
        if (n == '-')
        {
            const int32_t end = static_cast<int8_t>(g.ld8(fmt));
            if (end == ']' || end < c)
            {
                c = '-';
                continue;
            }
            ++fmt;
            do
            {
                ++c;
                g.st8(tab + static_cast<uint32_t>(c), v);
            } while (c < end);
            goto next;
        }
        if (n == 0)
        {
            ret(ctx, fmt - 1);
            return;
        }
        if (n == ']')
        {
            ret(ctx, fmt);
            return;
        }
        c = n;
    }
}
} // namespace fn_00314cb0

// ===== 0x314DA0 VsprintfTo (was 00314da0_VsprintfTo.cpp) =====
// 0x314DA0 VsprintfTo (buf, fmt, ap): newlib vsprintf: a string FILE on the stack (pointer and base = buf, sizes 0x7FFFFFFF,
// flags 0x208, reent = the word at 0x686CCC), 0x317F90(&file, fmt, ap) (a3 = buf, t0 = reent as the game leaves them),
// then puts the ending 0 where the file pointer stopped; returns the count
#include "decomp_d.h"
namespace fn_00314da0 {
PS2X_DECOMP(0x314DA0, VsprintfTo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t buf = arg(ctx, 0), file = frame.at(0);
    const uint32_t reent = g.ld32(0x686CCCu);
    g.st32(file + 0x14, 0x7FFFFFFFu);
    g.st32(file + 0x8, 0x7FFFFFFFu);
    g.st16(file + 0xC, 0x208);
    g.st32(file + 0x10, buf);
    g.st32(file + 0x54, reent);
    g.st32(file + 0x0, buf);
    setReg(ctx, 7, buf);
    setReg(ctx, 8, reent);
    jal(rdram, ctx, runtime, 0x317F90u, {file});
    g.st8(g.ld32(file), 0);
    retVoid(ctx);
}
} // namespace fn_00314da0

// ===== 0x314E00 sprintfWide (was 00314e00_sprintfWide.cpp) =====
// 0x314E00 sprintfWide (buf, fmt, ...): newlib a sprintf that ends with two 0 bytes: a string FILE in a 0xE0-byte stack frame (_p = _bf._base = buf, _w = _bf._size
// = 0x7FFFFFFF, flags 0x208, _data = _impure_ptr); the other arguments saved after it (a2-t3 as doublewords, f12-f18);
// r = 0x31AA80(&file, fmt, &args), then _p[0] = _p[1] = 0; returns r
#include "decomp_d.h"
namespace fn_00314e00 {
PS2X_DECOMP(0x314E00, sprintfWide, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0);
    const uint32_t buf = arg(ctx, 0), fmt = arg(ctx, 1);
    const uint32_t file = frame.at(0), args = frame.at(0xB0);
    const uint32_t reent = g.ld32(0x686CCCu);
    for (int i = 2; i < 8; ++i)
        g.st64(args + 8 * (i - 2), reg64(ctx, 4 + i));
    g.st32(file + 0x14, 0x7FFFFFFFu);
    g.st32(file + 8, 0x7FFFFFFFu);
    for (int i = 0; i < 4; ++i)
        g.stf(frame.at(0xA0 + 4 * i), ctx->f[12 + 2 * i]);
    g.st16(file + 0xC, 0x208);
    g.st32(file + 0x10, buf);
    g.st32(file + 0x54, reent);
    g.st32(file, buf);
    const uint32_t r = jal(rdram, ctx, runtime, 0x31AA80u, {file, fmt, args});
    g.st8(g.ld32(file), 0);
    g.st8(g.ld32(file) + 1, 0);
    ret(ctx, r);
}
} // namespace fn_00314e00

// ===== 0x314EA8 Abort (was 00314ea8_Abort.cpp) =====
// TESTED in the never-return (jump-out) mode of kit decomp-0900 (JUMPOUT=1, JUMPOUT_NORET 0x1F63A0): 4000 cases,
// 0 differ, compared at the _exit call. The ordinary kit cannot run it (it never returns).
// 0x314EA8 Abort(): the C library's abort: _exit 0x1F63A0(1). Never returns.
#include "ps2x_decomp.h"
namespace fn_00314ea8 {
PS2X_DECOMP(0x314EA8, Abort, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    g.st64(frame.at(0), reg64(ctx, 31)); // sd ra
    call(rdram, ctx, runtime, 0x1F63A0u, {1u}); // _exit(1)
}
} // namespace fn_00314ea8

// ===== 0x314EB8 atexit (was 00314eb8_atexit.cpp) =====
// 0x314EB8 atexit (fn): newlib atexit: adds fn to the reent's exit-function block (reent->+0x148, the built-in one at +0x14C the first time;
// a new 0x88-byte block from malloc (0x3151C8) in front when it holds 32 already, -1 when that fails); returns 0
#include "decomp_d.h"
namespace fn_00314eb8 {
PS2X_DECOMP(0x314EB8, atexit, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = arg(ctx, 0);
    auto reent = [&] { return g.ld32(0x686CCCu); };
    uint32_t block = g.ld32(reent() + 0x148);
    if (block == 0)
    {
        block = reent() + 0x14C;
        g.st32(reent() + 0x148, block);
    }
    if (static_cast<int32_t>(g.ld32(block + 4)) >= 32)
    {
        block = jal(rdram, ctx, runtime, 0x3151C8u, {0x88u});
        if (block == 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        g.st32(block + 4, 0);
        g.st32(block, g.ld32(reent() + 0x148));
        g.st32(reent() + 0x148, block);
    }
    const uint32_t count = g.ld32(block + 4);
    g.st32(block + (count << 2) + 8, fn);
    g.st32(block + 4, count + 1);
    ret(ctx, 0);
}
} // namespace fn_00314eb8

// ===== 0x314F58 Call316FB8WithZero (was 00314f58_Call316FB8WithZero.cpp) =====
// 0x314F58 Call316FB8WithZero (a): returns 0x316FB8(a, 0)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00314f58 {
PS2X_DECOMP(0x314F58, Call316FB8WithZero, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x316FB8u, {arg(ctx, 0), 0u})), retVoid(ctx));
}
} // namespace fn_00314f58

// ===== 0x314F78 ParseDecimal (was 00314f78_ParseDecimal.cpp) =====
// 0x314F78 ParseDecimal (text): returns strtol-like 0x31E6B0(text, 0, 10)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00314f78 {
PS2X_DECOMP(0x314F78, ParseDecimal, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x31E6B0u, {arg(ctx, 0), 0u, 10u})), retVoid(ctx));
}
} // namespace fn_00314f78

// ===== 0x314FA0 WithMallocLock31E1F0 (was 00314fa0_WithMallocLock31E1F0.cpp) =====
// 0x314FA0 WithMallocLock31E1F0 (a, b): newlib wrapper: 0x3155B0(reent) (__malloc_lock), r = 0x31E1F0(reent, a, b), 0x315610(reent)
// (unlock), reent = the word at 0x686CCC; returns r
#include "decomp_d.h"
namespace fn_00314fa0 {
PS2X_DECOMP(0x314FA0, WithMallocLock31E1F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x3155B0u, {g.ld32(0x686CCCu)});
    const uint32_t r = jal(rdram, ctx, runtime, 0x31E1F0u, {g.ld32(0x686CCCu), a, b});
    jal(rdram, ctx, runtime, 0x315610u, {g.ld32(0x686CCCu)});
    ret(ctx, r);
}
} // namespace fn_00314fa0

// ===== 0x315008 CallWithReent315030 (was 00315008_CallWithReent315030.cpp) =====
// 0x315008 CallWithReent315030 (x): newlib wrapper: 0x315030(_impure_ptr (0x686CCC), x, a 16-byte buffer on the stack)
// (the buffer is the bottom of its 0x20-byte frame, as in the game)
#include "decomp_d.h"
namespace fn_00315008 {
PS2X_DECOMP(0x315008, CallWithReent315030, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    jal(rdram, ctx, runtime, 0x315030u, {g.ld32(0x686CCCu), x, frame.at(0)});
    retVoid(ctx);
}
} // namespace fn_00315008

// ===== 0x315030 _findenv_r (was 00315030__findenv_r.cpp) =====
// 0x315030 _findenv_r (reent, name, offset) (newlib): under the environment lock (0x31FDE0 / 0x31FDE8) looks name (up to any '=') up in
// environ (0x68752C): returns the value after "name=" with *offset = its index, else 0 (0 straight away, still locked, when
// environ is null)
#include "decomp_d.h"
namespace fn_00315030 {
PS2X_DECOMP(0x315030, _findenv_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t reent = arg(ctx, 0), name = arg(ctx, 1), offset = arg(ctx, 2);
    const uint32_t environAt = 0x68752Cu;
    jal(rdram, ctx, runtime, 0x31FDE0u);
    if (g.ld32(environAt) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t len = 0;
    for (uint32_t c = name; static_cast<int8_t>(g.ld8(c)) != 0 && g.ld8(c) != '='; ++c)
        ++len;
    for (uint32_t p = g.ld32(environAt); g.ld32(p) != 0; p += 4)
    {
        jal(rdram, ctx, runtime, 0x312DE0u, {g.ld32(p), name, len});
        if (reg64(ctx, 2) != 0)
            continue;
        const uint32_t value = g.ld32(p) + len;
        if (g.ld8(value) == '=')
        {
            g.st32(offset, static_cast<uint32_t>(static_cast<int32_t>(p - g.ld32(environAt)) >> 2));
            jal(rdram, ctx, runtime, 0x31FDE8u, {reent});
            ret(ctx, value + 1);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x31FDE8u, {reent});
    ret(ctx, 0);
}
} // namespace fn_00315030

// ===== 0x315168 WithMallocLock31E2B0 (was 00315168_WithMallocLock31E2B0.cpp) =====
// 0x315168 WithMallocLock31E2B0 (a, b): newlib wrapper: 0x3155B0(reent) (__malloc_lock), r = 0x31E2B0(reent, a, b), 0x315610(reent)
// (unlock), reent = the word at 0x686CCC; returns r
#include "decomp_d.h"
namespace fn_00315168 {
PS2X_DECOMP(0x315168, WithMallocLock31E2B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x3155B0u, {g.ld32(0x686CCCu)});
    const uint32_t r = jal(rdram, ctx, runtime, 0x31E2B0u, {g.ld32(0x686CCCu), a, b});
    jal(rdram, ctx, runtime, 0x315610u, {g.ld32(0x686CCCu)});
    ret(ctx, r);
}
} // namespace fn_00315168

// ===== 0x3151C8 Malloc (was 003151c8_Malloc.cpp) =====
// 0x3151C8 Malloc (x): newlib's _malloc_r with the lock: 0x3155B0(reent), 0x31D0D8(reent, x), 0x315610(reent)
// (reent = the word at 0x686CCC); returns the pointer
#include "decomp_d.h"
namespace fn_003151c8 {
PS2X_DECOMP(0x3151C8, Malloc, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x3155B0u, {g.ld32(0x686CCCu)});
    const uint32_t r = jal(rdram, ctx, runtime, 0x31D0D8u, {g.ld32(0x686CCCu), x});
    jal(rdram, ctx, runtime, 0x315610u, {g.ld32(0x686CCCu)});
    ret(ctx, r);
}
} // namespace fn_003151c8

// ===== 0x315218 Free (was 00315218_Free.cpp) =====
// 0x315218 Free (x): newlib's _free_r with the lock: 0x3155B0(reent), 0x31D808(reent, x), 0x315610(reent)
// (reent = the word at 0x686CCC); returns the unlock's v0
#include "decomp_d.h"
namespace fn_00315218 {
PS2X_DECOMP(0x315218, Free, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x3155B0u, {g.ld32(0x686CCCu)});
    jal(rdram, ctx, runtime, 0x31D808u, {g.ld32(0x686CCCu), x});
    jal(rdram, ctx, runtime, 0x315610u, {g.ld32(0x686CCCu)});
    retVoid(ctx);
}
} // namespace fn_00315218

// ===== 0x315260 _mbtowc_r (was 00315260__mbtowc_r.cpp) =====
// 0x315260 _mbtowc_r (r, pwc, s, n, state): newlib's multibyte to wide char for the charset named at r->+0x34 ("SJIS" 0x6B1760,
// "EUCJP" 0x6B1768, "JIS" 0x6B1770, compared with 0x31287C; 0x312AE0 = its length, under 2 = single bytes): stores the character in *pwc
// (16 bits; a stack word when pwc is 0) and returns its length (2 for SJIS / EUC pairs), 0 for the end or no text, -1 for a bad or cut
// sequence; JIS runs the escape state machine (states in *state, tables 0x686CD0 / 0x686E80, actions by the game's table 0x6B1780)
#include "decomp_d.h"
namespace fn_00315260 {
PS2X_DECOMP(0x315260, _mbtowc_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), r = arg(ctx, 0), pwc = arg(ctx, 1), s = arg(ctx, 2), state = reg(ctx, 8);
    const uint64_t n = reg64(ctx, 7);
    const uint32_t out = pwc != 0 ? pwc : sp; // a dummy when the caller wants no character
    const uint32_t kStateTable = 0x686CD0u, kActionTable = 0x686E80u;
    const auto done = [&](uint32_t v) { ret(ctx, v); };
    const auto pair = [&](uint32_t p) { g.st16(out, (g.ld8(p) << 8) + g.ld8(p + 1)); };
    // one plain byte
    const auto single = [&] {
        if (s == 0)
            return done(0);
        g.st16(out, g.ld8(s));
        done(g.ld8(s) != 0 ? 1 : 0);
    };

    if (s != 0 && n == 0)
        return done(0xFFFFFFFFu);
    if (g.ld32(r + 0x34) == 0)
        return single();
    jal(rdram, ctx, runtime, 0x312AE0u, {g.ld32(r + 0x34)});
    if (reg64(ctx, 2) < 2)
        return single();

    // Shift-JIS: lead bytes 0x81 .. 0x9F and 0xE0 .. 0xEF, trail bytes 0x40 .. 0x7E and 0x80 .. 0xFC
    jal(rdram, ctx, runtime, 0x31287Cu, {g.ld32(r + 0x34), 0x6B1760u});
    if (reg64(ctx, 2) == 0)
    {
        if (s == 0)
            return done(0);
        const uint32_t c = g.ld8(s);
        if (!(c - 0x81 < 0x1F || c - 0xE0 < 0x10))
            return single();
        if (n < 2)
            return done(0xFFFFFFFFu);
        const uint32_t c2 = g.ld8(s + 1);
        if (!(c2 - 0x40 < 0x3F || c2 - 0x80 < 0x7D))
            return done(0xFFFFFFFFu);
        pair(s);
        return done(2);
    }

    // EUC-JP: both bytes 0xA1 .. 0xFE
    jal(rdram, ctx, runtime, 0x31287Cu, {g.ld32(r + 0x34), 0x6B1768u});
    if (reg64(ctx, 2) == 0)
    {
        if (s == 0)
            return done(0);
        const uint32_t c = g.ld8(s);
        if (c - 0xA1 >= 0x5E)
            return single();
        if (n < 2 || static_cast<uint32_t>(g.ld8(s + 1)) - 0xA1 >= 0x5E)
            return done(0xFFFFFFFFu);
        pair(s);
        return done(2);
    }

    // JIS: the escape sequence state machine
    jal(rdram, ctx, runtime, 0x31287Cu, {g.ld32(r + 0x34), 0x6B1770u});
    if (reg64(ctx, 2) != 0)
        return single();
    if (s == 0)
    {
        g.st32(state, 0);
        return done(1);
    }
    uint32_t current = g.ld32(state) == 0 ? 0 : 3; // ASCII or JIS
    if (n == 0)
        return done(0xFFFFFFFFu);
    uint32_t ptr = s;
    for (uint64_t i = 0; i < n; i++)
    {
        const uint32_t c = g.ld8(s + static_cast<uint32_t>(i));
        uint32_t kind;
        switch (c)
        {
        case 0x1B: kind = 0; break; // ESC
        case '$': kind = 1; break;
        case '(': kind = 2; break;
        case '@': kind = 3; break;
        case 'B': kind = 4; break;
        case 'J': kind = 5; break;
        case 0: kind = 6; break;
        default: kind = c - 0x21 <= 0x5D ? 7 : 8; break; // a JIS character byte or anything else
        }
        const uint32_t at = current * 0x24 + kind * 4;
        const uint32_t action = g.ld32(kActionTable + at);
        current = g.ld32(kStateTable + at);
        switch (action)
        {
        case 0: // COPY_A
            g.st32(state, 0);
            g.st16(out, g.ld8(ptr));
            return done(static_cast<uint32_t>(i) + 1);
        case 1: // COPY_J1
            g.st32(state, 0);
            pair(ptr);
            return done(static_cast<uint32_t>(i) + 1);
        case 2: // COPY_J2
            g.st32(state, 1);
            pair(ptr);
            return done(ptr - s + 2);
        case 3: // MAKE_A
        case 4: // (the game's table sends this one here too)
            ptr = s + static_cast<uint32_t>(i) + 1;
            break;
        case 5: // NOOP
            break;
        case 6: // EMPTY
            g.st32(state, 0);
            g.st16(out, 0);
            return done(static_cast<uint32_t>(i));
        default: // ERROR
            return done(0xFFFFFFFFu);
        }
    }
    done(0xFFFFFFFFu);
}
} // namespace fn_00315260

// ===== 0x3155B0 MallocLock (was 003155b0_MallocLock.cpp) =====
// 0x3155B0 MallocLock (reent): the recursive malloc lock: me = 0x321210() (thread id); when another thread holds it (owner at
// 0x687030), 0x321360(the semaphore at 0x687618) (WaitSema) and the owner becomes me; then depth (0x687034) += 1, returned
#include "decomp_d.h"
namespace fn_003155b0 {
PS2X_DECOMP(0x3155B0, MallocLock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x321210u);
    const uint64_t me = reg64(ctx, 2);
    if (sext(g.ld32(0x687030u)) != me)
    {
        jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x687618u)});
        g.st32(0x687030u, static_cast<uint32_t>(me));
    }
    const uint32_t depth = g.ld32(0x687034u) + 1;
    g.st32(0x687034u, depth);
    ret(ctx, depth);
}
} // namespace fn_003155b0

// ===== 0x315610 ReleaseRecursiveLock (was 00315610_ReleaseRecursiveLock.cpp) =====
// 0x315610 ReleaseRecursiveLock (): counts the word at 0x687034 down; at 0 the owner word 0x687030 becomes -1 and the semaphore at 0x687618 is
// signalled (0x321340); returns the new count (or what 0x321340 gave)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00315610 {
PS2X_DECOMP(0x315610, ReleaseRecursiveLock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = g.ld32(0x687034u) - 1;
    g.st32(0x687034u, count);
    if (count != 0)
    {
        ret(ctx, count);
        return;
    }
    const uint32_t sema = g.ld32(0x687618u);
    g.st32(0x687030u, 0xFFFFFFFFu);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321340u, {sema})), retVoid(ctx));
}
} // namespace fn_00315610

// ===== 0x315650 qsort (was 00315650_qsort.cpp) =====
// 0x315650 qsort (base, count, size, compare): sorts `count` elements of `size` bytes in place. Short runs (under 7) and runs the
// partition step left untouched get an insertion sort. Longer ones pick a pivot (the middle element, or the median of
// three, or above 40 elements the median of three medians), move it to the front, and partition into equal / less /
// unknown / greater / equal parts, then move the equal parts to the middle. The left part is sorted by a recursive
// call and the right part by going round again. Elements are swapped as one 64-bit word (size 8, aligned), as 64-bit
// words (aligned, size a multiple of 8) or byte by byte. The swap loops count down after each word, so they always do
// at least one word, as the game does
#include "decomp_d.h"
namespace fn_00315650 {
PS2X_DECOMP(0x315650, qsort, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t base = arg(ctx, 0), count = arg(ctx, 1);
    const uint32_t size = arg(ctx, 2), compare = arg(ctx, 3);
    const Frame frame(ctx, 0xF0);
    // PS2RECOMP-QUIRK: the tests of compare's result (bgtz / bgez / bltz / slt) see only the low 32 bits of v0 in
    // PS2Recomp (all 64 on the PS2); the same for a sign-extended v0
    auto cmp = [&](uint32_t p, uint32_t q) { return static_cast<int32_t>(jal(rdram, ctx, runtime, compare, {p, q})); };
    for (;;)
    {
        // 0: one 64-bit word, 1: size / 8 words, 2: size bytes
        const uint32_t kind = ((base & 7) != 0 || (size & 7) != 0) ? 2 : (size != 8 ? 1 : 0);
        auto swapRun = [&](uint32_t p, uint32_t q, uint32_t bytes, bool words) {
            if (words)
            {
                uint64_t left = bytes >> 3;
                do
                {
                    const uint64_t t = g.ld64(q);
                    g.st64(q, g.ld64(p));
                    g.st64(p, t);
                    p += 8;
                    q += 8;
                } while (static_cast<int64_t>(--left) > 0);
            }
            else
            {
                uint64_t left = bytes;
                do
                {
                    const uint8_t t = g.ld8(q);
                    g.st8(q, g.ld8(p));
                    g.st8(p, t);
                    ++p;
                    ++q;
                } while (static_cast<int64_t>(--left) > 0);
            }
        };
        auto swap = [&](uint32_t p, uint32_t q) {
            if (kind == 0)
            {
                const uint64_t t = g.ld64(q);
                g.st64(q, g.ld64(p));
                g.st64(p, t);
            }
            else
                swapRun(p, q, size, kind == 1);
        };
        auto insertionSort = [&](uint32_t from) {
            const uint32_t end = count * size + base;
            if (!(from < end))
                return size >> 3; // what is left in v0
            for (uint32_t m = from; m < end; m += size)
                for (uint32_t p = m; base < p && cmp(p - size, p) > 0; p -= size)
                    swap(p, p - size);
            return 0u;
        };
        auto median3 = [&](uint32_t x, uint32_t y, uint32_t z) {
            if (cmp(x, y) < 0)
            {
                if (cmp(y, z) < 0)
                    return y;
                return cmp(x, z) < 0 ? z : x;
            }
            if (cmp(y, z) > 0)
                return y;
            return cmp(x, z) < 0 ? x : z;
        };
        if (count < 7)
        {
            ret(ctx, insertionSort(base + size));
            return;
        }
        // the pivot
        uint32_t mid = (count >> 1) * size + base;
        if (count >= 8)
        {
            uint32_t lo = base, hi = (count - 1) * size + base;
            if (count >= 41)
            {
                const uint32_t d = (count >> 3) * size;
                lo = median3(base, base + d, base + 2 * d);
                mid = median3(mid - d, mid, mid + d);
                hi = median3(hi - 2 * d, hi - d, hi);
            }
            mid = median3(lo, mid, hi);
        }
        swap(base, mid);
        // partition: [base, leftEq) equal, [leftEq, left) less, [right + size, rightEq + size) greater, then equal
        bool swapped = false;
        uint32_t leftEq = base + size, left = leftEq;
        uint32_t rightEq = (count - 1) * size + base, right = rightEq;
        for (;;)
        {
            int32_t r;
            while (!(right < left) && (r = cmp(left, base)) <= 0)
            {
                if (r == 0)
                {
                    swapped = true;
                    swap(leftEq, left);
                    leftEq += size;
                }
                left += size;
            }
            while (!(right < left) && (r = cmp(right, base)) >= 0)
            {
                if (r == 0)
                {
                    swapped = true;
                    swap(right, rightEq);
                    rightEq -= size;
                }
                right -= size;
            }
            if (right < left)
                break;
            swap(left, right);
            swapped = true;
            left += size;
            right -= size;
        }
        if (!swapped) // nothing moved: probably nearly sorted already
        {
            ret(ctx, insertionSort(base + size));
            return;
        }
        // bring the equal runs to the middle
        const uint32_t end = count * size + base;
        const bool words = kind < 2;
        const uint32_t lessBytes = left - leftEq, greaterBytes = rightEq - right;
        int32_t n = static_cast<int32_t>(leftEq - base) < static_cast<int32_t>(lessBytes) ? static_cast<int32_t>(leftEq - base)
                                                                                         : static_cast<int32_t>(lessBytes);
        if (n > 0)
            swapRun(base, left - static_cast<uint32_t>(n), static_cast<uint32_t>(n), words);
        uint32_t m = end - rightEq - size;
        if (greaterBytes < m) // an unsigned compare here, a signed one above
            m = greaterBytes;
        if (static_cast<int32_t>(m) > 0)
            swapRun(left, end - m, m, words);
        if (size < lessBytes)
            jal(rdram, ctx, runtime, 0x315650u, {base, lessBytes / size, size, compare}); // the left part
        if (!(size < greaterBytes))
        {
            ret(ctx, 0);
            return;
        }
        base = end - greaterBytes; // the right part: round again
        count = greaterBytes / size;
    }
}
} // namespace fn_00315650

// ===== 0x316030 rand (was 00316030_rand.cpp) =====
// 0x316030 rand (): newlib's rand: the reent (0x686CCC) seed at +0x58 = seed * 1103515245 + 12345, returned & 0x7FFFFFFF
#include "decomp_d.h"
namespace fn_00316030 {
PS2X_DECOMP(0x316030, rand, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = g.ld32(0x686CCCu);
    const uint32_t s = g.ld32(r + 0x58) * 0x41C64E6Du + 0x3039u;
    g.st32(r + 0x58, s);
    ret(ctx, s & 0x7FFFFFFFu);
}
} // namespace fn_00316030

// ===== 0x316060 WithMallocLock31DC70 (was 00316060_WithMallocLock31DC70.cpp) =====
// 0x316060 WithMallocLock31DC70 (a, b): newlib wrapper: 0x3155B0(reent) (__malloc_lock), r = 0x31DC70(reent, a, b), 0x315610(reent)
// (unlock), reent = the word at 0x686CCC; returns r
#include "decomp_d.h"
namespace fn_00316060 {
PS2X_DECOMP(0x316060, WithMallocLock31DC70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x3155B0u, {g.ld32(0x686CCCu)});
    const uint32_t r = jal(rdram, ctx, runtime, 0x31DC70u, {g.ld32(0x686CCCu), a, b});
    jal(rdram, ctx, runtime, 0x315610u, {g.ld32(0x686CCCu)});
    ret(ctx, r);
}
} // namespace fn_00316060

// ===== 0x3160C0 strtod_r (was 003160c0_strtod_r.cpp) =====
// 0x3160C0 strtod_r (ptr, s00, se): newlib's _strtod_r with doubles as 64-bit words through the soft-float helpers (0x1F76C8 mul,
// 0x1F7608 add, 0x1F7660 sub, 0x1F7970 div, 0x1F7BF0 compare, 0x1F7C40 / 0x1F6AA8 from int / long long, 0x1F7CF8 /
// 0x3291D0 to int / long long): sign, digits (y for the first 9, z up to 16), '.', exponent (clamped at 9999999),
// the quick exact cases with tens (0x6B23A8), bigtens / tinytens scaling (0x6B2470 / 0x6B2498, ERANGE in ptr->_errno
// with HUGE_VAL 0x6B2348 or 0), then the Bigint correction loop (s2b, Balloc, d2b, i2b, pow5mult, mult, lshift, diff,
// cmp, ratio, ulp, Bfree at 0x31FFD8...). *se = the end; returns the double in v0 (negated by 0 - rv)
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_003160c0 {
PS2X_DECOMP(0x3160C0, strtod_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ptr = arg(ctx, 0), s00 = arg(ctx, 1), se = arg(ctx, 2);
    const Frame frame(ctx, 0xF0);
    const uint32_t sp = frame.at(0), bbeP = sp, bbbitsP = sp + 4; // d2b's out-parameters
    constexpr uint32_t kMul = 0x1F76C8u, kAdd = 0x1F7608u, kSub = 0x1F7660u, kDiv = 0x1F7970u, kCmp = 0x1F7BF0u;
    constexpr uint32_t kBfree = 0x31FE98u, kUlp = 0x3208E8u, kLshift = 0x320598u, kCmpB = 0x3206F0u, kPow5 = 0x320498u;
    const uint32_t tens = 0x6B23A8u, bigtens = 0x6B2470u, tinytens = 0x6B2498u;
    constexpr uint64_t kOne = 0x3FF0000000000000ull, kHalf = 0x3FE0000000000000ull, kLow32 = 0xFFFFFFFFull;
    constexpr uint64_t kFrac = 0x000FFFFFFFFFFFFFull, kBig = 0x7FEFFFFFFFFFFFFFull;
    auto dcall = [&](uint32_t fn, uint64_t a, uint64_t b) { // a soft-float helper on two doubles (a0, a1)
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    auto dcall1 = [&](uint32_t fn, uint64_t a) {
        setReg64(ctx, 4, a);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    auto dcmp = [&](uint64_t a, uint64_t b) { return static_cast<int32_t>(dcall(kCmp, a, b)); };
    auto hi = [](uint64_t d) { return static_cast<uint32_t>(d >> 32); };
    auto withHi = [](uint64_t d, uint32_t h) { return (d & 0xFFFFFFFFull) | static_cast<uint64_t>(h) << 32; };
    auto sx = [](uint32_t b) { return static_cast<int32_t>(static_cast<int8_t>(b)); };
    uint32_t s = s00, s0 = 0, ssave = s00; // ssave: where s goes back to (a1: s00, or the 'e')
    uint32_t sign = 0, nz0 = 0, nz = 0, nf = 0, nd = 0, nd0 = 0;
    int32_t y = 0, c = 0, e1 = 0;
    uint64_t rv = 0, z = 0;
    int64_t e = 0;
    uint32_t bb = 0, bd = 0, bs = 0, delta = 0, bd0 = 0, dsign = 0;
    int32_t i = 0;
    uint64_t aadj = 0, aadj1 = 0;
    // leading white space and sign (the jump table at 0x6B17A0)
    for (;;)
    {
        c = sx(g.ld8(s));
        if (c == '-' || c == '+')
        {
            if (c == '-')
                sign = 1;
            ++s;
            if (g.ld8(s) == 0)
            {
                s = s00;
                goto ret;
            }
            c = sx(g.ld8(s));
            break;
        }
        if (c == 0)
        {
            s = s00;
            goto ret;
        }
        if (c == '\t' || c == '\n' || c == '\v' || c == '\f' || c == '\r' || c == ' ')
        {
            ++s;
            continue;
        }
        break;
    }
    if (c == '0')
    {
        nz0 = 1;
        do
            ++s;
        while (sx(g.ld8(s)) == '0');
        if (g.ld8(s) == 0)
            goto ret;
    }
    c = sx(g.ld8(s));
    s0 = s;
    for (; c >= '0' && c <= '9'; ++nd)
    {
        if (static_cast<int32_t>(nd) < 9)
            y = y * 10 + c - '0';
        else if (static_cast<int32_t>(nd) < 16)
            z = z * 10 + static_cast<uint64_t>(static_cast<int64_t>(c)) - '0';
        ++s;
        c = sx(g.ld8(s));
    }
    nd0 = nd;
    if (c == '.')
    {
        ++s;
        c = sx(g.ld8(s));
        uint32_t next = 0;
        if (nd == 0)
        {
            for (; c == '0'; ++nz)
            {
                ++s;
                c = sx(g.ld8(s));
            }
            if (static_cast<uint32_t>(c - '1') >= 9)
                goto dig_done;
            nf = nz;
            s0 = s;
            nz = 0;
            next = s + 1;
            goto have_dig;
        }
        for (next = s + 1; static_cast<uint32_t>(c - '0') < 10; next = s + 1)
        {
        have_dig:
            c -= '0';
            ++nz;
            if (c != 0)
            {
                nf += nz;
                for (uint32_t k = 1; static_cast<int32_t>(k) < static_cast<int32_t>(nz); ++k)
                    if (static_cast<int32_t>(nd++) < 9)
                        y *= 10;
                    else if (static_cast<int32_t>(nd) < 17)
                        z *= 10;
                if (static_cast<int32_t>(nd++) < 9)
                    y = y * 10 + c;
                else if (static_cast<int32_t>(nd) < 17)
                    z = z * 10 + static_cast<uint64_t>(static_cast<int64_t>(c));
                nz = 0;
            }
            s = next;
            c = sx(g.ld8(s));
        }
    }
    dig_done:
    e = 0;
    if (c == 'e' || c == 'E')
    {
        if (!nd && !nz && !nz0)
        {
            s = s00;
            goto ret;
        }
        ssave = s;
        uint32_t esign = 0;
        ++s;
        c = sx(g.ld8(s));
        if (c == '+' || c == '-')
        {
            if (c == '-')
                esign = 1;
            ++s;
            c = sx(g.ld8(s));
        }
        if (static_cast<uint32_t>(c - '0') < 10)
        {
            while (c == '0')
            {
                ++s;
                c = sx(g.ld8(s));
            }
            if (static_cast<uint32_t>(c - '1') < 9)
            {
                const uint32_t s1 = s;
                e = c - '0';
                ++s;
                c = sx(g.ld8(s));
                while (c >= '0' && c <= '9')
                {
                    ++s;
                    e = e * 10 + c - '0';
                    c = sx(g.ld8(s));
                }
                if (static_cast<int32_t>(s - s1) >= 9) // too many digits: an overflow / underflow for sure
                    e = 9999999;
                if (esign)
                    e = -e;
            }
            else
                e = 0;
        }
        else
            s = ssave;
    }
    if (!nd)
    {
        if (!nz)
            s = nz0 ? s : ssave;
        goto ret;
    }
    {
        // the value of the first 16 digits
        e -= static_cast<int32_t>(nf);
        e1 = static_cast<int32_t>(e);
        const uint32_t k = static_cast<int32_t>(nd) < 17 ? nd : 16;
        setReg(ctx, 6, nz); // a2 still holds nz here, and 0x1F7C40 is seen to read it
        rv = dcall1(0x1F7C40u, sext(static_cast<uint32_t>(y)));
        if (!nd0)
            nd0 = nd;
        if (y < 0) // unsigned y: from int gave y - 2^32
            rv = dcall(kAdd, rv, 0x41F0000000000000ull);
        if (static_cast<int32_t>(k) > 9)
        {
            rv = dcall(kMul, g.ld64(tens + (k - 9) * 8), rv);
            uint64_t zd;
            // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bltz on z (64-bit) tests only its low 32 bits here; the real EE tests all 64 (z < 10^7 anyway)
            if (br64(z) >= 0)
                zd = dcall1(0x1F6AA8u, z);
            else
            {
                zd = dcall1(0x1F6AA8u, (z & 1) | (z >> 1));
                zd = dcall(kAdd, zd, zd);
            }
            rv = dcall(kAdd, rv, zd);
        }
        bd0 = 0;
        if (static_cast<int32_t>(nd) < 16)
        {
            if (e == 0)
                goto ret;
            if (e > 0)
            {
                if (e < 23)
                {
                    rv = dcall(kMul, g.ld64(tens + static_cast<uint32_t>(static_cast<int32_t>(e)) * 8), rv);
                    goto ret;
                }
                const int32_t room = 15 - static_cast<int32_t>(nd);
                if (!(room + 22 < e)) // a few more digits: exact anyway
                {
                    e -= room;
                    rv = dcall(kMul, g.ld64(tens + static_cast<uint32_t>(room) * 8), rv);
                    rv = dcall(kMul, g.ld64(tens + static_cast<uint32_t>(static_cast<int32_t>(e)) * 8), rv);
                    goto ret;
                }
            }
            else if (e >= -22)
            {
                rv = dcall(kDiv, rv, g.ld64(tens - static_cast<uint32_t>(static_cast<int32_t>(e)) * 8));
                goto ret;
            }
        }
        e1 += static_cast<int32_t>(nd - k);
        // scale by 10^e1 in steps
        if (e1 > 0)
        {
            if (const uint32_t i0 = e1 & 15)
                rv = dcall(kMul, g.ld64(tens + i0 * 8), rv);
            e1 &= ~15;
            if (e1)
            {
                if (e1 > 308)
                    goto ovfl;
                e1 >>= 4;
                uint32_t j = 0;
                if (e1)
                {
                    for (; e1 > 1; ++j, e1 >>= 1)
                        if (e1 & 1)
                            rv = dcall(kMul, g.ld64(bigtens + j * 8), rv);
                    // the last multiplication could overflow: scale down by 2^-848 first
                    rv = withHi(rv, hi(rv) + 0xFCB00000u);
                    rv = dcall(kMul, g.ld64(bigtens + j * 8), rv);
                    const uint32_t ze = hi(rv) & 0x7FF00000u;
                    if (ze > 0x7CA00000u)
                        goto ovfl;
                    if (ze > 0x7C900000u)
                        rv = kBig; // the largest number
                    else
                        rv = withHi(rv, hi(rv) + 0x03500000u);
                }
            }
        }
        else if (e1 < 0)
        {
            e1 = -e1;
            if (const uint32_t i0 = e1 & 15)
                rv = dcall(kDiv, rv, g.ld64(tens + i0 * 8));
            e1 &= ~15;
            if (e1)
            {
                e1 >>= 4;
                if (e1 >= 32)
                    goto undfl;
                uint32_t j = 0;
                for (; e1 > 1; ++j, e1 >>= 1)
                    if (e1 & 1)
                        rv = dcall(kMul, g.ld64(tinytens + j * 8), rv);
                const uint64_t t = g.ld64(tinytens + j * 8), rv0 = rv;
                rv = dcall(kMul, t, rv);
                if (!dcmp(rv, 0))
                {
                    rv = dcall(kAdd, rv0, rv0);
                    rv = dcall(kMul, t, rv);
                    if (!dcmp(rv, 0))
                        goto undfl;
                    rv = 1; // the smallest denormal
                }
            }
        }
    }
    // now the hard part: adjust rv against the exact value with Bigints
    bd0 = jal(rdram, ctx, runtime, 0x31FFD8u, {ptr, s0, nd0, nd, static_cast<uint32_t>(y)}); // s2b
    for (;;)
    {
        bd = jal(rdram, ctx, runtime, 0x31FDF0u, {ptr, g.ld32(bd0 + 4)}); // Balloc(k)
        jal(rdram, ctx, runtime, 0x1D7F70u, {bd + 0xC, bd0 + 0xC, g.ld32(bd0 + 0x10) * 4 + 8}); // Bcopy
        setReg(ctx, 4, ptr);
        setReg64(ctx, 5, rv);
        setReg(ctx, 6, bbeP);
        setReg(ctx, 7, bbbitsP);
        bb = jal(rdram, ctx, runtime, 0x320B48u); // d2b(rv, &bbe, &bbbits)
        bs = jal(rdram, ctx, runtime, 0x320258u, {ptr, 1}); // i2b
        int32_t bb2, bb5, bd2, bd5, bs2;
        // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bltz on e (64-bit) tests only its low 32 bits here; the real EE tests all 64 (e fits in 32)
        if (br64(e) >= 0)
        {
            bb2 = bb5 = 0;
            bd2 = bd5 = static_cast<int32_t>(e);
        }
        else
        {
            bb2 = bb5 = -static_cast<int32_t>(e);
            bd2 = bd5 = 0;
        }
        // 32-bit sums that wrap like the EE's addu / subu (not undefined C++ overflow)
        auto add = [](int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) + static_cast<uint32_t>(b)); };
        auto sub = [](int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) - static_cast<uint32_t>(b)); };
        const int32_t bbe = static_cast<int32_t>(g.ld32(bbeP));
        if (bbe >= 0)
            bb2 = add(bb2, bbe);
        else
            bd2 = sub(bd2, bbe);
        const int32_t bbbits = static_cast<int32_t>(g.ld32(bbbitsP));
        bs2 = bb2;
        const int32_t j0 = sub(add(bbe, bbbits), 1) < -1022 ? add(bbe, 1075) : sub(54, bbbits);
        bd2 = add(bd2, j0);
        bb2 = add(bb2, j0);
        i = bb2 < bd2 ? bb2 : bd2;
        if (bs2 < i)
            i = bs2;
        if (i > 0)
        {
            bs2 = sub(bs2, i);
            bb2 = sub(bb2, i);
            bd2 = sub(bd2, i);
        }
        if (bb5 > 0)
        {
            bs = jal(rdram, ctx, runtime, kPow5, {ptr, bs, static_cast<uint32_t>(bb5)});
            const uint32_t bb1 = jal(rdram, ctx, runtime, 0x320290u, {ptr, bs, bb}); // mult
            const uint32_t old = bb;
            bb = bb1;
            jal(rdram, ctx, runtime, kBfree, {ptr, old});
        }
        if (bb2 > 0)
            bb = jal(rdram, ctx, runtime, kLshift, {ptr, bb, static_cast<uint32_t>(bb2)});
        if (bd5 > 0)
            bd = jal(rdram, ctx, runtime, kPow5, {ptr, bd, static_cast<uint32_t>(bd5)});
        if (bd2 > 0)
            bd = jal(rdram, ctx, runtime, kLshift, {ptr, bd, static_cast<uint32_t>(bd2)});
        if (bs2 > 0)
            bs = jal(rdram, ctx, runtime, kLshift, {ptr, bs, static_cast<uint32_t>(bs2)});
        delta = jal(rdram, ctx, runtime, 0x320758u, {ptr, bb, bd}); // diff
        dsign = g.ld32(delta + 0xC);
        g.st32(delta + 0xC, 0);
        i = static_cast<int32_t>(jal(rdram, ctx, runtime, kCmpB, {delta, bs}));
        if (i < 0)
        {
            // less than half an ulp off: done, unless the mantissa is a power of two
            if (dsign || (rv & kFrac))
                goto break_loop;
            delta = jal(rdram, ctx, runtime, kLshift, {ptr, delta, 1});
            if (static_cast<int32_t>(jal(rdram, ctx, runtime, kCmpB, {delta, bs})) > 0)
                goto drop_down;
            goto break_loop;
        }
        if (i == 0)
        {
            // exactly half-way between two doubles
            if (dsign)
            {
                if ((rv & kFrac) == kFrac)
                {
                    rv = static_cast<uint64_t>((hi(rv) & 0x7FF00000u) + 0x00100000ull) << 32; // the next power of two
                    goto break_loop;
                }
            }
            else if (!(rv & kFrac))
            {
            drop_down: // the largest double below the power of two
                rv = (static_cast<uint64_t>((hi(rv) & 0x7FF00000u) + 0xFFF00000u) << 32) | 0x000FFFFF00000000ull | kLow32;
                goto break_loop;
            }
            if (!(rv & 1))
                goto break_loop;
            setReg(ctx, 5, bb); // a1 still holds bb (loaded for the Bfree on the way out); ulp is seen to read it
            if (dsign)
                rv = dcall(kAdd, dcall1(kUlp, rv), rv);
            else
            {
                rv = dcall(kSub, rv, dcall1(kUlp, rv));
                if (!dcmp(rv, 0))
                    goto undfl;
            }
            goto break_loop;
        }
        jal(rdram, ctx, runtime, 0x320CC8u, {delta, bs}); // ratio (a double)
        aadj = reg64(ctx, 2);
        if (dcmp(aadj, 0x4000000000000000ull) <= 0)
        {
            if (dsign)
                aadj = aadj1 = kOne;
            else if (rv & kFrac)
            {
                if (rv == 1)
                    goto undfl;
                aadj = kOne;
                aadj1 = 0xBFF0000000000000ull; // -1.0
            }
            else
            {
                if (dcmp(aadj, kOne) < 0)
                    aadj = kHalf;
                else
                    aadj = dcall(kMul, aadj, kHalf);
                aadj1 = dcall(kSub, 0, aadj);
            }
        }
        else
        {
            aadj = dcall(kMul, aadj, kHalf);
            aadj1 = aadj;
            if (!dsign)
                aadj1 = dcall(kSub, 0, aadj);
        }
        y = static_cast<int32_t>(hi(rv) & 0x7FF00000u);
        if (static_cast<uint32_t>(y) == 0x7FE00000u)
        {
            // check for overflow
            const uint64_t rv0 = rv;
            rv = withHi(rv, hi(rv) + 0xFCB00000u);
            const uint64_t adj = dcall(kMul, aadj1, dcall1(kUlp, rv));
            rv = dcall(kAdd, adj, rv);
            if ((hi(rv) & 0x7FF00000u) > 0x7C9FFFFFu)
            {
                if (rv0 == kBig)
                    goto ovfl;
                rv = kBig;
                goto cont;
            }
            rv = withHi(rv, hi(rv) + 0x03500000u);
        }
        else
        {
            if (static_cast<uint32_t>(y) <= 0x03400000u && dcmp(aadj, kOne) >= 0)
            {
                aadj1 = dcall1(0x1F7C40u, sext(static_cast<uint32_t>(dcall1(0x1F7CF8u, dcall(kAdd, aadj, kHalf)))));
                if (!dsign)
                    aadj1 = dcall(kSub, 0, aadj1);
            }
            const uint64_t adj = dcall(kMul, aadj1, dcall1(kUlp, rv));
            rv = dcall(kAdd, adj, rv);
        }
        if (static_cast<uint32_t>(y) == (hi(rv) & 0x7FF00000u))
        {
            // can we stop now?
            aadj = dcall(kSub, aadj, dcall1(0x1F6AA8u, dcall1(0x3291D0u, aadj)));
            if (dsign || (rv & kFrac))
            {
                if (dcmp(aadj, 0x3FDFFFFF94A03595ull) < 0) // 0.4999999
                    goto break_loop;
                if (dcmp(aadj, 0x3FE0000035AFE535ull) > 0) // 0.5000001
                    goto break_loop;
            }
            else if (dcmp(aadj, 0x3FCFFFFF94A03595ull) < 0) // 0.4999999 / 2
                goto break_loop;
        }
    cont:
        jal(rdram, ctx, runtime, kBfree, {ptr, bb});
        jal(rdram, ctx, runtime, kBfree, {ptr, bd});
        jal(rdram, ctx, runtime, kBfree, {ptr, bs});
        jal(rdram, ctx, runtime, kBfree, {ptr, delta});
    }
    ovfl:
    g.st32(ptr, 34); // ERANGE
    rv = g.ld64(0x6B2348u); // HUGE_VAL
    if (bd0)
        goto break_loop;
    goto ret;
    undfl:
    g.st32(ptr, 34);
    rv = 0;
    if (!bd0)
        goto ret;
    break_loop:
    jal(rdram, ctx, runtime, kBfree, {ptr, bb});
    jal(rdram, ctx, runtime, kBfree, {ptr, bd});
    jal(rdram, ctx, runtime, kBfree, {ptr, bs});
    jal(rdram, ctx, runtime, kBfree, {ptr, bd0});
    jal(rdram, ctx, runtime, kBfree, {ptr, delta});
    ret:
    if (se)
        g.st32(se, s);
    if (sign)
        rv = dcall(kSub, 0, rv);
    setReg64(ctx, 2, rv);
    retVoid(ctx);
}
} // namespace fn_003160c0

// ===== 0x316FB8 Call3160C0WithReent (was 00316fb8_Call3160C0WithReent.cpp) =====
// 0x316FB8 Call3160C0WithReent (a, b): returns 0x3160C0(reent at 0x686CCC, a, b)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00316fb8 {
PS2X_DECOMP(0x316FB8, Call3160C0WithReent, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    (static_cast<void>(jal(rdram, ctx, runtime, 0x3160C0u, {g.ld32(0x686CCCu), arg(ctx, 0), arg(ctx, 1)})), retVoid(ctx));
}
} // namespace fn_00316fb8

// ===== 0x316FF0 _strtoul_r (was 00316ff0__strtoul_r.cpp) =====
// 0x316FF0 _strtoul_r (reent, nptr, endptr, base) (newlib, 64-bit unsigned long; __udivdi3 0x1F6C28, __umoddi3 0x3299C8, __muldi3 0x1F9390,
// ctype table 0x6B11D1): skips spaces, takes a sign and a 0x prefix (base 0 or 16; base 0 is then 8 for a leading 0,
// else 10), adds up the digits; an overflow gives ULONG_MAX and errno (reent +0) = ERANGE; a minus sign negates; *endptr
// = the first unused character (nptr when there were no digits); returns the value
#include "decomp_d.h"
namespace fn_00316ff0 {
PS2X_DECOMP(0x316FF0, _strtoul_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t reent = arg(ctx, 0), nptr = arg(ctx, 1);
    const uint64_t endptr = reg64(ctx, 6);
    uint64_t base = reg64(ctx, 7);
    g.st32(frame.at(0), reent);
    g.st32(frame.at(4), nptr);
    g.st32(frame.at(8), 0);
    auto call = [&](uint32_t fn, uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    const uint32_t ctype = 0x6B11D1u; // _ctype_ + 1
    auto next = [&](uint32_t at) { return static_cast<int64_t>(static_cast<int8_t>(g.ld8(at))); };
    uint32_t s = nptr;
    int64_t c;
    do
    {
        c = next(s);
        ++s;
    } while (g.ld8(ctype + static_cast<uint32_t>(c)) & 8);
    if (c == '-')
    {
        c = next(s);
        ++s;
        g.st32(frame.at(8), 1);
    }
    else if (c == '+')
    {
        c = next(s);
        ++s;
    }
    if ((base == 0 || base == 16) && c == '0' && (next(s) == 'x' || next(s) == 'X'))
    {
        c = next(s + 1);
        s += 2;
        base = 16;
    }
    if (base == 0)
        base = c == '0' ? 8 : 10;
    const uint64_t cutoff = call(0x1F6C28u, ~0ull, base);
    const int64_t cutlim = static_cast<int32_t>(call(0x3299C8u, ~0ull, base));
    uint64_t acc = 0;
    int64_t any = 0;
    for (;;)
    {
        const uint8_t kind = g.ld8(ctype + static_cast<uint32_t>(c));
        if (kind & 4)
            c = static_cast<int32_t>(c - '0');
        else if (kind & 3)
            c = static_cast<int32_t>((kind & 1) ? c - 0x37 : c - 0x57); // 'A' - 10 or 'a' - 10
        else
            break;
        if (!(c < static_cast<int64_t>(base)))
            break;
        if (any < 0 || cutoff < acc || (acc == cutoff && cutlim < c))
            any = -1;
        else
        {
            any = 1;
            acc = call(0x1F9390u, acc, base) + static_cast<uint64_t>(c);
        }
        c = next(s);
        ++s;
    }
    if (any < 0)
    {
        acc = ~0ull;
        g.st32(g.ld32(frame.at(0)), 0x22); // ERANGE
    }
    else if (g.ld32(frame.at(8)) != 0)
        acc = 0 - acc;
    if (endptr != 0)
        g.st32(static_cast<uint32_t>(endptr), any != 0 ? s - 1 : g.ld32(frame.at(4)));
    setReg64(ctx, 2, acc);
    retVoid(ctx);
}
} // namespace fn_00316ff0

// ===== 0x317200 ReentWrapper316FF0 (was 00317200_ReentWrapper316FF0.cpp) =====
// 0x317200 ReentWrapper316FF0 (a, b, c): newlib's plain wrapper of a reentrant call: returns 0x316FF0(_impure_ptr (the word at 0x686CCC), a, b, c)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00317200 {
PS2X_DECOMP(0x317200, ReentWrapper316FF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    const uint32_t reent = g.ld32(0x686CCCu);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x316FF0u, {reent, a, b, c})), retVoid(ctx));
}
} // namespace fn_00317200

// ===== 0x317238 index (was 00317238_index.cpp) =====
// 0x317238 index (s, c): newlib's index(), which is strchr (0x3126DC) with the same arguments
#include "decomp_d.h"
namespace fn_00317238 {
PS2X_DECOMP(0x317238, index, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x3126DCu);
    retVoid(ctx);
}
} // namespace fn_00317238

// ===== 0x317258 strcasecmp (was 00317258_strcasecmp.cpp) =====
// 0x317258 strcasecmp (a, b): newlib's strcasecmp: tolower (0x31E6E8) of the signed chars until they differ or a ends; the
// result is tolower of the two unsigned bytes where it stopped, subtracted
#include "decomp_d.h"
namespace fn_00317258 {
PS2X_DECOMP(0x317258, strcasecmp, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    auto sb = [&](uint32_t p) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(p)))); };
    for (;;)
    {
        const uint32_t c = sb(a);
        if (c == 0)
            break;
        jal(rdram, ctx, runtime, 0x31E6E8u, {c});
        const uint64_t la = reg64(ctx, 2);
        jal(rdram, ctx, runtime, 0x31E6E8u, {sb(b)});
        if (la != reg64(ctx, 2))
            break;
        ++a;
        ++b;
    }
    const uint32_t ra = jal(rdram, ctx, runtime, 0x31E6E8u, {g.ld8(a)});
    const uint32_t rb = jal(rdram, ctx, runtime, 0x31E6E8u, {g.ld8(b)});
    ret(ctx, ra - rb);
}
} // namespace fn_00317258

// ===== 0x3172D8 strlwr (was 003172d8_strlwr.cpp) =====
// 0x3172D8 strlwr (s): newlib's strlwr: every upper-case (ctype bit 1) char (newlib ctype table 0x6B11D1, indexed by the
// signed char) goes through tolower (0x31E6E8); returns s
#include "decomp_d.h"
namespace fn_003172d8 {
PS2X_DECOMP(0x3172D8, strlwr, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    for (uint32_t p = s; g.ld8(p) != 0; ++p)
    {
        const uint32_t c = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(p))));
        if ((g.ld8(c + 0x6B11D1u) & 1u) != 0)
            g.st8(p, static_cast<uint8_t>(jal(rdram, ctx, runtime, 0x31E6E8u, {c})));
    }
    ret(ctx, s);
}
} // namespace fn_003172d8

// ===== 0x317358 strncasecmp (was 00317358_strncasecmp.cpp) =====
// 0x317358 strncasecmp (a, b, n): newlib's strncasecmp with tolower (0x31E6E8) on the signed chars while comparing; the final
// difference is tolower of the two unsigned bytes where it stopped
#include "decomp_d.h"
namespace fn_00317358 {
PS2X_DECOMP(0x317358, strncasecmp, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    if (reg64(ctx, 6) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t n = arg(ctx, 2);
    auto sb = [&](uint32_t p) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(p)))); };
    for (bool first = true;; first = false)
    {
        if (!first)
            ++b;
        if (--n == 0xFFFFFFFFu)
            break;
        const uint32_t ca = jal(rdram, ctx, runtime, 0x31E6E8u, {sb(a)});
        const uint32_t cb = jal(rdram, ctx, runtime, 0x31E6E8u, {sb(b)});
        if (ca != cb || n == 0 || g.ld8(a) == 0 || g.ld8(b) == 0)
            break;
        ++a;
    }
    const uint32_t ra = jal(rdram, ctx, runtime, 0x31E6E8u, {g.ld8(a)});
    const uint32_t rb = jal(rdram, ctx, runtime, 0x31E6E8u, {g.ld8(b)});
    ret(ctx, ra - rb);
}
} // namespace fn_00317358

// ===== 0x317420 strrchr (was 00317420_strrchr.cpp) =====
// 0x317420 strrchr(s, c): the address of the last character c in the string (c = 0: its ending 0), or 0. newlib's.
#include "ps2x_decomp.h"
namespace fn_00317420 {
PS2X_DECOMP(0x317420, strrchr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t s = arg(ctx, 0), last = 0;
    const int8_t c = static_cast<int8_t>(arg(ctx, 1));
    for (; g.ld8(s) != 0; ++s)
        if (static_cast<int8_t>(g.ld8(s)) == c)
            last = s;
    ret(ctx, c == 0 ? s : last);
}
} // namespace fn_00317420

// ===== 0x317470 strstr (was 00317470_strstr.cpp) =====
// 0x317470 strstr (s, find): newlib strstr: the first place in s where the string find starts (s itself when find is empty), or 0
#include "decomp_d.h"
namespace fn_00317470 {
PS2X_DECOMP(0x317470, strstr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t s = reg64(ctx, 4);
    const uint32_t find = arg(ctx, 1);
    auto at = [&](uint32_t a) { return static_cast<int8_t>(g.ld8(a)); };
    if (at(static_cast<uint32_t>(s)) == 0)
    {
        setReg64(ctx, 2, at(find) == 0 ? s : 0);
        retVoid(ctx);
        return;
    }
    for (;;)
    {
        const int8_t first = at(find);
        if (first == 0)
            break;
        if (at(static_cast<uint32_t>(s)) == first)
        {
            uint32_t i = 1;
            while (at(find + i) != 0 && at(find + i) == at(static_cast<uint32_t>(s) + i))
                ++i;
            if (at(find + i) == 0)
                break;
        }
        s = sext(static_cast<uint32_t>(s) + 1);
        if (at(static_cast<uint32_t>(s)) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    setReg64(ctx, 2, s);
    retVoid(ctx);
}
} // namespace fn_00317470
