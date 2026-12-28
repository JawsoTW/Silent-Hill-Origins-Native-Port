// Hand-written game functions 0x220220 to 0x2260A8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x220220 DecodeRows220220
//   0x2202D8 VcallTable1B0Slot4
//   0x220310 JpegIdctFloat_220310
//   0x220820 JpegIdctFast_220820
//   0x220DE8 JpegIdctSlow_220DE8
//   0x221638 JpegIdct4x4_221638
//   0x221BD8 JpegIdct2x2_221BD8
//   0x221F10 StoreIndexedByte144
//   0x221F50 Adler32_221F50
//   0x2222B0 Crc32_2222B0
//   0x222738 CallIfSecond2222B0
//   0x222768 InflateFast222768
//   0x222D28 BoundsOfPoints
//   0x222E18 SetBothVectors
//   0x222E58 PrintTo5C0400
//   0x222EA0 FreeDataIfOwned
//   0x222EF0 FrameListStreamRead222EF0
//   0x223240 RwTextureRegisterPluginStream
//   0x223278 RwTextureStreamGetSize
//   0x2232D8 TextureStreamWrite2232D8
//   0x2233D0 TextureStreamRead2233D0
//   0x223630 DestroyTextureCallback223630
//   0x223658 TexDictionaryStreamRead223658
//   0x223938 SetDepthScale
//   0x2239E8 BuildViewFrustum
//   0x2242D0 BuildTexProjection2242D0
//   0x2244A8 BuildPerspClipPlanes2244A8
//   0x224A00 BuildTexProjectionB224A00
//   0x224BD8 DestroyByKindFull
//   0x224C48 DestroyByKindThenClear
//   0x224CA0 CallEngine70AndReset
//   0x224CF8 SetCurrentCameraAndStart
//   0x224D58 ReleaseEngineSlot224D58
//   0x224DD8 OpenFreeListPlugin224DD8
//   0x224E68 RwCameraEndUpdate
//   0x224E88 RwCameraBeginUpdate
//   0x224EA8 RwCameraSetViewOffset
//   0x224EF0 RwCameraSetNearClipPlane
//   0x224F30 RwCameraSetFarClipPlane
//   0x224F70 SphereInFrustum
//   0x225070 RwCameraClear
//   0x2250A8 RwCameraShowRaster
//   0x2250D8 RwCameraSetProjection
//   0x225158 RwCameraSetViewWindow
//   0x2251C0 PrintTo5C02D0
//   0x225210 RwCameraDestroy
//   0x225270 CreateObject225270
//   0x225388 RegisterEnginePlugins225388
//   0x225578 MallocWordSize225578
//   0x2255A0 FreeSecondReturnFirst
//   0x2255D8 EngineOpenDevice
//   0x225678 DeviceSystemRequest225678
//   0x225780 GpWord7C54_225780
//   0x225788 Return37002
//   0x225798 RwEngineRegisterPlugin
//   0x2257D8 RwEngineGetPluginOffset
//   0x225800 RwEngineGetNumSubSystems
//   0x225840 Query225678TypeE
//   0x225890 RwEngineSetSubSystem
//   0x2258C8 RwEngineGetNumVideoModes
//   0x225908 RwEngineGetVideoModeInfo
//   0x225950 RwEngineGetCurrentVideoMode
//   0x225990 Query225678Type7
//   0x2259E8 RwEngineStop
//   0x225A70 StartEngine225A70
//   0x225B20 RwEngineClose
//   0x225B80 EngineOpen
//   0x225C50 RwEngineTerm
//   0x225C98 EngineInit225C98
//   0x225DD0 SetGpPair7C50
//   0x225DE0 CreateImageFreeList
//   0x225E78 ReleaseEngineSlot225E78
//   0x225EF0 RwSetHierarchyRoot
//   0x225F50 RwFrameCloneHierarchy225F50
//   0x2260A8 RwFrameCloneHierarchy

// ===== 0x220220 DecodeRows220220 (was 00220220_DecodeRows220220.cpp) =====
// 0x220220 DecodeRows220220(codec, out, outIndex, outLimit): codec's state is at +0x1A8. When the state is not yet
// primed (+0x30 == 0), runs the input step codec->+0x1AC->+0xC(codec, state + 8); if that gives 0 it returns 1,
// else marks the state primed. Then runs the decode step codec->+0x1B0->+4(codec, state + 8, state + 0x34,
// codec +0x13C, out, outIndex, outLimit) and, once state +0x34 has reached codec +0x13C, clears +0x34 and +0x30.
// Returns 1 while rows remain (state +0x34 < codec +0x13C, compared as 64-bit sign-extended words), else 0.
#include "ps2x_decomp.h"
namespace fn_00220220 {
PS2X_DECOMP(0x220220, DecodeRows220220, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60);
    const uint32_t codec = arg(ctx, 0);
    const uint64_t out = reg64(ctx, 5), index = reg64(ctx, 6), limit = reg64(ctx, 7);
    const uint32_t state = g.ld32(codec + 0x1A8);
    if (g.ld32(state + 0x30) == 0)
    {
        const uint32_t input = g.ld32(codec + 0x1AC);
        setReg(ctx, 3, input);
        call(rdram, ctx, runtime, g.ld32(input + 0xC), {codec, state + 8});
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 1);
        g.st32(state + 0x30, 1);
    }
    const uint32_t rows = g.ld32(codec + 0x13C);
    const uint32_t step = g.ld32(codec + 0x1B0);
    const uint32_t fn = g.ld32(step + 4);
    setReg(ctx, 3, fn);
    setReg64(ctx, 8, out);
    setReg64(ctx, 9, index);
    setReg64(ctx, 10, limit);
    call(rdram, ctx, runtime, fn, {codec, state + 8, state + 0x34, rows});
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    if (sx(g.ld32(state + 0x34)) < sx(rows))
        return ret(ctx, 1);
    g.st32(state + 0x34, 0);
    g.st32(state + 0x30, 0);
    return ret(ctx, 0);
}
} // namespace fn_00220220

// ===== 0x2202D8 VcallTable1B0Slot4 (was 002202d8_VcallTable1B0Slot4.cpp) =====
// 0x2202D8 VcallTable1B0Slot4(obj, a, b, c): calls the function in slot 1 of the table at obj + 0x1B0 as
// fn(obj, 0, 0, 0) with a / b / c in t0 / t1 / t2.
#include "ps2x_decomp.h"
namespace fn_002202d8 {
PS2X_DECOMP(0x2202D8, VcallTable1B0Slot4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t table = g.ld32(arg(ctx, 0) + 0x1B0u);
    const uint32_t fn = g.ld32(table + 4u);
    setReg64(ctx, 8, reg64(ctx, 5));
    setReg64(ctx, 9, reg64(ctx, 6));
    setReg64(ctx, 10, reg64(ctx, 7));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    setReg(ctx, 2, table);
    setReg(ctx, 3, fn);
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002202d8

// ===== 0x220310 JpegIdctFloat_220310 (was 00220310_JpegIdctFloat_220310.cpp) =====
// 0x220310 JpegIdctFloat_220310(cinfo, compptr, coefs, output_buf, output_col): libjpeg's jpeg_idct_float
// (jidctflt.c), the 8x8 inverse DCT in floats. Pass 1 dequantizes each column (coefficient as a float * the
// component's float multiplier, at compptr +0x50) into an 8x8 float workspace on the stack (a column with only a DC
// term fills its column with that value); pass 2 does the rows without that shortcut, each output byte being
// range_limit[(__fixsfdi(x) + 4) >> 3 & 0x3FF] (0x329230 __fixsfdi, the table at cinfo +0x144, + 0x80). Constants
// 1.414213562, 1.847759065, -2.613125930, 1.082392200.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00220310 {
PS2X_DECOMP(0x220310, JpegIdctFloat_220310, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x1C0);
    static const uint32_t kSave[6] = {0x160, 0x150, 0x140, 0x130, 0x120, 0x110}; // s0-s5
    for (int i = 0; i < 6; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x100), reg64(ctx, 31));
    for (int i = 0; i < 9; ++i) // f20-f28
        g.stf(frame.at(0x170u + 8u * i), ctx->f[20 + i]);
    const uint32_t sp = frame.at(0);
    auto set = [&](int n, uint64_t v) { setReg64(ctx, n, v); };
    auto s16 = [](uint32_t v) { return static_cast<int32_t>(static_cast<int16_t>(v)); };
    const float kSqrt2 = fbits(0x3FB504F3u), k1847 = fbits(0x3FEC835Eu), kM2613 = fbits(0xC0273D75u),
                k1082 = fbits(0x3F8A8BD4u);
    float* f = ctx->f;
    f[16] = kSqrt2;
    const uint64_t outBuf = reg64(ctx, 7);
    set(16, outBuf);
    set(21, reg64(ctx, 8));
    set(8, reg64(ctx, 6));
    const uint32_t rangeLimit = g.ld32(reg(ctx, 4) + 0x144u) + 0x80u;
    set(18, sext(rangeLimit));
    uint32_t quant = g.ld32(reg(ctx, 5) + 0x50u);

    // pass 1: the columns
    uint32_t ws = sp;
    for (int32_t ctr = 8; ctr > 0; --ctr)
    {
        const uint32_t in = reg(ctx, 8);
        uint32_t c[8];
        for (int k = 0; k < 8; ++k)
            c[k] = g.ld16(in + 0x10u * k);
        set(4, c[1]);
        set(9, c[2]);
        set(5, c[3]);
        set(11, c[4]);
        set(6, c[5]);
        set(7, c[7]);
        if ((c[1] | c[2] | c[3] | c[4] | c[5] | c[6] | c[7]) == 0)
        {
            // only the DC term
            f[1] = g.ldf(quant);
            f[0] = mul_s(cvtsw(s16(c[0])), f[1]);
            for (uint32_t r = 0; r < 8; ++r)
                g.stf(ws + 0x20u * r, f[0]);
            set(2, sext(static_cast<uint32_t>(s16(c[0]))));
            set(3, 0);
        }
        else
        {
            auto dq = [&](int k) { return mul_s(cvtsw(s16(c[k])), g.ldf(quant + 0x20u * k)); };
            // even part
            const float e0 = dq(0), e1 = dq(2), e2 = dq(4), e3 = dq(6);
            const float tmp10 = add_s(e0, e2), tmp11 = sub_s(e0, e2), tmp13 = add_s(e1, e3);
            const float tmp12 = sub_s(mul_s(sub_s(e1, e3), kSqrt2), tmp13);
            const float t0 = add_s(tmp10, tmp13), t3 = sub_s(tmp10, tmp13), t1 = add_s(tmp11, tmp12),
                        t2 = sub_s(tmp11, tmp12);
            // odd part
            const float o4 = dq(1), o5 = dq(3), o6 = dq(5), o7 = dq(7);
            const float z13 = add_s(o6, o5), z10 = sub_s(o6, o5), z11 = add_s(o4, o7), z12 = sub_s(o4, o7);
            const float t7 = add_s(z11, z13);
            const float z5 = mul_s(add_s(z10, z12), k1847);
            const float oddTmp10 = sub_s(mul_s(z12, k1082), z5), oddTmp12 = add_s(mul_s(z10, kM2613), z5);
            const float t6 = sub_s(oddTmp12, t7);
            const float oddTmp11 = mul_s(sub_s(z11, z13), kSqrt2);
            const float t5 = sub_s(oddTmp11, t6), t4 = add_s(oddTmp10, t5);
            const float out[8] = {add_s(t0, t7), add_s(t1, t6), add_s(t2, t5), sub_s(t3, t4),
                                  add_s(t3, t4), sub_s(t2, t5), sub_s(t1, t6), sub_s(t0, t7)};
            for (uint32_t r = 0; r < 8; ++r)
                g.stf(ws + 0x20u * r, out[r]);
            f[0] = out[4];
            f[1] = out[2];
            f[2] = out[5];
            f[3] = out[0];
            f[4] = out[3];
            f[5] = out[1];
            f[6] = oddTmp10;
            f[7] = z11;
            f[8] = cvtsw(s16(c[5]));
            f[9] = cvtsw(s16(c[7]));
            f[10] = oddTmp12;
            f[11] = oddTmp11;
            f[12] = z13;
            f[13] = z10;
            f[14] = tmp13;
            f[15] = z12;
            f[20] = t0;
            f[21] = t7;
            f[22] = t6;
            f[23] = t5;
            f[24] = t1;
            f[25] = t2;
            f[26] = t4;
            f[27] = t3;
            set(2, sext(static_cast<uint32_t>(s16(c[4]))));
            set(3, sext(static_cast<uint32_t>(s16(c[0]))));
            for (int k : {1, 3, 5, 7})
                set(4 + (k - 1) / 2, sext(static_cast<uint32_t>(s16(c[k]))));
        }
        set(8, sext(in + 2u));
        quant += 4u;
        set(10, sext(quant));
        set(20, static_cast<uint32_t>(ctr - 1));
        ws += 4u;
        set(17, ws);
    }

    // pass 2: the rows
    f[28] = kSqrt2;
    uint64_t rowPtr = outBuf;
    ws = sp;
    for (int32_t ctr = 6; ctr >= -1; --ctr)
    {
        set(20, sext(static_cast<uint32_t>(ctr)));
        float w[8];
        for (int k = 0; k < 8; ++k)
            w[k] = g.ldf(ws + 4u * k);
        // even part
        const float tmp10 = add_s(w[0], w[4]), tmp11 = sub_s(w[0], w[4]), tmp13 = add_s(w[2], w[6]);
        const float diff = mul_s(sub_s(w[2], w[6]), f[28]);
        const float tmp12 = sub_s(diff, tmp13);
        const float t0 = add_s(tmp10, tmp13), t3 = sub_s(tmp10, tmp13), t1 = add_s(tmp11, tmp12),
                    t2 = sub_s(tmp11, tmp12);
        // odd part
        const float z13 = add_s(w[5], w[3]), z10 = sub_s(w[5], w[3]), z11 = add_s(w[1], w[7]), z12 = sub_s(w[1], w[7]);
        const float t7 = add_s(z11, z13);
        const float z5 = mul_s(add_s(z10, z12), k1847);
        const float mz10 = mul_s(z10, kM2613), mz12 = mul_s(z12, k1082);
        const float oddTmp12 = add_s(mz10, z5), oddTmp10 = sub_s(mz12, z5);
        const float t6 = sub_s(oddTmp12, t7);
        const float zd = sub_s(z11, z13);
        const float oddTmp11 = mul_s(zd, f[28]);
        const float t5 = sub_s(oddTmp11, t6), t4 = add_s(oddTmp10, t5);
        const uint32_t out = g.ld32(static_cast<uint32_t>(rowPtr)) + reg(ctx, 21);
        set(16, sext(out));
        rowPtr = sext(static_cast<uint32_t>(rowPtr) + 4u);
        set(19, rowPtr);
        ws += 0x20u;
        set(17, ws);
        f[0] = mz10;
        f[1] = zd;
        f[2] = diff;
        f[3] = mz12;
        f[4] = w[5];
        f[5] = z5;
        f[6] = oddTmp10;
        f[7] = z11;
        f[8] = w[4];
        f[9] = w[0];
        f[10] = oddTmp12;
        f[11] = oddTmp11;
        f[13] = z10;
        f[14] = tmp13;
        f[15] = z12;
        f[20] = t0;
        f[21] = t7;
        f[22] = t6;
        f[23] = t5;
        f[24] = t1;
        f[25] = t2;
        f[26] = t4;
        f[27] = t3;
        // each byte is stored just before the next value is converted
        const struct { float v; uint32_t at; } bytes[8] = {
            {add_s(t0, t7), 0}, {sub_s(t0, t7), 7}, {add_s(t1, t6), 1}, {sub_s(t1, t6), 6},
            {add_s(t2, t5), 2}, {sub_s(t2, t5), 5}, {add_s(t3, t4), 4}, {sub_s(t3, t4), 3}};
        for (const auto& b : bytes)
        {
            f[12] = b.v;
            call(rdram, ctx, runtime, 0x329230u, {});
            const uint32_t i = rangeLimit + (static_cast<uint32_t>((reg64(ctx, 2) + 4u) >> 3) & 0x3FFu);
            set(2, sext(i));
            const uint8_t v = g.ld8(i);
            set(3, v);
            g.st8(out + b.at, v);
        }
    }
    for (int i = 0; i < 6; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x100)));
    for (int i = 0; i < 9; ++i)
        ctx->f[20 + i] = g.ldf(frame.at(0x170u + 8u * i));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00220310

// ===== 0x220820 JpegIdctFast_220820 (was 00220820_JpegIdctFast_220820.cpp) =====
// 0x220820 JpegIdctFast_220820(cinfo, compptr, coefs, output_buf, output_col): libjpeg's jpeg_idct_ifast
// (jidctfst.c), the fast integer 8x8 inverse DCT. Pass 1 dequantizes each column (coefficient * multiplier, the
// multipliers at compptr +0x50) into an 8x8 int workspace on the stack (a column with only a DC term fills its column
// with that value); pass 2 does the rows into eight output bytes each through the range-limit table (cinfo +0x144,
// + 0x80; index (x >> 5) & 0x3FF). MULTIPLY(v, c) is the full 64-bit product >> 8 with the constants 362
// (FIX_1_414213562), 473 (FIX_1_847759065), -669 (-FIX_2_613125930), 277 (FIX_1_082392200); everything else is
// 32-bit. A leaf: the registers the game leaves are set from the last column / row that reached them.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00220820 {
PS2X_DECOMP(0x220820, JpegIdctFast_220820, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x1B0);
    static const uint32_t kSave[9] = {0x1A0, 0x190, 0x180, 0x170, 0x160, 0x150, 0x140, 0x130, 0x120}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    const uint32_t sp = frame.at(0);
    auto set = [&](int n, uint32_t v) { setReg64(ctx, n, sext(v)); };
    auto multiply = [&](uint32_t v, int32_t c) { // the 64-bit product in hi:lo
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(v)) * c;
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint64_t>(p);
    };
    auto descale8 = [](uint64_t p) { return static_cast<uint32_t>(p >> 8); };
    auto s16 = [](uint32_t v) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(v))); };

    uint32_t coef = reg(ctx, 6);
    g.st32(sp + 0x100u, reg(ctx, 7));
    const uint32_t rangeLimit = g.ld32(reg(ctx, 4) + 0x144u) + 0x80u;
    uint32_t quant = g.ld32(reg(ctx, 5) + 0x50u);
    g.st32(sp + 0x10Cu, rangeLimit);
    g.st32(sp + 0x104u, reg(ctx, 8));
    g.st32(sp + 0x110u, 8u);

    // pass 1: the columns
    uint32_t ws = sp;
    for (;;)
    {
        uint32_t in[8];
        for (int k = 0; k < 8; ++k)
            in[k] = g.ld16(coef + 0x10u * k);
        set(8, in[1]);
        set(4, in[2]);
        set(9, in[3]);
        set(6, in[4]);
        set(10, in[5]);
        set(3, in[6]);
        set(11, in[7]);
        if ((in[1] | in[2] | in[3] | in[4] | in[5] | in[6] | in[7]) == 0)
        {
            // only the DC term
            const uint32_t q0 = g.ld32(quant);
            multiply(s16(in[0]), static_cast<int32_t>(q0));
            const uint32_t dc = static_cast<uint32_t>(ctx->lo);
            set(2, dc);
            set(3, q0);
            for (uint32_t r = 0; r < 8; ++r)
                g.st32(ws + 0x20u * r, dc);
        }
        else
        {
            uint32_t q[8];
            for (int k = 0; k < 8; ++k)
                q[k] = g.ld32(quant + 0x20u * k);
            auto dq = [&](int k) { return s16(in[k]) * q[k]; };
            // even part
            const uint32_t tmp0 = dq(0), tmp1 = dq(2), tmp2 = dq(4), tmp3 = dq(6);
            const uint32_t tmp10 = tmp0 + tmp2, tmp11 = tmp0 - tmp2, tmp13 = tmp1 + tmp3;
            const uint32_t tmp12 = descale8(multiply(tmp1 - tmp3, 362)) - tmp13;
            const uint32_t e0 = tmp10 + tmp13, e3 = tmp10 - tmp13, e1 = tmp11 + tmp12, e2 = tmp11 - tmp12;
            // odd part
            const uint32_t o4 = dq(1), o5 = dq(3), o6 = dq(5), o7 = dq(7);
            const uint32_t z13 = o6 + o5, z10 = o6 - o5, z11 = o4 + o7, z12 = o4 - o7;
            const uint32_t t7 = z11 + z13;
            const uint32_t z5 = descale8(multiply(z10 + z12, 473));
            const uint32_t t12 = descale8(multiply(z10, -669)) + z5;
            const uint32_t t10 = descale8(multiply(z12, 277)) - z5;
            const uint32_t t6 = t12 - t7;
            const uint32_t t11 = descale8(multiply(z11 - z13, 362)); // the last product left in hi:lo
            const uint32_t t5 = t11 - t6, t4 = t10 + t5;
            const uint32_t out[8] = {e0 + t7, e1 + t6, e2 + t5, e3 - t4, e3 + t4, e2 - t5, e1 - t6, e0 - t7};
            for (uint32_t r = 0; r < 8; ++r)
                g.st32(ws + 0x20u * r, out[r]);
            set(2, out[0]);
            set(4, out[2]);
            set(5, out[7]);
            set(6, out[4]);
            set(7, out[6]);
            set(8, out[5]);
            set(9, out[3]);
            set(10, z5);
            set(11, t11);
            set(12, t12);
            set(13, e0);
            set(14, z10);
            set(15, t6);
            set(24, t4);
            set(25, t5);
            set(17, t7);
            set(18, e3);
            set(19, e1);
            set(20, e2);
            set(23, tmp13);
            set(30, z13);
        }
        coef += 2u;
        set(21, coef);
        quant += 4u;
        set(22, quant);
        ws += 4u;
        set(16, ws);
        const uint32_t next = g.ld32(sp + 0x110u) - 1u;
        set(3, next);
        g.st32(sp + 0x110u, next);
        if (static_cast<int32_t>(next) <= 0)
            break;
    }

    // pass 2: the rows
    set(4, 7);
    uint32_t rowPtr = g.ld32(sp + 0x100u);
    g.st32(sp + 0x110u, 7u);
    ws = sp;
    set(16, ws);
    set(22, 0x16A);
    for (;;)
    {
        set(21, rowPtr);
        const uint32_t out = g.ld32(rowPtr) + g.ld32(sp + 0x104u);
        set(6, out);
        uint32_t w[8];
        for (int k = 0; k < 8; ++k)
            w[k] = g.ld32(ws + 4u * k);
        const uint32_t tmp13 = w[2] + w[6];
        set(8, w[2] - w[6]);
        set(23, tmp13);
        if ((w[1] | w[2] | w[3] | w[4] | w[5] | w[6] | w[7]) == 0)
        {
            const uint32_t i = g.ld32(sp + 0x10Cu) + ((static_cast<int32_t>(w[0]) >> 5) & 0x3FFu);
            const uint8_t v = g.ld8(i);
            static const uint32_t kOrder[8] = {7, 0, 1, 2, 3, 4, 5, 6};
            for (uint32_t k : kOrder)
                g.st8(out + k, v);
            set(7, w[1]);
            set(5, w[3]);
            set(11, w[4]);
            set(9, w[5]);
            set(4, w[7]);
            set(2, i);
            set(3, v);
        }
        else
        {
            // even part
            const uint32_t tmp10 = w[0] + w[4], tmp11 = w[0] - w[4];
            const uint64_t p12 = multiply(w[2] - w[6], 362);
            const uint32_t tmp12 = descale8(p12) - tmp13;
            const uint32_t e0 = tmp10 + tmp13, e3 = tmp10 - tmp13, e1 = tmp11 + tmp12, e2 = tmp11 - tmp12;
            // odd part
            const uint32_t z13 = w[5] + w[3], z10 = w[5] - w[3], z11 = w[1] + w[7], z12 = w[1] - w[7];
            g.st32(sp + 0x108u, z12);
            const uint32_t t7 = z11 + z13;
            const uint64_t p5 = multiply(z10 + z12, 473);
            const uint32_t z5 = descale8(p5);
            const uint32_t t12 = descale8(multiply(z10, -669)) + z5;
            const uint32_t t6 = t12 - t7;
            const uint32_t t11 = descale8(multiply(z11 - z13, 362));
            const uint32_t t5 = t11 - t6;
            const uint32_t t10 = descale8(multiply(g.ld32(sp + 0x108u), 277)) - z5; // the last product in hi:lo
            const uint32_t t4 = t10 + t5;
            const uint32_t table = g.ld32(sp + 0x10Cu);
            auto at = [&](uint32_t x) { return table + ((static_cast<int32_t>(x) >> 5) & 0x3FFu); };
            g.st8(out + 0u, g.ld8(at(e0 + t7)));
            g.st8(out + 7u, g.ld8(at(e0 - t7)));
            g.st8(out + 1u, g.ld8(at(e1 + t6)));
            g.st8(out + 6u, g.ld8(at(e1 - t6)));
            g.st8(out + 2u, g.ld8(at(e2 + t5)));
            g.st8(out + 5u, g.ld8(at(e2 - t5)));
            const uint8_t b4 = g.ld8(at(e3 + t4));
            g.st8(out + 4u, b4);
            const uint32_t i3 = at(e3 - t4);
            g.st8(out + 3u, g.ld8(i3));
            set(3, i3);
            set(4, b4);
            set(5, table);
            set(7, z12);
            set(8, descale8(p12));
            setReg64(ctx, 9, p5);
            set(10, z5);
            set(11, t11);
            set(12, t12);
            set(13, e0);
            set(14, z10);
            set(15, t6);
            set(24, t4);
            set(25, t5);
            set(17, t7);
            set(18, e3);
            set(19, e1);
            set(20, e2);
            set(30, z13);
        }
        ws += 0x20u;
        set(16, ws);
        rowPtr += 4u;
        set(21, rowPtr);
        const uint32_t next = g.ld32(sp + 0x110u) - 1u;
        set(2, next);
        g.st32(sp + 0x110u, next);
        if (static_cast<int32_t>(next) < 0)
            break;
    }
    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kSave[i])], 16);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00220820

// ===== 0x220DE8 JpegIdctSlow_220DE8 (was 00220de8_JpegIdctSlow_220DE8.cpp) =====
// 0x220DE8 JpegIdctSlow_220DE8(cinfo, compptr, coefs, output_buf, output_col): libjpeg's jpeg_idct_islow
// (jidctint.c), the accurate integer 8x8 inverse DCT, with 64-bit INT32 arithmetic as the game was built. Pass 1
// dequantizes each column (coefficient * multiplier, the multipliers at compptr +0x50, the pointer kept on the stack)
// into an 8x8 int workspace (a column with only a DC term fills its column with DC << 2), DESCALE by 11; pass 2 does
// the rows into eight output bytes each through the range-limit table (cinfo +0x144, + 0x80; index & 0x3FF), DESCALE
// by 18 (a row with only a DC term gives eight copies of (DC + 16) >> 5). Constants (CONST_BITS 13): 4433, 6270,
// -15137 for the even part; 9633, 2446, 16819, 25172, 12299, -7373, -20995, -16069, -3196 for the odd part. The
// game's compiler multiplies the negative ones through 0x1F9390 __muldi3 (which uses only a0/a1 and leaves
// v0/v1/a0-a2), the rest with shift-and-add sequences. The coefficient pointer (t9) is kept on the stack across the
// calls as a whole 128-bit register.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00220de8 {
PS2X_DECOMP(0x220DE8, JpegIdctSlow_220DE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x210);
    static const uint32_t kSave[9] = {0x200, 0x1F0, 0x1E0, 0x1D0, 0x1C0, 0x1B0, 0x1A0, 0x190, 0x180}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0x170), reg64(ctx, 31));
    const uint32_t sp = frame.at(0);
    auto set = [&](int n, uint64_t v) { setReg64(ctx, n, v); };
    auto low = [](int64_t p) { return sext(static_cast<uint32_t>(p)); };
    auto mult = [&](uint32_t x, uint32_t y) { // mult rd: the product in hi:lo, its low word sign-extended in rd
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return low(p);
    };
    auto s16 = [](uint32_t v) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(v))); };
    auto descale = [](uint64_t v, int shift) { // (x << (32 - shift)) >> 32: bits shift .. shift + 31, signed
        return sext(static_cast<uint32_t>((v << (32 - shift)) >> 32));
    };
    auto muldi3 = [&](uint64_t a, int32_t b) {
        set(4, a);
        set(5, sext(static_cast<uint32_t>(b)));
        call(rdram, ctx, runtime, 0x1F9390u, {});
        return reg64(ctx, 2);
    };
    auto ld64 = [&](uint32_t o) { return ld<uint64_t>(rdram, sp + o); };
    auto st64 = [&](uint32_t o, uint64_t v) { st<uint64_t>(rdram, sp + o, v); };

    set(25, reg64(ctx, 6)); // t9: the coefficients
    set(23, sp);
    g.st32(sp + 0x100u, reg(ctx, 7));
    const uint32_t rangeLimit = g.ld32(reg(ctx, 4) + 0x144u) + 0x80u;
    g.st32(sp + 0x138u, g.ld32(reg(ctx, 5) + 0x50u));
    g.st32(sp + 0x13Cu, rangeLimit);
    g.st32(sp + 0x104u, reg(ctx, 8));
    g.st32(sp + 0x140u, 8u);

    // pass 1: the columns
    uint32_t ws = sp;
    for (;;)
    {
        const uint32_t in = reg(ctx, 25);
        uint32_t c[8];
        for (int k = 0; k < 8; ++k)
            c[k] = g.ld16(in + 0x10u * k);
        g.st16(sp + 0x150u, static_cast<uint16_t>(c[1]));
        const uint32_t quant = g.ld32(sp + 0x138u);
        g.st32(sp + 0x138u, quant + 4u);
        if ((c[1] | c[2] | c[3] | c[4] | c[5] | c[6] | c[7]) == 0)
        {
            // only the DC term
            set(22, c[3]);
            set(17, c[4]);
            set(18, c[5]);
            set(16, c[7]);
            set(5, sext(quant));
            set(3, sext(g.ld32(quant)));
            set(4, sext(quant + 4u));
            set(25, sext(in + 2u));
            const uint32_t dc = static_cast<uint32_t>(mult(s16(c[0]), g.ld32(quant))) << 2;
            set(2, sext(dc));
            for (uint32_t r = 0; r < 8; ++r)
                g.st32(ws + 0x20u * r, dc);
        }
        else
        {
            uint32_t q[8];
            for (int k = 0; k < 8; ++k)
                q[k] = g.ld32(quant + 0x20u * k);
            std::memcpy(&rdram[sp + 0x160u], &ctx->r[25], 16);
            // even part
            const uint64_t z2 = mult(s16(c[2]), q[2]), z3 = mult(s16(c[6]), q[6]);
            const uint64_t z1 = (z2 + z3) * 4433u;
            set(30, z1);
            const uint64_t tmp2 = z1 + muldi3(z3, -0x3B21); // z3 * -15137
            const uint64_t tmp3 = z1 + z2 * 6270u;
            const uint64_t d4 = mult(s16(c[4]), q[4]), d0 = mult(s16(c[0]), q[0]);
            const uint64_t tmp0 = (d0 + d4) << 13, tmp1 = (d0 - d4) << 13;
            const uint64_t tmp10 = tmp0 + tmp3, tmp13 = tmp0 - tmp3, tmp11 = tmp1 + tmp2, tmp12 = tmp1 - tmp2;
            st64(0x108u, tmp10);
            st64(0x110u, tmp11);
            st64(0x118u, tmp12);
            st64(0x120u, tmp13);
            // odd part
            const uint64_t o3 = mult(s16(c[3]), q[3]), o7 = mult(s16(c[7]), q[7]), o5 = mult(s16(c[5]), q[5]),
                           o1 = mult(s16(c[1]), q[1]);
            set(11, o3);
            set(12, d4);
            set(13, o1);
            set(14, sext(q[5]));
            set(15, sext(q[1]));
            set(16, o7);
            const uint64_t z4 = o5 + o1;
            st64(0x128u, z4);
            const uint64_t z5 = (o7 + o3 + z4) * 9633u;
            st64(0x130u, z5);
            const uint64_t t0 = o7 * 2446u, t1 = o5 * 16819u, t2 = o3 * 25172u, t3 = o1 * 12299u;
            set(25, sext(in + 2u));
            std::memcpy(&rdram[sp + 0x160u], &ctx->r[25], 16);
            const uint64_t r1 = muldi3(o7 + o1, -0x1CCD); // z1 * -7373
            set(30, r1);
            const uint64_t r2 = muldi3(o5 + o3, -0x5203); // z2 * -20995
            set(20, r2);
            const uint64_t r3 = muldi3(o7 + o3, -0x3EC5) + z5; // z3 * -16069 + z5
            set(21, r3);
            set(6, z5);
            const uint64_t r4 = muldi3(z4, -0xC7C) + z5; // z4 * -3196 + z5
            st64(0x128u, r4);
            const uint64_t f2 = t2 + r2 + r3, f0 = t0 + r1 + r3, f3 = t3 + r1 + r4, f1 = t1 + r2 + r4;
            const uint64_t out[8] = {descale(tmp10 + f3 + 0x400u, 11), descale(tmp11 + f2 + 0x400u, 11),
                                     descale(tmp12 + f1 + 0x400u, 11), descale(tmp13 + f0 + 0x400u, 11),
                                     descale(tmp13 - f0 + 0x400u, 11), descale(tmp12 - f1 + 0x400u, 11),
                                     descale(tmp11 - f2 + 0x400u, 11), descale(tmp10 - f3 + 0x400u, 11)};
            for (uint32_t r = 0; r < 8; ++r)
                g.st32(ws + 0x20u * r, static_cast<uint32_t>(out[r]));
            set(3, out[1]);
            set(4, out[2]);
            set(5, out[3]);
            set(9, out[4]);
            set(8, out[5]);
            set(7, out[6]);
            set(6, out[7]);
            set(10, tmp13);
            set(17, f1);
            set(18, f2);
            set(19, f3);
            set(22, f0);
        }
        ws += 4u;
        set(23, ws);
        const uint32_t next = g.ld32(sp + 0x140u) - 1u;
        set(2, sext(next));
        g.st32(sp + 0x140u, next);
        if (static_cast<int32_t>(next) <= 0)
            break;
    }

    // pass 2: the rows
    g.st32(sp + 0x140u, 0u);
    ws = sp;
    for (uint32_t row = 0;;)
    {
        const uint32_t out = g.ld32(g.ld32(sp + 0x100u) + 4u * row) + g.ld32(sp + 0x104u);
        set(16, sext(out));
        uint64_t w[8];
        for (int k = 0; k < 8; ++k)
            w[k] = sext(g.ld32(ws + 4u * k));
        if ((w[1] | w[2] | w[3] | w[4] | w[5] | w[6] | w[7]) == 0)
        {
            const uint32_t table = g.ld32(sp + 0x13Cu);
            const uint8_t v = g.ld8((static_cast<uint32_t>(descale(w[0] + 0x10u, 5)) & 0x3FFu) + table);
            static const uint32_t kOrder[8] = {7, 0, 1, 2, 3, 4, 5, 6};
            for (uint32_t k : kOrder)
                g.st8(out + k, v);
            set(3, v);
            set(4, 0);
            set(5, sext(g.ld32(sp + 0x100u)));
            set(10, sext(table));
        }
        else
        {
            set(20, w[2]);
            // even part
            const uint64_t z1 = (w[2] + w[6]) * 4433u;
            set(30, z1);
            const uint64_t tmp2 = z1 + muldi3(w[6], -0x3B21); // w6 * -15137
            const uint64_t tmp3 = z1 + w[2] * 6270u;
            const uint64_t tmp0 = (w[0] + w[4]) << 13, tmp1 = (w[0] - w[4]) << 13;
            const uint64_t tmp10 = tmp0 + tmp3, tmp13 = tmp0 - tmp3, tmp11 = tmp1 + tmp2, tmp12 = tmp1 - tmp2;
            st64(0x118u, tmp12);
            st64(0x120u, tmp13);
            st64(0x108u, tmp10);
            st64(0x110u, tmp11);
            // odd part
            const uint64_t z4 = w[5] + w[1];
            st64(0x128u, z4);
            const uint64_t z5 = (w[7] + w[3] + z4) * 9633u;
            st64(0x130u, z5);
            set(7, w[3] * 203u);
            set(8, w[1] * 12300u);
            set(9, w[7] * 1224u);
            const uint64_t t0 = w[7] * 2446u, t1 = w[5] * 16819u, t2 = w[3] * 25172u, t3 = w[1] * 12299u;
            const uint64_t r1 = muldi3(w[7] + w[1], -0x1CCD); // z1 * -7373
            set(30, r1);
            const uint64_t r2 = muldi3(w[5] + w[3], -0x5203); // z2 * -20995
            set(20, r2);
            const uint64_t r3 = muldi3(w[7] + w[3], -0x3EC5) + z5; // z3 * -16069 + z5
            set(21, r3);
            const uint64_t r4 = muldi3(z4, -0xC7C) + z5; // z4 * -3196 + z5
            st64(0x128u, r4);
            const uint64_t f2 = t2 + r2 + r3, f0 = t0 + r1 + r3, f3 = t3 + r1 + r4, f1 = t1 + r2 + r4;
            const uint32_t table = g.ld32(sp + 0x13Cu);
            auto at = [&](uint64_t v) { return table + (static_cast<uint32_t>(descale(v + 0x20000u, 18)) & 0x3FFu); };
            g.st8(out + 0u, g.ld8(at(tmp10 + f3)));
            g.st8(out + 7u, g.ld8(at(tmp10 - f3)));
            g.st8(out + 1u, g.ld8(at(tmp11 + f2)));
            g.st8(out + 6u, g.ld8(at(tmp11 - f2)));
            g.st8(out + 2u, g.ld8(at(tmp12 + f1)));
            g.st8(out + 5u, g.ld8(at(tmp12 - f1)));
            g.st8(out + 3u, g.ld8(at(tmp13 + f0)));
            const uint32_t i4 = at(tmp13 - f0);
            const uint8_t b4 = g.ld8(i4);
            g.st8(out + 4u, b4);
            set(3, b4);
            set(4, sext(i4));
            set(5, sext(table));
            set(10, 0x20000);
            set(17, f1);
            set(18, f2);
            set(19, f3);
            set(22, f0);
        }
        ws += 0x20u;
        set(23, ws);
        row = g.ld32(sp + 0x140u) + 1u;
        set(6, sext(row));
        set(2, static_cast<int32_t>(row) < 8 ? 1 : 0);
        g.st32(sp + 0x140u, row);
        if (static_cast<int32_t>(row) >= 8)
            break;
    }
    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x170)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00220de8

// ===== 0x221638 JpegIdct4x4_221638 (was 00221638_JpegIdct4x4_221638.cpp) =====
// 0x221638 JpegIdct4x4_221638(cinfo, compptr, coefs, output_buf, output_col): libjpeg's jpeg_idct_4x4 (jidctred.c):
// a 4x4 output from the 8x8 dequantized coefficients (shorts) times the component's multiplier table (ints, at
// compptr +0x50). Pass 1 handles the columns 0-3 and 5-7 (column 4 is not needed) into a 4x8 int workspace on the
// stack (a column with no AC terms besides row 4 gives its DC << 2 four times); pass 2 the four rows, each into four
// output bytes through the range-limit table (cinfo +0x144, + 0x80; index & 0x3FF). Constants (CONST_BITS 13):
// 15137 (FIX_1_847759065), -6270 (-FIX_0_765366865); the odd part -1730, 11893, -17799, 8697 (tmp0) and -4176, -4926,
// 7373, 20995 (tmp2). The game's compiler multiplies some terms through 0x1F9390 __muldi3 and the rest with
// shift-and-add sequences (pass 2 also with mult and the hi:lo pair); the registers they leave are kept here.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00221638 {
PS2X_DECOMP(0x221638, JpegIdct4x4_221638, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x150);
    static const uint32_t kSave[9] = {0x140, 0x130, 0x120, 0x110, 0x100, 0xF0, 0xE0, 0xD0, 0xC0}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0xB0), reg64(ctx, 31));
    const uint32_t sp = frame.at(0);
    auto set = [&](int n, uint64_t v) { setReg64(ctx, n, v); };
    auto mult = [&](uint32_t x, uint32_t y) { // mult: the 64-bit product in hi:lo, its low word sign-extended
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return p;
    };
    auto low = [](int64_t p) { return sext(static_cast<uint32_t>(p)); }; // what mult leaves in its rd
    auto s16 = [](uint32_t v) { return sext(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(v)))); };
    auto descale = [](uint64_t v, int shift) { // (x << (32 - shift)) >> 32: bits shift .. shift + 31, signed
        return sext(static_cast<uint32_t>((v << (32 - shift)) >> 32));
    };
    auto muldi3 = [&](uint64_t a, int32_t b) { // a0 * a1 through the game's __muldi3
        set(4, a);
        set(5, sext(static_cast<uint32_t>(b)));
        call(rdram, ctx, runtime, 0x1F9390u, {});
        return reg64(ctx, 2);
    };

    set(21, sp);
    uint64_t coef = reg64(ctx, 6);
    set(23, coef);
    g.st32(sp + 0x80u, reg(ctx, 7));
    const uint32_t rangeLimit = g.ld32(reg(ctx, 4) + 0x144u) + 0x80u;
    uint32_t quant = g.ld32(reg(ctx, 5) + 0x50u);
    set(30, sext(quant));
    g.st32(sp + 0x98u, rangeLimit);
    g.st32(sp + 0x84u, reg(ctx, 8));
    g.st32(sp + 0x9Cu, 8u);

    // pass 1: the columns
    uint32_t ws = sp;
    for (;;)
    {
        const uint32_t ctr = g.ld32(sp + 0x9Cu);
        set(3, sext(ctr));
        set(2, 4);
        if (ctr != 4u) // column 4 is not needed
        {
            const uint32_t in = static_cast<uint32_t>(coef);
            const uint32_t in1 = g.ld16(in + 0x10u);
            g.st16(sp + 0xA0u, static_cast<uint16_t>(in1));
            const uint32_t in6 = g.ld16(in + 0x60u), in2 = g.ld16(in + 0x20u), in3 = g.ld16(in + 0x30u),
                           in5 = g.ld16(in + 0x50u), in7 = g.ld16(in + 0x70u);
            set(4, in6);
            set(3, in2);
            set(22, in3);
            set(19, in5);
            set(18, in7);
            set(2, s16(in2));
            if (in1 == 0 && in2 == 0 && in3 == 0 && in5 == 0 && in6 == 0 && in7 == 0)
            {
                // no AC terms that matter: the DC alone
                set(3, sext(g.ld32(quant)));
                const uint32_t dc = static_cast<uint32_t>(mult(s16(g.ld16(in)), g.ld32(quant))) << 2;
                set(2, sext(dc));
                g.st32(ws + 0x60u, dc);
                g.st32(ws + 0x00u, dc);
                g.st32(ws + 0x20u, dc);
                g.st32(ws + 0x40u, dc);
            }
            else
            {
                // even part
                set(7, sext(g.ld32(quant + 0xC0u)));
                const uint64_t z2 = low(mult(s16(in2), g.ld32(quant + 0x40u)));
                set(2, z2);
                set(3, sext(g.ld32(quant)));
                const uint64_t z3 = low(mult(s16(in6), g.ld32(quant + 0xC0u)));
                const uint64_t z0 = low(mult(s16(g.ld16(in)), g.ld32(quant)));
                set(6, z0);
                set(17, z2);
                set(16, z2 * 15137u);
                set(20, z0 << 14);
                uint64_t tmp2 = z2 * 15137u + muldi3(z3, -0x187E); // z3 * -6270
                uint64_t tmp0 = z0 << 14;

                // odd part
                const uint32_t in1Copy = g.ld16(sp + 0xA0u);
                set(7, in1Copy);
                set(14, sext(g.ld32(quant + 0xA0u)));
                set(6, sext(g.ld32(quant + 0xE0u)));
                set(13, sext(g.ld32(quant + 0x60u)));
                set(15, sext(g.ld32(quant + 0x20u)));
                const uint64_t z7 = low(mult(s16(in7), g.ld32(quant + 0xE0u)));
                const uint64_t z5 = low(mult(s16(in5), g.ld32(quant + 0xA0u)));
                const uint64_t z3o = low(mult(s16(in3), g.ld32(quant + 0x60u)));
                const uint64_t z1 = low(mult(s16(in1Copy), g.ld32(quant + 0x20u)));
                set(12, z1);
                set(16, tmp2);
                const uint64_t tmp12 = tmp0 - tmp2, tmp10 = tmp0 + tmp2;
                set(2, tmp12);
                set(22, z7);
                set(20, tmp10);
                set(17, z5);
                set(19, z3o);
                set(3, z3o);
                st<uint64_t>(rdram, sp + 0x88u, tmp10);
                set(18, z1);
                st<uint64_t>(rdram, sp + 0x90u, tmp12);
                const uint64_t r1 = muldi3(z7, -0x6C2); // z7 * -1730
                set(6, z5 * 991u);
                set(3, z5 * 11893u);
                set(16, r1 + z5 * 11893u);
                const uint64_t r2 = muldi3(z3o, -0x4587); // z3 * -17799
                set(16, r1 + z5 * 11893u + r2);
                set(3, z1 * 8697u);
                tmp0 = r1 + z5 * 11893u + r2 + z1 * 8697u;
                set(20, tmp0);
                const uint64_t r3 = muldi3(z7, -0x1050); // z7 * -4176
                set(16, r3);
                const uint64_t r4 = muldi3(z5, -0x133E); // z5 * -4926
                tmp2 = r3 + r4 + z3o * 7373u + z1 * 20995u;
                set(16, tmp2);
                set(4, z1 * 20995u);
                set(7, tmp12);
                const uint64_t out0 = descale(tmp10 + tmp2 + 0x800u, 12), out3 = descale(tmp10 - tmp2 + 0x800u, 12);
                const uint64_t out1 = descale(tmp12 + tmp0 + 0x800u, 12), out2 = descale(tmp12 - tmp0 + 0x800u, 12);
                set(2, out0);
                set(3, out3);
                set(5, out1);
                set(6, out2);
                g.st32(ws + 0x00u, static_cast<uint32_t>(out0));
                g.st32(ws + 0x60u, static_cast<uint32_t>(out3));
                g.st32(ws + 0x20u, static_cast<uint32_t>(out1));
                g.st32(ws + 0x40u, static_cast<uint32_t>(out2));
            }
            set(3, sext(g.ld32(sp + 0x9Cu)));
        }
        coef = sext(static_cast<uint32_t>(coef) + 2u);
        set(23, coef);
        quant += 4u;
        set(30, sext(quant));
        ws += 4u;
        set(21, ws);
        const uint32_t next = ctr - 1u;
        set(3, sext(next));
        g.st32(sp + 0x9Cu, next);
        if (static_cast<int32_t>(next) <= 0)
            break;
    }

    // pass 2: the four rows
    set(4, 3);
    uint32_t rowPtr = g.ld32(sp + 0x80u);
    set(30, sext(rowPtr));
    g.st32(sp + 0x9Cu, 3u);
    ws = sp;
    set(21, ws);
    for (;;)
    {
        const uint32_t out = g.ld32(rowPtr) + g.ld32(sp + 0x84u);
        set(2, sext(g.ld32(rowPtr)));
        set(6, sext(g.ld32(sp + 0x84u)));
        set(23, sext(out));
        const uint32_t w1 = g.ld32(ws + 4u), w2 = g.ld32(ws + 8u), w3 = g.ld32(ws + 0xCu), w5 = g.ld32(ws + 0x14u),
                       w6 = g.ld32(ws + 0x18u), w7 = g.ld32(ws + 0x1Cu);
        set(3, 0x3B21);
        set(4, sext(w2));
        set(5, sext(w6));
        set(2, sext(static_cast<uint32_t>(-0x187E)));
        if (w1 == 0 && w2 == 0 && w3 == 0 && w5 == 0 && w6 == 0 && w7 == 0)
        {
            set(7, sext(rangeLimit));
            ws += 0x20u;
            set(21, ws);
            const uint32_t i = (static_cast<uint32_t>(descale(sext(g.ld32(ws - 0x20u)) + 0x10u, 5)) & 0x3FFu) +
                               g.ld32(sp + 0x98u);
            set(2, sext(i));
            const uint8_t v = g.ld8(i);
            set(3, v);
            g.st8(out + 3u, v);
            g.st8(out + 0u, v);
            g.st8(out + 1u, v);
            g.st8(out + 2u, v);
        }
        else
        {
            // even part, through the hi:lo pairs
            const uint64_t e2 = static_cast<uint64_t>(mult(w2, 0x3B21u)); // w2 * 15137
            set(22, sext(w7));
            set(17, sext(w5));
            set(6, e2 & 0xFFFFFFFFull);
            const uint64_t e6 = static_cast<uint64_t>(mult(w6, static_cast<uint32_t>(-0x187E))); // w6 * -6270
            set(3, e2);
            set(5, sext(static_cast<uint32_t>(-0x6C2)));
            set(4, e6 & 0xFFFFFFFFull);
            set(2, e6);
            const uint64_t tmp2 = e2 + e6;
            set(16, tmp2);
            const uint64_t base = sext(g.ld32(ws)) << 14;
            const uint64_t tmp12 = base - tmp2, tmp10 = base + tmp2;
            set(6, tmp12);
            set(20, tmp10);
            st<uint64_t>(rdram, sp + 0x90u, tmp12);
            st<uint64_t>(rdram, sp + 0x88u, tmp10);
            const uint64_t z7 = sext(w7), z5 = sext(w5), z3 = sext(w3), z1 = sext(w1);
            const uint64_t r1 = muldi3(z7, -0x6C2); // w7 * -1730
            set(6, z5 * 991u);
            set(19, z3);
            set(18, z1);
            ws += 0x20u;
            set(21, ws);
            set(3, z5 * 11893u);
            set(16, r1 + z5 * 11893u);
            const uint64_t r2 = muldi3(z3, -0x4587); // w3 * -17799
            set(16, r1 + z5 * 11893u + r2);
            set(3, z1 * 8697u);
            const uint64_t tmp0 = r1 + z5 * 11893u + r2 + z1 * 8697u;
            set(20, tmp0);
            const uint64_t r3 = muldi3(z7, -0x1050); // w7 * -4176
            set(16, r3);
            const uint64_t r4 = muldi3(z5, -0x133E); // w5 * -4926
            const uint64_t tmp2o = r3 + r4 + z3 * 7373u + z1 * 20995u;
            set(16, tmp2o);
            const uint32_t table = g.ld32(sp + 0x98u);
            set(7, sext(table));
            auto pick = [&](uint64_t v) { return (static_cast<uint32_t>(descale(v + 0x40000u, 19)) & 0x3FFu) + table; };
            const uint32_t i0 = pick(tmp10 + tmp2o), i3 = pick(tmp10 - tmp2o);
            const uint32_t i1 = pick(tmp12 + tmp0), i2 = pick(tmp12 - tmp0);
            g.st8(out + 0u, g.ld8(i0));
            const uint8_t b3 = g.ld8(i3);
            g.st8(out + 3u, b3);
            set(4, b3);
            const uint8_t b1 = g.ld8(i1);
            g.st8(out + 1u, b1);
            set(2, b1);
            const uint8_t b2 = g.ld8(i2);
            g.st8(out + 2u, b2);
            set(3, b2);
            set(6, sext(i1));
            set(5, sext(i2));
        }
        const uint32_t next = g.ld32(sp + 0x9Cu) - 1u;
        rowPtr += 4u;
        set(30, sext(rowPtr));
        set(3, sext(next));
        g.st32(sp + 0x9Cu, next);
        if (static_cast<int32_t>(next) < 0)
            break;
    }
    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0xB0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00221638

// ===== 0x221BD8 JpegIdct2x2_221BD8 (was 00221bd8_JpegIdct2x2_221BD8.cpp) =====
// 0x221BD8 JpegIdct2x2_221BD8(cinfo, compptr, coefs, output_buf, output_col): libjpeg's jpeg_idct_2x2 (jidctred.c):
// a 2x2 output from the 8x8 dequantized coefficients (shorts) times the component's multiplier table (ints, at
// compptr +0x50). Pass 1 handles the columns 0, 1, 3, 5, 7 into a 2x8 int workspace on the stack (a column with no
// odd terms gives its DC << 2 twice); pass 2 the two rows, each into two output bytes through the range-limit table
// (cinfo +0x144, + 0x80; index & 0x3FF). The fixed-point constants: -5906 (FIX_0_720959822), 6967 (0.850430095),
// -10426 (1.272758580), 29692 (3.624509785); CONST_BITS 13, PASS1_BITS 2. Pass 1 multiplies through 0x1F9390
// __muldi3 for two of the terms and with shift-and-add sequences for the other two, as the game's compiler did.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00221bd8 {
PS2X_DECOMP(0x221BD8, JpegIdct2x2_221BD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xF0);
    static const uint32_t kSave[9] = {0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    const uint32_t sp = frame.at(0);
    const uint32_t rangeLimit = g.ld32(reg(ctx, 4) + 0x144u) + 0x80u;
    uint32_t quant = g.ld32(reg(ctx, 5) + 0x50u);
    uint64_t coef = reg64(ctx, 6);
    g.st32(sp + 0x40u, reg(ctx, 7));
    g.st32(sp + 0x44u, reg(ctx, 8));
    setReg(ctx, 30, rangeLimit);
    setReg(ctx, 2, rangeLimit - 0x80u);
    auto set = [&](int n, uint64_t v) { setReg64(ctx, n, v); };
    auto mult = [&](uint32_t x, uint32_t y) { // mult: the 64-bit product in hi:lo, its low word sign-extended
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return p;
    };
    auto s16 = [](uint32_t v) { return sext(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(v)))); };
    auto descale = [](uint64_t v, int shift) { // (x << (32 - shift)) >> 32: bits shift .. shift + 31, signed
        return sext(static_cast<uint32_t>((v << (32 - shift)) >> 32));
    };

    // pass 1: the columns
    uint32_t ws = sp;
    set(17, ws);
    set(19, quant);
    set(16 + 2, coef);
    for (int32_t ctr = 8; ctr > 0; --ctr)
    {
        set(22, static_cast<uint32_t>(ctr));
        const uint32_t in = static_cast<uint32_t>(coef);
        if (ctr == 6 || ctr == 4 || ctr == 2) // columns 2, 4, 6 are not needed
        {
            set(2, ctr == 6 ? 4u : 2u);
        }
        else
        {
            const uint32_t in1 = g.ld16(in + 0x10u), in3 = g.ld16(in + 0x30u), in5 = g.ld16(in + 0x50u),
                           in7 = g.ld16(in + 0x70u);
            set(2, s16(in1));
            set(23, in1);
            set(21, in3);
            set(16, in5);
            set(4, in7);
            if (in1 == 0 && in3 == 0 && in5 == 0 && in7 == 0)
            {
                // no odd terms: the DC alone
                set(3, sext(g.ld32(quant)));
                const uint32_t dc = static_cast<uint32_t>(mult(s16(g.ld16(in)), g.ld32(quant))) << 2;
                set(2, sext(dc));
                g.st32(ws + 0x20u, dc);
                g.st32(ws + 0x00u, dc);
            }
            else
            {
                set(6, sext(g.ld32(quant)));
                const uint64_t z0 = sext(static_cast<uint32_t>(mult(s16(g.ld16(in)), g.ld32(quant))));
                const uint64_t z7 = sext(static_cast<uint32_t>(mult(s16(in7), g.ld32(quant + 0xE0u))));
                set(3, sext(g.ld32(quant + 0xE0u)));
                const uint64_t tmp10 = z0 << 15;
                set(7, z0);
                set(20, tmp10);
                set(2, z0);
                set(4, z7);
                set(5, sext(static_cast<uint32_t>(-0x1712)));
                call(rdram, ctx, runtime, 0x1F9390u, {});
                uint64_t tmp0 = reg64(ctx, 2); // z7 * -5906
                set(3, sext(g.ld32(quant + 0xA0u)));
                const uint64_t z5 = sext(static_cast<uint32_t>(mult(s16(in5), g.ld32(quant + 0xA0u))));
                set(7, sext(g.ld32(quant + 0x60u)));
                const uint64_t z3 = sext(static_cast<uint32_t>(mult(s16(in3), g.ld32(quant + 0x60u))));
                set(7, z5);
                set(6, (z5 * 27u) << 7);
                set(3, z5 * 6967u);
                tmp0 += z5 * 6967u;
                set(16, tmp0);
                set(4, z3);
                set(5, sext(static_cast<uint32_t>(-0x28BA)));
                call(rdram, ctx, runtime, 0x1F9390u, {});
                tmp0 += reg64(ctx, 2); // z3 * -10426
                set(4, sext(g.ld32(quant + 0x20u)));
                const uint64_t z1 = sext(static_cast<uint32_t>(mult(s16(in1), g.ld32(quant + 0x20u))));
                set(7, z1);
                set(2, z1 * 29692u);
                tmp0 += z1 * 29692u;
                set(16, tmp0);
                const uint64_t out0 = descale(tmp10 + tmp0 + 0x1000u, 13);
                const uint64_t out1 = descale(tmp10 - tmp0 + 0x1000u, 13);
                set(2, out0);
                set(3, out1);
                g.st32(ws + 0x00u, static_cast<uint32_t>(out0));
                g.st32(ws + 0x20u, static_cast<uint32_t>(out1));
            }
        }
        coef = sext(static_cast<uint32_t>(coef) + 2u);
        set(18, coef);
        quant += 4u;
        set(19, quant);
        ws += 4u;
        set(17, ws);
    }
    set(22, 0);

    // pass 2: the two rows
    uint32_t rowPtr = g.ld32(sp + 0x40u);
    ws = sp;
    set(12, rowPtr);
    set(17, ws);
    set(19, sext(static_cast<uint32_t>(-0x1712)));
    set(18, 0x1B37);
    set(15, sext(static_cast<uint32_t>(-0x28BA)));
    set(14, 0x73FC);
    set(13, 0x80000);
    for (int32_t row = 1; row >= 0; --row)
    {
        set(22, sext(static_cast<uint32_t>(row)));
        const uint32_t out = g.ld32(rowPtr) + g.ld32(sp + 0x44u);
        set(3, sext(g.ld32(sp + 0x44u)));
        set(11, out);
        const uint32_t w1 = g.ld32(ws + 4u), w3 = g.ld32(ws + 0xCu), w5 = g.ld32(ws + 0x14u), w7 = g.ld32(ws + 0x1Cu);
        set(9, sext(w1));
        set(6, sext(w3));
        set(4, sext(w5));
        set(2, sext(w7));
        const int64_t p7 = mult(w7, 0xFFFFE8EEu); // * -5906 (done before the zero test)
        if (w1 == 0 && w3 == 0 && w5 == 0 && w7 == 0)
        {
            const uint64_t i = (static_cast<uint32_t>(descale(sext(g.ld32(ws)) + 0x10u, 5)) & 0x3FFu) + rangeLimit;
            set(2, sext(static_cast<uint32_t>(i)));
            const uint8_t v = g.ld8(static_cast<uint32_t>(i));
            set(3, v);
            g.st8(out + 1u, v);
            g.st8(out + 0u, v);
        }
        else
        {
            set(5, static_cast<uint32_t>(p7) & 0xFFFFFFFFull);
            const int64_t p5 = mult(w5, 0x1B37u);
            set(10, static_cast<uint64_t>(p5));
            const int64_t p3 = mult(w3, 0xFFFFD746u); // * -10426
            const uint64_t tmp10 = sext(g.ld32(ws)) << 15;
            set(20, tmp10);
            set(8, static_cast<uint64_t>(p3));
            const int64_t p1 = mult(w1, 0x73FCu);
            set(9, static_cast<uint64_t>(p1));
            const uint64_t tmp0 = static_cast<uint64_t>(p7) + static_cast<uint64_t>(p5) + static_cast<uint64_t>(p3) +
                                  static_cast<uint64_t>(p1);
            set(16, tmp0);
            set(3, static_cast<uint64_t>(p7) + static_cast<uint64_t>(p5) + static_cast<uint64_t>(p3));
            const uint32_t i0 = (static_cast<uint32_t>(descale(tmp10 + tmp0 + 0x80000u, 20)) & 0x3FFu) + rangeLimit;
            const uint32_t i1 = (static_cast<uint32_t>(descale(tmp10 - tmp0 + 0x80000u, 20)) & 0x3FFu) + rangeLimit;
            set(4, sext(i1));
            const uint8_t v0 = g.ld8(i0);
            set(3, v0);
            g.st8(out + 0u, v0);
            const uint8_t v1 = g.ld8(i1);
            set(2, v1);
            g.st8(out + 1u, v1);
        }
        ws += 0x20u;
        set(17, ws);
        rowPtr += 4u;
        set(12, rowPtr);
    }
    set(22, sext(0xFFFFFFFFu));
    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x50)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00221bd8

// ===== 0x221F10 StoreIndexedByte144 (was 00221f10_StoreIndexedByte144.cpp) =====
// 0x221F10 StoreIndexedByte144(obj, info, index, outPtr, add): *(*outPtr + add) = the byte at obj's table (+0x144)
// + 0x80 + ((*index (short) * the word at info->+0x50->+0 + 4) >> 3 & 0x3FF).
#include "ps2x_decomp.h"
namespace fn_00221f10 {
PS2X_DECOMP(0x221F10, StoreIndexedByte144, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), info = arg(ctx, 1), indexAt = arg(ctx, 2), outAt = arg(ctx, 3);
    const uint32_t sub = g.ld32(info + 0x50u);
    const int32_t index = static_cast<int16_t>(g.ld16(indexAt));
    const int32_t scale = static_cast<int32_t>(g.ld32(sub));
    const uint32_t table = g.ld32(obj + 0x144u);
    const int64_t product = static_cast<int64_t>(index) * scale; // mult: LO / HI too
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    const uint32_t out = g.ld32(outAt) + reg(ctx, 8);
    const uint64_t biased = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product))) + 4u;
    const uint32_t slot = static_cast<uint32_t>(static_cast<int64_t>(biased << 29) >> 32) & 0x3FFu;
    const uint32_t byteAt = table + slot;
    const uint8_t value = g.ld8(byteAt + 0x80u);
    g.st8(out, value);
    setReg(ctx, 9, static_cast<uint32_t>(index));
    setReg(ctx, 3, slot);
    setReg(ctx, 5, byteAt);
    setReg(ctx, 4, out);
    return ret(ctx, value);
}
} // namespace fn_00221f10

// ===== 0x221F50 Adler32_221F50 (was 00221f50_Adler32_221F50.cpp) =====
// 0x221F50 Adler32_221F50(adler, buf, len) (zlib's adler32, with 64-bit unsigned longs): one byte is added with the
// sums reduced by subtraction; a NULL buf returns 1; under 16 bytes the bytes are added one by one, the low sum
// reduced by subtraction and the high one by % 65521 (__umoddi3 at 0x3299C8); longer input goes in blocks of 5552
// bytes (16 at a time), both sums taken % 65521 after each block and after the rest. Returns low | high << 16.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00221f50 {
PS2X_DECOMP(0x221F50, Adler32_221F50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kAt[4] = {0x40, 0x30, 0x20, 0x10}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0)
    {
        for (int i = 0; i < 4; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    const uint64_t kBase = 0xFFF1u; // 65521
    auto mod = [&](uint64_t x) // __umoddi3(x, 65521) on the whole register
    {
        setReg64(ctx, 4, x);
        setReg64(ctx, 5, kBase);
        call(rdram, ctx, runtime, 0x3299C8u);
        return reg64(ctx, 2);
    };

    const uint64_t adler = reg64(ctx, 4);
    uint64_t low = adler & 0xFFFFu, high = (adler >> 16) & 0xFFFFu;
    uint64_t buf = reg64(ctx, 5);
    uint64_t len = reg64(ctx, 6);
    auto byte = [&]() { return static_cast<uint64_t>(g.ld8(static_cast<uint32_t>(buf++))); };

    if (len == 1)
    {
        low += byte();
        if (low > 0xFFF0u)
            low -= kBase;
        high += low;
        if (high > 0xFFF0u)
            high -= kBase;
        return finish(low | (high << 16));
    }
    if (buf == 0)
        return finish(1);
    if (len < 16)
    {
        while (len-- != 0)
        {
            low += byte();
            high += low;
        }
        if (low > 0xFFF0u)
            low -= kBase;
        return finish(low | (mod(high) << 16));
    }
    while (len >= 0x15B0u) // 5552 bytes: 347 blocks of 16
    {
        len -= 0x15B0u;
        for (int block = 0; block < 0x15B; ++block)
            for (int i = 0; i < 16; ++i)
            {
                low += byte();
                high += low;
            }
        low = mod(low);
        high = mod(high);
    }
    if (len != 0)
    {
        while (len >= 16)
        {
            len -= 16;
            for (int i = 0; i < 16; ++i)
            {
                low += byte();
                high += low;
            }
        }
        while (len-- != 0)
        {
            low += byte();
            high += low;
        }
        low = mod(low);
        high = mod(high);
    }
    finish(low | (high << 16));
}
} // namespace fn_00221f50

// ===== 0x2222B0 Crc32_2222B0 (was 002222b0_Crc32_2222B0.cpp) =====
// 0x2222B0 Crc32_2222B0(crc, data, length) (zlib's crc32, "BYFOUR" version with tables of 8-byte entries): crc = ~crc;
// single bytes until data is 4-byte aligned, then 32 bytes at a time, then 4 at a time, then the last bytes; gives back
// ~crc (zero-extended). The four 256-entry tables are at 0x6A66F0 (+0x800 each); each step on a word is
// crc = T3[crc & 0xFF] ^ T2[(crc >> 8) & 0xFF] ^ T1[(crc >> 16) & 0xFF] ^ T0[crc >> 24] (T0 at +0, T3 at +0x1800), a byte
// step crc = T0[(crc ^ byte) & 0xFF] ^ (crc >> 8). Only the low 32 bits of the entries count. The length is compared
// as the full 64-bit register (sltiu / beqz), and every step down keeps it as a sign-extended 32-bit value.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002222b0 {
PS2X_DECOMP(0x2222B0, Crc32_2222B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16); // s0 / s1 hold the tables in the game; saved and restored
    std::memcpy(&rdram[frame.at(0x00)], &ctx->r[17], 16);

    const uint32_t kTable = 0x6A66F0u;
    auto entry = [&](uint32_t table, uint32_t index) { return g.ld32(kTable + table * 0x800u + index * 8u); };
    auto down = [](uint64_t n, uint32_t by) // addiu: 32-bit result, sign-extended
    {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(n) - by)));
    };
    uint32_t crc = ~reg(ctx, 4);
    uint32_t p = reg(ctx, 5);
    uint64_t length = reg64(ctx, 6);
    auto byteStep = [&]()
    {
        crc = entry(0, (crc ^ g.ld8(p)) & 0xFFu) ^ (crc >> 8);
        ++p;
        length = down(length, 1);
    };
    auto wordStep = [&]()
    {
        crc ^= g.ld32(p);
        p += 4;
        crc = entry(3, crc & 0xFFu) ^ entry(2, (crc >> 8) & 0xFFu) ^ entry(1, (crc >> 16) & 0xFFu) ^ entry(0, crc >> 24);
    };

    if (length != 0 && (p & 3u) != 0)
        do
            byteStep();
        while (length != 0 && (p & 3u) != 0);
    if (length >= 0x20u)
        do
        {
            length = down(length, 0x20);
            for (int i = 0; i < 8; ++i)
                wordStep();
        } while (length >= 0x20u);
    if (length >= 4u)
        do
        {
            length = down(length, 4);
            wordStep();
        } while (length >= 4u);
    while (length != 0)
        byteStep();

    std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x00)], 16);
    setReg64(ctx, 2, static_cast<uint64_t>(~crc));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002222b0

// ===== 0x222738 CallIfSecond2222B0 (was 00222738_CallIfSecond2222B0.cpp) =====
// 0x222738 CallIfSecond2222B0(a, b): 0 when b is 0, else whatever 0x2222B0(a, b) returns.
#include "ps2x_decomp.h"
namespace fn_00222738 {
PS2X_DECOMP(0x222738, CallIfSecond2222B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    if (reg64(ctx, 5) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2222B0u); // a0, a1 go through as they are
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00222738

// ===== 0x222768 InflateFast222768 (was 00222768_InflateFast222768.cpp) =====
// 0x222768 InflateFast222768(strm, start) (zlib 1.2.x inflate_fast: decodes literal / length / distance codes
// while at least 6 input bytes and 258 output bytes are left). z_stream here: +0 next_in, +4 avail_in, +0x10
// next_out, +0x14 avail_out, +0x20 msg, +0x24 state. The state: +0 mode, +0x30 wsize, +0x34 whave, +0x38 write,
// +0x3C window, +0x40 hold (64 bits: the EE's unsigned long), +0x48 bits, +0x58 / +0x5C lencode / distcode,
// +0x60 / +0x64 lenbits / distbits. A code entry is 4 bytes: op, bits, val (u16). Table lookups mask the low 32
// bits of hold; the shifts take the low 6 bits of the count, as the EE's dsllv / dsrlv do. An end-of-block sets mode
// TYPE (11); a bad code or a distance too far back sets the message (0x6AA728 literal/length, 0x6AA710 distance
// code, 0x6AA6F0 too far back) and mode BAD (27). On the way out whole unused bytes go back to the input.
#include "ps2x_decomp.h"
namespace fn_00222768 {
PS2X_DECOMP(0x222768, InflateFast222768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t strm = reg(ctx, 4), start = reg(ctx, 5);
    const uint32_t state = g.ld32(strm + 0x24u);

    uint32_t in = g.ld32(strm) - 1u; // pre-increment pointers, as zlib's PUP() with OFF = 1
    const uint32_t last = in + (g.ld32(strm + 4u) - 5u);
    uint32_t out = g.ld32(strm + 0x10u) - 1u;
    const uint32_t availOut = g.ld32(strm + 0x14u);
    const uint32_t beg = out - (start - availOut);
    const uint32_t end = out + (availOut - 257u);
    const uint32_t wsize = g.ld32(state + 0x30u), whave = g.ld32(state + 0x34u);
    const uint32_t write = g.ld32(state + 0x38u), window = g.ld32(state + 0x3Cu);
    uint64_t hold = ld<uint64_t>(rdram, state + 0x40u);
    uint32_t bits = g.ld32(state + 0x48u);
    const uint32_t lcode = g.ld32(state + 0x58u), dcode = g.ld32(state + 0x5Cu);
    const uint32_t lmask = (1u << (g.ld32(state + 0x60u) & 31u)) - 1u;
    const uint32_t dmask = (1u << (g.ld32(state + 0x64u) & 31u)) - 1u;

    struct Code
    {
        uint32_t op, bits, val;
    };
    auto entry = [&](uint32_t table, uint32_t index)
    {
        const uint32_t w = g.ld32(table + index * 4u);
        return Code{w & 0xFFu, (w >> 8) & 0xFFu, w >> 16};
    };
    auto pull = [&]() // one more input byte into hold
    {
        hold += static_cast<uint64_t>(g.ld8(++in)) << (bits & 63u);
        bits += 8u;
    };
    auto drop = [&](uint32_t n)
    {
        hold >>= (n & 63u);
        bits -= n;
    };
    auto low = [&](uint32_t n) { return static_cast<uint32_t>(hold) & ((1u << (n & 31u)) - 1u); };
    auto copy = [&](uint32_t &from, uint32_t n) // n >= 1 bytes, one at a time (they may overlap)
    {
        do
            g.st8(++out, g.ld8(++from));
        while (--n);
    };

    for (;;)
    {
        if (bits < 15u)
        {
            pull();
            pull();
        }
        Code here = entry(lcode, static_cast<uint32_t>(hold) & lmask);
        for (;;) // dolen
        {
            drop(here.bits);
            if (here.op == 0 || (here.op & 0x10u) != 0 || (here.op & 0x40u) != 0)
                break;
            here = entry(lcode, here.val + low(here.op)); // second-level length code
        }
        if (here.op == 0) // a literal
        {
            g.st8(++out, static_cast<uint8_t>(here.val));
        }
        else if ((here.op & 0x10u) != 0) // a length
        {
            uint32_t len = here.val;
            const uint32_t extra = here.op & 15u;
            if (extra != 0)
            {
                if (bits < extra)
                    pull();
                len += low(extra);
                drop(extra);
            }
            if (bits < 15u)
            {
                pull();
                pull();
            }
            here = entry(dcode, static_cast<uint32_t>(hold) & dmask);
            for (;;) // dodist
            {
                drop(here.bits);
                if ((here.op & 0x10u) != 0 || (here.op & 0x40u) != 0)
                    break;
                here = entry(dcode, here.val + low(here.op)); // second-level distance code
            }
            if ((here.op & 0x10u) == 0)
            {
                g.st32(strm + 0x20u, 0x6AA710u); // "invalid distance code"
                g.st32(state, 27);
                break;
            }
            uint32_t dist = here.val;
            const uint32_t dextra = here.op & 15u;
            if (bits < dextra)
            {
                pull();
                if (bits < dextra)
                    pull();
            }
            dist += low(dextra);
            drop(dextra);
            uint32_t op = out - beg; // the most the output reaches back
            uint32_t from;
            if (dist > op) // partly from the window
            {
                op = dist - op;
                if (op > whave)
                {
                    g.st32(strm + 0x20u, 0x6AA6F0u); // "invalid distance too far back"
                    g.st32(state, 27);
                    break;
                }
                from = window - 1u;
                if (write == 0)
                {
                    from += wsize - op;
                    if (op < len)
                    {
                        len -= op;
                        copy(from, op);
                        from = out - dist;
                    }
                }
                else if (write < op) // wraps around the window's end
                {
                    from += wsize + write - op;
                    op -= write;
                    if (op < len)
                    {
                        len -= op;
                        copy(from, op);
                        from = window - 1u;
                        if (write < len)
                        {
                            len -= write;
                            copy(from, write);
                            from = out - dist;
                        }
                    }
                }
                else
                {
                    from += write - op;
                    if (op < len)
                    {
                        len -= op;
                        copy(from, op);
                        from = out - dist;
                    }
                }
                while (len > 2u)
                {
                    copy(from, 3);
                    len -= 3u;
                }
            }
            else // straight from the output
            {
                from = out - dist;
                do
                {
                    copy(from, 3);
                    len -= 3u;
                } while (len > 2u);
            }
            if (len != 0)
            {
                g.st8(++out, g.ld8(++from));
                if (len > 1u)
                    g.st8(++out, g.ld8(++from));
            }
        }
        else if ((here.op & 0x20u) != 0) // end of block
        {
            g.st32(state, 11);
            break;
        }
        else
        {
            g.st32(strm + 0x20u, 0x6AA728u); // "invalid literal/length code"
            g.st32(state, 27);
            break;
        }
        if (!(in < last && out < end))
            break;
    }

    const uint32_t back = bits >> 3; // whole bytes not used go back
    in -= back;
    bits -= back << 3;
    hold &= static_cast<uint32_t>((1u << (bits & 31u)) - 1u);
    g.st32(strm, in + 1u);
    g.st32(strm + 0x10u, out + 1u);
    g.st32(strm + 4u, in < last ? 5u + (last - in) : 5u - (in - last));
    const uint32_t availLeft = out < end ? 257u + (end - out) : 257u - (out - end);
    g.st32(strm + 0x14u, availLeft);
    g.st32(state + 0x48u, bits);
    st<uint64_t>(rdram, state + 0x40u, hold);
    setReg64(ctx, 2, sext(availLeft));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00222768

// ===== 0x222D28 BoundsOfPoints (was 00222d28_BoundsOfPoints.cpp) =====
// 0x222D28 BoundsOfPoints(box, points, n): box max (+0) and min (+0xC) = the first point (unaligned 12-byte copies),
// then grown by the other n - 1 points (12 bytes each). Quirk of the original: n = 0 runs 2^32 - 1 times. Returns
// box; f0 = the last max z read (unchanged when n <= 1).
#include "upper_fpu.h"
namespace fn_00222d28 {
PS2X_DECOMP(0x222D28, BoundsOfPoints, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0);
    uint32_t p = arg(ctx, 1);
    uint64_t xy = g.ldu64(p);
    uint32_t z = g.ld32(p + 8);
    g.stu64(box + 0xC, xy);
    g.st32(box + 0x14, z);
    xy = g.ldu64(p);
    z = g.ld32(p + 8);
    g.stu64(box, xy);
    g.st32(box + 8, z);
    for (uint32_t left = arg(ctx, 2) - 1; left != 0; --left)
    {
        p += 0xC;
        for (uint32_t k = 0; k < 12; k += 4) // min
        {
            const float v = g.ldf(p + k);
            if (lt_s(v, g.ldf(box + 0xC + k)))
                g.stf(box + 0xC + k, v);
        }
        for (uint32_t k = 0; k < 12; k += 4) // max
        {
            const float cur = g.ldf(box + k), v = g.ldf(p + k);
            if (lt_s(cur, v))
                g.stf(box + k, v);
            ctx->f[0] = cur;
        }
    }
    ret(ctx, box);
}
} // namespace fn_00222d28

// ===== 0x222E18 SetBothVectors (was 00222e18_SetBothVectors.cpp) =====
// 0x222E18 SetBothVectors(obj, p): copies 12 bytes from p to obj+0xC and to obj+0; returns obj.
#include "ps2x_decomp.h"
namespace fn_00222e18 {
PS2X_DECOMP(0x222E18, SetBothVectors, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t t1 = g.ldu64(p);
    const uint32_t t2 = g.ld32(p + 8);
    g.stu64(obj + 0xC, t1);
    g.st32(obj + 0x14, t2);
    const uint64_t t3 = g.ldu64(p);
    const uint32_t t4 = g.ld32(p + 8);
    g.stu64(obj, t3);
    g.st32(obj + 8, t4);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00222e18

// ===== 0x222E58 PrintTo5C0400 (was 00222e58_PrintTo5C0400.cpp) =====
// 0x222E58 PrintTo5C0400(a, b, c, d): 0x24DB70(0x5C0400, a, b, c) (a / b / c moved up one register; d stays in t0).
#include "ps2x_decomp.h"
namespace fn_00222e58 {
PS2X_DECOMP(0x222E58, PrintTo5C0400, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6), d = reg64(ctx, 7);
    setReg64(ctx, 3, b);
    setReg64(ctx, 9, c);
    setReg64(ctx, 8, d);
    setReg(ctx, 2, 0x5C0000u);
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg64(ctx, 7, c);
    setReg(ctx, 4, 0x5C0400u);
    call(rdram, ctx, runtime, 0x24DB70u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00222e58

// ===== 0x222EA0 FreeDataIfOwned (was 00222ea0_FreeDataIfOwned.cpp) =====
// 0x222EA0 FreeDataIfOwned(block {data, owned}): frees data (memoryFuncs rwfree) when owned is set; returns block.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00222ea0 {
PS2X_DECOMP(0x222EA0, FreeDataIfOwned, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t block = arg(ctx, 0);
    const uint32_t owned = g.ld32(block + 4u);
    setReg(ctx, 2, owned);
    setReg(ctx, 3, 0x730000u);
    if (owned != 0)
    {
        const uint32_t fn = g.ld32(rw_engine::kFree);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {g.ld32(block)});
    }
    return ret(ctx, block);
}
} // namespace fn_00222ea0

// ===== 0x222EF0 FrameListStreamRead222EF0 (was 00222ef0_FrameListStreamRead222EF0.cpp) =====
// 0x222EF0 FrameListStreamRead222EF0(stream, frameList) (RenderWare's _rwFrameListStreamRead): finds the struct chunk
// (0x249C28 type 1; a version outside 0x35000..0x37002 reports 0x80000004 through 0x24A120 / 0x24A068 and returns
// NULL), reads the frame count into list +4 and allocates the frame pointers (0x730FC8 +0x108, hint 0x3000E; failure
// reports 0x80000013 with the size). Each frame's 0x38 bytes (right / up / at / pos, parent index +0x30) are read
// (0x24D518, a short read frees the pointers and returns NULL), a frame created (0x226248, NULL frees the pointers)
// and its matrix (frame +0x10) filled; the matrix flags (+0xC) lose bits 16-17, and bits 0-1 (orthonormal) too
// unless 0x24B220 and 0x24B188 both give at most 0.01 and 0x24B108 at least 0.99 (c.le.s). A frame with a parent
// (index >= 0) is attached to it: 0x2265D0 when gp - 0x7C70 is set, else 0x226570. Then each frame's plugin data is
// read (0x24DC20 with 0x5C0400; failure destroys frame 0's hierarchy 0x226498, frees the pointers and returns NULL)
// and, when gp - 0x7C70 is 1, root frames (0x226568 gives the frame itself) are updated (0x2264B8). Returns the list.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00222ef0 {
PS2X_DECOMP(0x222EF0, FrameListStreamRead222EF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xF0);
    static const uint32_t kAt[7] = {0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70}; // s0-s6
    for (int i = 0; i < 7; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 31));
    g.stf(frame.at(0xE0), ctx->f[20]);
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 7; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        ctx->f[20] = g.ldf(frame.at(0xE0));
        ret(ctx, v0);
    };
    const uint32_t sp = frame.at(0), gp = reg(ctx, 28);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t list = reg(ctx, 5);
    const uint32_t length = sp + 0x50u, version = sp + 0x54u, countAt = sp + 0x58u, data = sp + 0x10u;
    const uint32_t engine = 0x730FC8u;
    auto read = [&](uint32_t to, uint32_t bytes) // 0x24D518(stream, to, bytes)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, to);
        setReg(ctx, 6, bytes);
        return call(rdram, ctx, runtime, 0x24D518u);
    };
    auto report = [&](uint32_t code)
    {
        g.st32(sp, 1);
        g.st32(sp + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {sp});
    };
    auto freeList = [&]()
    {
        call(rdram, ctx, runtime, g.ld32(engine + 0x10Cu), {g.ld32(list)});
        finish(0);
    };

    setReg64(ctx, 4, stream);
    setReg(ctx, 5, 1);
    setReg(ctx, 6, length);
    setReg(ctx, 7, version);
    if (call(rdram, ctx, runtime, 0x249C28u) == 0)
        return finish(0);
    if (g.ld32(version) - 0x35000u >= 0x2003u)
    {
        setReg(ctx, 5, countAt);
        report(0x80000004u);
        return finish(0);
    }
    if (read(countAt, 4) != 4)
        return finish(0);
    const uint32_t count = g.ld32(countAt);
    g.st32(list + 4u, count);
    const uint32_t frames = call(rdram, ctx, runtime, g.ld32(engine + 0x108u), {count << 2, 0x3000Eu});
    g.st32(list, frames);
    if (frames == 0)
    {
        g.st32(sp, 1);
        g.st32(sp + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(countAt) << 2}));
        call(rdram, ctx, runtime, 0x24A068u, {sp});
        return finish(0);
    }

    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(countAt)); ++i)
    {
        if (read(data, 0x38) != 0x38)
            return freeList();
        const uint32_t f = call(rdram, ctx, runtime, 0x226248u);
        if (f == 0)
            return freeList();
        const uint32_t matrix = f + 0x10u;
        for (uint32_t row = 0; row < 4; ++row) // right, up, at, pos (12 bytes each)
            for (uint32_t b = 0; b < 12; ++b)
                g.st8(matrix + 0x10u * row + b, g.ld8(data + 12u * row + b));
        ctx->f[20] = fbits(0x3C23D70Au); // 0.01
        uint32_t keep = 0xFFFCFFFCu; // bits 16-17 always go; bits 0-1 unless orthonormal
        call(rdram, ctx, runtime, 0x24B220u, {matrix}); // these leave their result in f0
        if (setCC(ctx, le_s(ctx->f[0], ctx->f[20])))
        {
            call(rdram, ctx, runtime, 0x24B188u, {matrix});
            if (setCC(ctx, le_s(ctx->f[0], ctx->f[20])))
            {
                call(rdram, ctx, runtime, 0x24B108u, {matrix});
                ctx->f[1] = fbits(0x3F7D70A4u); // 0.99
                if (setCC(ctx, le_s(ctx->f[1], ctx->f[0])))
                    keep = 0xFFFCFFFFu;
            }
        }
        g.st32(matrix + 0xCu, g.ld32(matrix + 0xCu) & keep);
        g.st32((static_cast<uint32_t>(i) << 2) + g.ld32(list), f);
        const int32_t parent = static_cast<int32_t>(g.ld32(data + 0x30u));
        if (parent >= 0)
        {
            const uint32_t attach = g.ld32(gp - 0x7C70u) != 0 ? 0x2265D0u : 0x226570u;
            call(rdram, ctx, runtime, attach, {g.ld32((static_cast<uint32_t>(parent) << 2) + g.ld32(list)), f});
        }
    }

    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(countAt)); ++i)
    {
        const uint32_t f = g.ld32((static_cast<uint32_t>(i) << 2) + g.ld32(list));
        setReg(ctx, 4, 0x5C0400u);
        setReg64(ctx, 5, stream);
        setReg(ctx, 6, f);
        if (call(rdram, ctx, runtime, 0x24DC20u) == 0)
        {
            call(rdram, ctx, runtime, 0x226498u, {g.ld32(g.ld32(list))});
            return freeList();
        }
        if (call(rdram, ctx, runtime, 0x226568u, {f}) == f && g.ld32(gp - 0x7C70u) == 1u)
            call(rdram, ctx, runtime, 0x2264B8u, {f});
    }
    finish(list);
}
} // namespace fn_00222ef0

// ===== 0x223240 RwTextureRegisterPluginStream (was 00223240_RwTextureRegisterPluginStream.cpp) =====
// 0x223240 RwTextureRegisterPluginStream(id, a, b, c): 0x24DB70 _rwPluginRegistryAddPluginStream(0x5C0448, id, a, b,
// c).
#include "ps2x_decomp.h"
namespace fn_00223240 {
PS2X_DECOMP(0x223240, RwTextureRegisterPluginStream, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24DB70u, {0x5C0448u, arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), arg(ctx, 3)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00223240

// ===== 0x223278 RwTextureStreamGetSize (was 00223278_RwTextureStreamGetSize.cpp) =====
// 0x223278 RwTextureStreamGetSize(texture) (RenderWare): the bytes a texture takes in a stream: its name (+0x10) and
// mask name (+0x30) as string chunks (0x24F328 each), 0x28 + 0xC bytes of headers and filter data, and its plugin
// data (0x24DE20 _rwPluginRegistryGetSize(texture registry 0x5C0448, texture)).
#include "ps2x_decomp.h"
namespace fn_00223278 {
PS2X_DECOMP(0x223278, RwTextureStreamGetSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t texture = arg(ctx, 0);
    const uint32_t nameSize = call(rdram, ctx, runtime, 0x24F328u, {texture + 0x10});
    const uint32_t maskSize = call(rdram, ctx, runtime, 0x24F328u, {texture + 0x30});
    const uint32_t pluginSize = call(rdram, ctx, runtime, 0x24DE20u, {0x5C0448u, texture});
    ret(ctx, nameSize + 0x28 + maskSize + 0xC + pluginSize);
}
} // namespace fn_00223278

// ===== 0x2232D8 TextureStreamWrite2232D8 (was 002232d8_TextureStreamWrite2232D8.cpp) =====
// 0x2232D8 TextureStreamWrite(texture, stream): writes the texture chunk (0x249BD0(stream, 6, 0x223278(texture),
// 0x37002, 0x65)), its struct chunk (type 1, 4 bytes) holding the +0x50 halfword with bit 16 set when the raster
// (+0) exists and lacks flag 0x10 at byte +0x23, both names (0x24F360(texture+0x10 / +0x30, stream)) and the
// plugin data (0x24DE98(0x5C0448, stream, texture)). Returns texture, or NULL when a write fails.
#include "ps2x_decomp.h"
namespace fn_002232d8 {
PS2X_DECOMP(0x2232D8, TextureStreamWrite2232D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t texture = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t size = call(rdram, ctx, runtime, 0x223278u);
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 6, size, 0x37002u, 0x65}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 1, 4, 0x37002u, 0x65}) == 0)
        return ret(ctx, 0);
    const uint32_t raster = g.ld32(texture);
    uint32_t keep = 0;
    if (raster != 0)
        keep = (g.ld8(raster + 0x23u) & 0x10u) == 0 ? 1 : 0;
    const uint32_t word = stackFrame.at(0);
    g.st32(word, g.ld16(texture + 0x50u) | (keep << 16));
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, word, 4}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24F360u, {texture + 0x10u, stream}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24F360u, {texture + 0x30u, stream}) == 0)
        return ret(ctx, 0);
    return ret(ctx, call(rdram, ctx, runtime, 0x24DE98u, {0x5C0448u, stream, texture}) != 0 ? texture : 0);
}
} // namespace fn_002232d8

// ===== 0x2233D0 TextureStreamRead2233D0 (was 002233d0_TextureStreamRead2233D0.cpp) =====
// 0x2233D0 TextureStreamRead2233D0(stream) (RenderWare texture stream read): a struct chunk (0x249C28 type 1,
// version 0x35000..0x37002 else error 0x80000004) holding the filter / addressing word: a V addressing nibble of 0
// takes the U one. While the two names are read (0x24F648, texture then mask) and the texture is found or made
// (0x22B0D8), mipmapping (0x22AA38) is on for the mipmap filter modes 3..6, with automipmapping (0x22AA78) on unless
// flag bit 0 of the word's top half is set; both settings are put back afterwards (0x22AA58 / 0x22AA98). A texture
// nobody else holds (reference count +0x54 == 1) gets the word's low half at +0x50 and reads its extension data
// (0x24DC20 with the registry at 0x5C0448); one already held skips it (0x24DFA0). Returns the texture, or 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002233d0 {
PS2X_DECOMP(0x2233D0, TextureStreamRead2233D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x180);
    std::memcpy(mem(rdram, frame.at(0x160)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x170)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x150)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x140)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x130)), &ctx->r[20], 16);
    st<uint64_t>(rdram, frame.at(0x120), reg64(ctx, 31));
    // the game keeps its locals in s0-s4, and the callees save those on the stack where later (faked) reads find
    // them, so they hold the same values here; the caller's are put back on the way out
    struct Restore
    {
        uint8_t *rdram;
        R5900Context *ctx;
        uint32_t base;
        ~Restore()
        {
            static const uint32_t kAt[5] = {0x170, 0x160, 0x150, 0x140, 0x130};
            for (int i = 0; i < 5; ++i)
                std::memcpy(&ctx->r[16 + i], ps2x_decomp::mem(rdram, base + kAt[i]), 16);
        }
    } restoreSaved{rdram, ctx, frame.at(0)};
    auto keep = [&](int s, uint32_t v) { setReg(ctx, 16 + s, v); };
    const uint32_t stream = arg(ctx, 0);
    keep(1, stream);
    const uint32_t name = frame.at(0), mask = frame.at(0x80), error = frame.at(0x100);
    const uint32_t length = frame.at(0x110), version = frame.at(0x114), word = frame.at(0x118);
    constexpr uint32_t kRegistry = 0x5C0448u;

    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1, length, version}) == 0)
        return ret(ctx, 0);
    if (g.ld32(version) - 0x35000u >= 0x2003u)
    {
        setReg(ctx, 6, g.ld32(length));
        g.st32(error, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    g.st32(word, 0);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, word, g.ld32(length)}) != g.ld32(length))
        return ret(ctx, 0);

    const uint32_t bits = g.ld32(word);
    const uint32_t filter = bits & 0xFFu, addressU = (bits >> 8) & 0xFu;
    if (((bits >> 12) & 0xFu) == 0)
        g.st32(word, bits | (addressU << 12));
    const uint32_t flags = g.ld16(word + 2u);
    keep(4, filter);
    keep(0, flags);
    const uint32_t oldMipmapping = call(rdram, ctx, runtime, 0x22AA58u, {});
    keep(2, oldMipmapping);
    const uint32_t oldAutoMipmapping = call(rdram, ctx, runtime, 0x22AA98u, {});
    keep(3, oldAutoMipmapping);
    if (filter - 3u < 4u)
    {
        call(rdram, ctx, runtime, 0x22AA38u, {1});
        call(rdram, ctx, runtime, 0x22AA78u, {(flags & 1u) ? 0u : 1u});
    }
    else
    {
        call(rdram, ctx, runtime, 0x22AA38u, {0});
        call(rdram, ctx, runtime, 0x22AA78u, {0});
    }
    auto restore = [&]
    {
        call(rdram, ctx, runtime, 0x22AA38u, {oldMipmapping});
        call(rdram, ctx, runtime, 0x22AA78u, {oldAutoMipmapping});
    };

    const bool gotName = call(rdram, ctx, runtime, 0x24F648u, {name, stream}) != 0;
    keep(0, mask);
    if (!gotName || call(rdram, ctx, runtime, 0x24F648u, {mask, stream}) == 0)
    {
        restore();
        return ret(ctx, 0);
    }
    const uint32_t texture = call(rdram, ctx, runtime, 0x22B0D8u, {name, mask});
    keep(0, texture);
    if (texture == 0)
    {
        call(rdram, ctx, runtime, 0x24DFA0u, {kRegistry, stream});
        restore();
        return ret(ctx, 0);
    }
    restore();
    if (g.ld32(texture + 0x54u) == 1)
    {
        g.st32(texture + 0x50u, g.ld16(word));
        return ret(ctx, call(rdram, ctx, runtime, 0x24DC20u, {kRegistry, stream, texture}) != 0 ? texture : 0u);
    }
    return ret(ctx, call(rdram, ctx, runtime, 0x24DFA0u, {kRegistry, stream}) != 0 ? texture : 0u);
}
} // namespace fn_002233d0

// ===== 0x223630 DestroyTextureCallback223630 (was 00223630_DestroyTextureCallback223630.cpp) =====
// 0x223630 DestroyTextureCallback223630(texture): a texture-dictionary walk callback: destroys the texture
// (0x22ADD0 RwTextureDestroy) and returns it, so that the walk goes on.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00223630 {
PS2X_DECOMP(0x223630, DestroyTextureCallback223630, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint64_t texture = reg64(ctx, 4);
    setReg64(ctx, 16, texture);
    call(rdram, ctx, runtime, 0x22ADD0u, {});
    setReg64(ctx, 2, texture);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00223630

// ===== 0x223658 TexDictionaryStreamRead223658 (was 00223658_TexDictionaryStreamRead223658.cpp) =====
// 0x223658 TexDictionaryStreamRead223658(stream) (RenderWare's RwTexDictionaryStreamRead): finds the struct chunk
// (0x249C28 type 1; a version outside 0x35000..0x37002 reports error 0x80000004 through 0x24A120 / 0x24A068 and
// returns NULL) and reads it (0x24D518: the texture count at sp + 0, the device id at sp + 2; a short read returns
// NULL). A device id that is set must match the device's (0x225678 request 0x16 on 0x730FD8) when that is set too.
// Then a dictionary is created (0x22AAC8) and for each texture a texture-native chunk (type 0x15, same version
// check) is read by the driver's reader (0x730FC8 +0xB0), its plugin data read (0x24DC20 with 0x5C0448) and the
// texture added (0x22AF48). Last the dictionary's own plugin data (0x24DC20 with 0x5C0460); any failure on the way
// destroys the dictionary's textures (0x22AC58 with 0x223630) and the dictionary (0x22ABB0) and returns NULL.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00223658 {
PS2X_DECOMP(0x223658, TexDictionaryStreamRead223658, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xE0);
    static const uint32_t kAt[8] = {0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    std::memcpy(&rdram[frame.at(0x50)], &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        std::memcpy(&ctx->r[30], &rdram[frame.at(0x50)], 16);
        ret(ctx, v0);
    };
    const uint32_t sp = frame.at(0);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t header = sp + 0u, length = sp + 0x30u, version = sp + 0x34u, texture = sp + 0x38u;
    auto findChunk = [&](uint32_t type) // 0x249C28(stream, type, &length, &version)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, type);
        setReg(ctx, 6, length);
        setReg(ctx, 7, version);
        return call(rdram, ctx, runtime, 0x249C28u);
    };
    auto versionOk = [&]() { return g.ld32(version) - 0x35000u < 0x2003u; };
    auto reportBadVersion = [&]()
    {
        g.st32(sp + 0x20u, 1);
        g.st32(sp + 0x24u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {sp + 0x20u});
        finish(0);
    };

    if (findChunk(1) == 0)
        return finish(0);
    if (!versionOk())
    {
        setReg(ctx, 6, g.ld32(length));
        return reportBadVersion();
    }
    g.st32(header, 0);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, header);
    setReg(ctx, 6, g.ld32(length));
    if (call(rdram, ctx, runtime, 0x24D518u) != g.ld32(length))
        return finish(0);

    g.st16(sp + 0x10u, 0);
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 0x16u, sp + 0x10u, 0u, 0u});
    const uint32_t deviceId = g.ld8(sp + 0x10u);
    g.st16(sp + 0x10u, static_cast<uint16_t>(deviceId));
    if (deviceId != 0 && g.ld16(header + 2u) != 0 && deviceId != g.ld16(header + 2u))
        return finish(0);

    const uint32_t dictionary = call(rdram, ctx, runtime, 0x22AAC8u);
    if (dictionary == 0)
        return finish(0);
    auto destroy = [&]()
    {
        call(rdram, ctx, runtime, 0x22AC58u, {dictionary, 0x223630u, 0u});
        call(rdram, ctx, runtime, 0x22ABB0u, {dictionary});
        finish(0);
    };

    for (;;) // the texture count counts down through 0xFFFF
    {
        const uint16_t left = static_cast<uint16_t>(g.ld16(header) - 1u);
        g.st16(header, left);
        if (left == 0xFFFFu)
            break;
        if (findChunk(0x15) == 0)
            return destroy();
        if (!versionOk())
        {
            call(rdram, ctx, runtime, 0x22AC58u, {dictionary, 0x223630u, 0u});
            call(rdram, ctx, runtime, 0x22ABB0u, {dictionary});
            return reportBadVersion();
        }
        const uint32_t reader = g.ld32(0x730FC8u + 0xB0u);
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, texture);
        setReg(ctx, 6, g.ld32(length));
        if (call(rdram, ctx, runtime, reader) == 0)
        {
            setReg(ctx, 6, g.ld32(texture));
            return destroy();
        }
        const uint32_t tex = g.ld32(texture);
        if (tex == 0)
        {
            setReg(ctx, 6, tex);
            return destroy();
        }
        setReg(ctx, 4, 0x5C0448u);
        setReg64(ctx, 5, stream);
        setReg(ctx, 6, tex);
        if (call(rdram, ctx, runtime, 0x24DC20u) == 0)
            return destroy();
        call(rdram, ctx, runtime, 0x22AF48u, {dictionary, g.ld32(texture)});
    }
    setReg(ctx, 4, 0x5C0460u);
    setReg64(ctx, 5, stream);
    setReg(ctx, 6, dictionary);
    if (call(rdram, ctx, runtime, 0x24DC20u) != 0)
        return finish(dictionary);
    destroy();
}
} // namespace fn_00223658

// ===== 0x223938 SetDepthScale (was 00223938_SetDepthScale.cpp) =====
// 0x223938 SetDepthScale(cam): from the near / far floats of the current record (0x730FC8 +0x18 / +0x1C; the range
// pulled in by 1/10000 of it at each end) and cam's +0x80 / +0x84 (used as they are when cam->+0x14 is 2, as
// 1/value otherwise): cam+0x8C = (far' - near') / (1/+0x84 - 1/+0x80) and cam+0x90 = (far' + near' - that *
// (1/+0x84 + 1/+0x80)) / 2. Returns cam; f0 = +0x90.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00223938 {
PS2X_DECOMP(0x223938, SetDepthScale, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    float farZ = g.ldf(0x730FE4u), nearZ = g.ldf(0x730FE0u);
    float a, b;
    if (g.ld32(cam + 0x14) == 2)
    {
        a = g.ldf(cam + 0x84);
        b = g.ldf(cam + 0x80);
    }
    else
    {
        a = div_s(1.0f, g.ldf(cam + 0x84));
        b = div_s(1.0f, g.ldf(cam + 0x80));
    }
    const float pad = mul_s(sub_s(farZ, nearZ), fbits(0x38D1B717u));
    const float diff = sub_s(a, b), sum = add_s(a, b);
    nearZ = add_s(nearZ, pad);
    farZ = sub_s(farZ, pad);
    const float scale = div_s(sub_s(farZ, nearZ), diff);
    g.stf(cam + 0x8C, scale);
    const float offset = mul_s(sub_s(add_s(farZ, nearZ), mul_s(scale, sum)), 0.5f);
    g.stf(cam + 0x90, offset);
    ctx->f[0] = offset;
    ret(ctx, cam);
}
} // namespace fn_00223938

// ===== 0x2239E8 BuildViewFrustum (was 002239e8_BuildViewFrustum.cpp) =====
// 0x2239E8 BuildViewFrustum(cam): from the camera's matrix (*(cam+4) + 0x50: right +0, up +0x10, at +0x20, pos
// +0x30), view window (+0x68 / +0x6C), view offset (+0x78 / +0x7C) and near / far (+0x80 / +0x84): the 4 near and
// 4 far corners (12 bytes each) at cam+0x124 and cam+0x154, and 6 planes (20 bytes each: normal, d, one byte per
// axis = 1 when that normal component's sign bit is clear) at cam+0x94: far (the at vector), near (minus it), then
// four sides from corner cross products, normalized as 0x24EA20 Vec3Normalize does. In the original's order of
// loads and stores. v0 = the last plane's z byte, f0 = its normal x.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include <array>
namespace fn_002239e8 {
PS2X_DECOMP(0x2239E8, BuildViewFrustum, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    struct V3
    {
        float x, y, z;
    };
    const uint32_t cam = arg(ctx, 0), pl = cam + 0x94, cn = cam + 0x124;
    const uint32_t m = g.ld32(cam + 4) + 0x50;
    auto ld3 = [&](uint32_t a) { return V3{g.ldf(a), g.ldf(a + 4), g.ldf(a + 8)}; };
    auto st3 = [&](uint32_t a, V3 v)
    {
        g.stf(a, v.x);
        g.stf(a + 4, v.y);
        g.stf(a + 8, v.z);
    };
    auto signBytes = [&](uint32_t n) // 1 per axis when the sign bit is clear, else 0
    {
        std::array<uint32_t, 3> b;
        for (uint32_t i = 0; i < 3; ++i)
            b[i] = static_cast<uint32_t>((static_cast<int32_t>(g.ld32(n + i * 4)) >> 31) + 1);
        return b;
    };
    auto dot = [&](uint32_t p, V3 n) // p . n
    { return add_s(add_s(mul_s(g.ldf(p), n.x), mul_s(g.ldf(p + 4), n.y)), mul_s(g.ldf(p + 8), n.z)); };

    // view offset o = right * -offX + up * offY
    const float nx = neg_s(g.ldf(cam + 0x78));
    V3 o{mul_s(g.ldf(m), nx), mul_s(g.ldf(m + 4), nx), mul_s(g.ldf(m + 8), nx)};
    const float oy = g.ldf(cam + 0x7C);
    o.x = add_s(o.x, mul_s(g.ldf(m + 0x10), oy));
    o.y = add_s(o.y, mul_s(g.ldf(m + 0x14), oy));
    o.z = add_s(o.z, mul_s(g.ldf(m + 0x18), oy));
    // the 4 corner directions at + (+-wx) right + (+-wy) up
    const float wx = g.ldf(cam + 0x68);
    V3 r{mul_s(g.ldf(m), wx), mul_s(g.ldf(m + 4), wx), mul_s(g.ldf(m + 8), wx)};
    V3 c{add_s(g.ldf(m + 0x20), r.x), add_s(g.ldf(m + 0x24), r.y), add_s(g.ldf(m + 0x28), r.z)};
    const float wy = g.ldf(cam + 0x6C);
    V3 u{mul_s(g.ldf(m + 0x10), wy), mul_s(g.ldf(m + 0x14), wy), mul_s(g.ldf(m + 0x18), wy)};
    c = {add_s(c.x, u.x), add_s(c.y, u.y), add_s(c.z, u.z)};
    r = {add_s(r.x, r.x), add_s(r.y, r.y), add_s(r.z, r.z)};
    u = {add_s(u.x, u.x), add_s(u.y, u.y), add_s(u.z, u.z)};
    st3(cn, c);
    c = {sub_s(c.x, r.x), sub_s(c.y, r.y), sub_s(c.z, r.z)};
    st3(cn + 0xC, c);
    c = {sub_s(c.x, u.x), sub_s(c.y, u.y), sub_s(c.z, u.z)};
    st3(cn + 0x18, c);
    c = {add_s(c.x, r.x), add_s(c.y, r.y), add_s(c.z, r.z)};
    st3(cn + 0x24, c);
    // corners: (o + pos) + (dir - o) * near / far; the near one replaces the direction
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t d = cn + i * 0xC, f = cn + 0x30 + i * 0xC;
        V3 s;
        s.x = sub_s(g.ldf(d), o.x);
        s.y = sub_s(g.ldf(d + 4), o.y);
        s.z = sub_s(g.ldf(d + 8), o.z);
        V3 p;
        p.x = add_s(o.x, g.ldf(m + 0x30));
        g.stf(d, p.x);
        p.y = add_s(o.y, g.ldf(m + 0x34));
        g.stf(d + 4, p.y);
        p.z = add_s(o.z, g.ldf(m + 0x38));
        g.stf(d + 8, p.z);
        p.x = add_s(p.x, mul_s(s.x, g.ldf(cam + 0x80)));
        g.stf(d, p.x);
        p.y = add_s(p.y, mul_s(s.y, g.ldf(cam + 0x80)));
        g.stf(d + 4, p.y);
        p.z = add_s(p.z, mul_s(s.z, g.ldf(cam + 0x80)));
        g.stf(d + 8, p.z);
        p.x = add_s(o.x, g.ldf(m + 0x30));
        g.stf(f, p.x);
        p.y = add_s(o.y, g.ldf(m + 0x34));
        g.stf(f + 4, p.y);
        p.z = add_s(o.z, g.ldf(m + 0x38));
        g.stf(f + 8, p.z);
        p.x = add_s(p.x, mul_s(s.x, g.ldf(cam + 0x84)));
        g.stf(f, p.x);
        p.y = add_s(p.y, mul_s(s.y, g.ldf(cam + 0x84)));
        g.stf(f + 4, p.y);
        p.z = add_s(p.z, mul_s(s.z, g.ldf(cam + 0x84)));
        g.stf(f + 8, p.z);
    }
    // plane 0 (far): normal = at, through far corner 0
    g.stu64(pl, g.ldu64(m + 0x20));
    g.st32(pl + 8, g.ld32(m + 0x28));
    {
        const V3 at = ld3(m + 0x20);
        const float d = dot(cn + 0x30, at);
        const auto b = signBytes(pl);
        g.st8(pl + 0x10, static_cast<uint8_t>(b[0]));
        g.st8(pl + 0x11, static_cast<uint8_t>(b[1]));
        g.stf(pl + 0xC, d);
        g.st8(pl + 0x12, static_cast<uint8_t>(b[2]));
    }
    // plane 1 (near): minus that normal, through near corner 0
    {
        const V3 n0 = ld3(pl);
        const V3 n{neg_s(n0.x), neg_s(n0.y), neg_s(n0.z)};
        st3(pl + 0x14, n);
        const float d = dot(cn, n);
        const auto b = signBytes(pl + 0x14);
        g.st8(pl + 0x24, static_cast<uint8_t>(b[0]));
        g.st8(pl + 0x25, static_cast<uint8_t>(b[1]));
        g.st8(pl + 0x26, static_cast<uint8_t>(b[2]));
        g.stf(pl + 0x20, d);
    }
    // the four sides: n = e1 x e2 (planes 2, 4) or e2 x e1 (planes 3, 5), stored and normalized, d = n . a near
    // corner
    uint32_t lastZ = 0;
    auto side = [&](uint32_t at, V3 e1, V3 e2, bool e2xe1, uint32_t nearCorner, bool lastOrder)
    {
        V3 n;
        if (!e2xe1)
        {
            n.x = sub_s(mul_s(e1.y, e2.z), mul_s(e1.z, e2.y));
            n.y = sub_s(mul_s(e1.z, e2.x), mul_s(e1.x, e2.z));
            n.z = sub_s(mul_s(e1.x, e2.y), mul_s(e1.y, e2.x));
            g.stf(at + 8, n.z);
            g.stf(at + 4, n.y);
            g.stf(at, n.x);
        }
        else
        {
            n.x = sub_s(mul_s(e2.y, e1.z), mul_s(e2.z, e1.y));
            n.y = sub_s(mul_s(e2.z, e1.x), mul_s(e2.x, e1.z));
            n.z = sub_s(mul_s(e2.x, e1.y), mul_s(e2.y, e1.x));
            g.stf(at + 4, n.y);
            g.stf(at + 8, n.z);
            g.stf(at, n.x);
        }
        const float len = sqrt_s(add_s(add_s(mul_s(n.x, n.x), mul_s(n.y, n.y)), mul_s(n.z, n.z)));
        const float k = lt_s(0.0f, len) ? div_s(1.0f, len) : len;
        const V3 s = ld3(at);
        n = {mul_s(s.x, k), mul_s(s.y, k), mul_s(s.z, k)};
        st3(at, n);
        const float d = dot(nearCorner, n);
        const auto b = signBytes(at);
        if (lastOrder)
        {
            g.st8(at + 0x12, static_cast<uint8_t>(b[2]));
            g.st8(at + 0x10, static_cast<uint8_t>(b[0]));
            g.st8(at + 0x11, static_cast<uint8_t>(b[1]));
        }
        else
        {
            g.st8(at + 0x10, static_cast<uint8_t>(b[0]));
            g.st8(at + 0x11, static_cast<uint8_t>(b[1]));
            g.st8(at + 0x12, static_cast<uint8_t>(b[2]));
        }
        g.stf(at + 0xC, d);
        lastZ = b[2];
        ctx->f[0] = n.x;
    };
    auto diff = [&](uint32_t a, uint32_t b)
    {
        const V3 va = ld3(a), vb = ld3(b);
        return V3{sub_s(va.x, vb.x), sub_s(va.y, vb.y), sub_s(va.z, vb.z)};
    };
    const V3 e1 = diff(cn + 0xC, cn + 0x3C);                                 // near 1 - far 1
    side(pl + 0x28, e1, diff(cn + 0x48, cn + 0x3C), false, cn + 0xC, false);  // far 2 - far 1
    side(pl + 0x3C, e1, diff(cn + 0x30, cn + 0x3C), true, cn + 0xC, false);   // far 0 - far 1
    const V3 e3 = diff(cn + 0x24, cn + 0x54);                                // near 3 - far 3
    side(pl + 0x50, e3, diff(cn + 0x30, cn + 0x54), false, cn + 0x24, false); // far 0 - far 3
    side(pl + 0x64, e3, diff(cn + 0x48, cn + 0x54), true, cn + 0x24, true);   // far 2 - far 3
    setReg64(ctx, 2, sext(lastZ));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002239e8

// ===== 0x2242D0 BuildTexProjection2242D0 (was 002242d0_BuildTexProjection2242D0.cpp) =====
// 0x2242D0 BuildTexProjection2242D0(obj): from the matrix at [obj+4]+0x50 (rows at +0, +0x10, +0x20, +0x30) and
// the scales at obj+0x70 / +0x74 and offsets at +0x78 / +0x7C builds a 4x4 matrix at obj+0x20: column 0 is
// row0 * (-sx/2) + row2 * (1/2 - (-sx/2) * ox), column 1 the same with row1, sy and oy (+ instead of -),
// column 2 is row2, and the bottom row holds 1/2 - (column . row3 + the row2 factor) and -(row2 . row3).
// Then 0x24B528(obj+0x20, 0) runs. Returns obj.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_002242d0 {
PS2X_DECOMP(0x2242D0, BuildTexProjection2242D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t obj = arg(ctx, 0);
    const uint32_t out = obj + 0x20u;
    const uint32_t tmp = frame.at(0);
    const float half = 0.5f, minusHalf = -0.5f;

    // one column: f = scale * -1/2, then row * f + row2 * (1/2 -/+ f * offset)
    float x = 0, y = 0, z = 0, w = 0;
    uint32_t rows = 0;
    for (int col = 0; col < 2; ++col)
    {
        const float scale = g.ldf(obj + (col ? 0x74u : 0x70u));
        float f = mul_s(scale, minusHalf);
        rows = g.ld32(obj + 4u) + 0x50u;
        const uint32_t row = rows + (col ? 0x10u : 0u);
        x = mul_s(g.ldf(row), f);
        g.stf(tmp, x);
        y = mul_s(g.ldf(row + 4u), f);
        g.stf(tmp + 4u, y);
        z = mul_s(g.ldf(row + 8u), f);
        g.stf(tmp + 8u, z);
        const float fo = mul_s(f, g.ldf(obj + (col ? 0x7Cu : 0x78u)));
        f = col ? add_s(fo, half) : sub_s(half, fo);
        x = add_s(x, mul_s(g.ldf(rows + 0x20u), f));
        g.stf(tmp, x);
        y = add_s(y, mul_s(g.ldf(rows + 0x24u), f));
        g.stf(tmp + 4u, y);
        z = add_s(z, mul_s(g.ldf(rows + 0x28u), f));
        g.stf(tmp + 8u, z);
        const uint32_t c = out + (col ? 4u : 0u);
        g.stf(c, x);
        g.stf(c + 0x10u, y);
        g.stf(c + 0x20u, z);
        const float px = mul_s(g.ldf(rows + 0x30u), x);
        const float py = mul_s(g.ldf(rows + 0x34u), y);
        const float pz = mul_s(g.ldf(rows + 0x38u), z);
        w = sub_s(half, add_s(f, add_s(add_s(px, py), pz)));
        g.stf(c + 0x30u, w);
    }
    // column 2 is row 2 itself
    g.stf(out + 8u, g.ldf(rows + 0x20u));
    g.stf(out + 0x18u, g.ldf(rows + 0x24u));
    g.stf(out + 0x28u, g.ldf(rows + 0x28u));
    const float r0 = g.ldf(rows + 0x20u), r1 = g.ldf(rows + 0x24u), r2 = g.ldf(rows + 0x28u);
    const float d = neg_s(add_s(add_s(mul_s(g.ldf(rows + 0x30u), r0), mul_s(g.ldf(rows + 0x34u), r1)),
                                mul_s(g.ldf(rows + 0x38u), r2)));
    g.stf(out + 0x38u, d);
    ctx->f[0] = mul_s(g.ldf(rows + 0x38u), r2);
    ctx->f[1] = d;
    ctx->f[6] = w;
    setReg(ctx, 2, rows - 0x50u);
    setReg(ctx, 3, rows);
    call(rdram, ctx, runtime, 0x24B528u, {out, 0u});
    return ret(ctx, obj);
}
} // namespace fn_002242d0

// ===== 0x2244A8 BuildPerspClipPlanes2244A8 (was 002244a8_BuildPerspClipPlanes2244A8.cpp) =====
// 0x2244A8 BuildPerspClipPlanes2244A8(camera) (RenderWare's camera frustum build for a perspective camera): the 8
// frustum corners at camera +0x124 (near quad then far quad, 12 bytes each) are made in camera space from the view
// offset (+0x68 / +0x6C), view window (+0x78 / +0x7C) and the near / far distances (+0x80 / +0x84), then moved into
// world space by the frame's matrix (0x24EBE8(corners, corners, 8, frame +0x50)). The 6 planes at +0x94 (normal,
// distance, three "normal component is not negative" bytes; 0x14 each) follow: near = the frame's at vector (+0x70)
// through far corner 0... far its negation through corner 0; left / top from cross products of corner edges,
// normalised (1 / length when the length is positive, else the length itself scales them); right / bottom are their
// negations through the far corner 3 (+0x24).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_002244a8 {
PS2X_DECOMP(0x2244A8, BuildPerspClipPlanes2244A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    static const uint32_t kAt[4] = {0x60, 0x50, 0x40, 0x30}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    g.stf(frame.at(0x70), ctx->f[20]);
    float *f = ctx->f;
    const uint32_t sp = frame.at(0);
    const uint32_t cam = reg(ctx, 4);
    const uint32_t c = cam + 0x124u; // the corners
    const uint32_t p = cam + 0x94u;  // the planes
    // a plane's three sign bytes: 1 where the stored normal component's sign bit is clear
    auto signs = [&](uint32_t normal, uint32_t to)
    {
        for (uint32_t k = 0; k < 3; ++k)
            g.st8(to + k, static_cast<uint8_t>((static_cast<int32_t>(g.ld32(normal + 4u * k)) >> 31) + 1));
    };

    // the corners in camera space
    f[20] = 1.0f;
    f[1] = g.ldf(cam + 0x80u); // near
    f[2] = g.ldf(cam + 0x78u);
    f[9] = sub_s(f[20], f[1]);
    f[3] = g.ldf(cam + 0x68u);
    f[2] = neg_s(f[2]);
    f[5] = g.ldf(cam + 0x6Cu);
    f[0] = g.ldf(cam + 0x84u); // far
    f[4] = neg_s(f[3]);
    const uint32_t frameObj = g.ld32(cam + 4u);
    f[10] = g.ldf(cam + 0x7Cu);
    f[11] = mul_s(f[9], f[2]);
    g.stf(cam + 0x150u, f[1]);
    f[8] = sub_s(f[20], f[0]);
    g.stf(cam + 0x144u, f[1]);
    g.stf(cam + 0x138u, f[1]);
    f[7] = add_s(f[4], f[11]);
    g.stf(c + 8u, f[1]);
    f[6] = add_s(f[3], f[11]);
    g.stf(cam + 0x180u, f[0]);
    f[11] = mul_s(f[8], f[2]);
    g.stf(cam + 0x174u, f[0]);
    f[1] = neg_s(f[5]);
    g.stf(cam + 0x168u, f[0]);
    g.stf(c + 0x38u, f[0]);
    f[4] = add_s(f[4], f[11]);
    f[3] = add_s(f[3], f[11]);
    g.stf(cam + 0x124u, f[6]);
    g.stf(cam + 0x148u, f[6]);
    f[11] = mul_s(f[9], f[10]);
    g.stf(cam + 0x13Cu, f[7]);
    g.stf(c + 0xCu, f[7]);
    g.stf(cam + 0x178u, f[3]);
    f[2] = add_s(f[1], f[11]);
    g.stf(c + 0x30u, f[3]);
    f[0] = add_s(f[5], f[11]);
    g.stf(cam + 0x16Cu, f[4]);
    f[11] = mul_s(f[8], f[10]);
    g.stf(c + 0x3Cu, f[4]);
    g.stf(cam + 0x134u, f[0]);
    g.stf(c + 4u, f[0]);
    f[5] = add_s(f[5], f[11]);
    g.stf(cam + 0x14Cu, f[2]);
    f[1] = add_s(f[1], f[11]);
    g.stf(c + 0x1Cu, f[2]);
    g.stf(cam + 0x164u, f[5]);
    g.stf(c + 0x34u, f[5]);
    g.stf(cam + 0x17Cu, f[1]);
    g.stf(c + 0x4Cu, f[1]);
    call(rdram, ctx, runtime, 0x24EBE8u, {c, c, 8u, frameObj + 0x50u}); // into world space

    // near: the frame's at vector, through far corner 0
    for (uint32_t b = 0; b < 12; ++b)
        g.st8(p + b, g.ld8(frameObj + 0x70u + b));
    f[2] = g.ldf(p);
    f[0] = mul_s(g.ldf(c + 0x30u), f[2]);
    f[4] = g.ldf(p + 4u);
    f[1] = mul_s(g.ldf(c + 0x34u), f[4]);
    f[2] = g.ldf(p + 8u);
    f[3] = mul_s(g.ldf(c + 0x38u), f[2]);
    f[0] = add_s(f[0], f[1]);
    f[0] = add_s(f[0], f[3]);
    g.stf(p + 0xCu, f[0]);
    g.st8(p + 0x11u, static_cast<uint8_t>((static_cast<int32_t>(g.ld32(p + 4u)) >> 31) + 1));
    g.st8(p + 0x12u, static_cast<uint8_t>((static_cast<int32_t>(g.ld32(p + 8u)) >> 31) + 1));
    g.st8(p + 0x10u, static_cast<uint8_t>((static_cast<int32_t>(g.ld32(p)) >> 31) + 1));
    // far: the negation, through near corner 0
    f[0] = neg_s(g.ldf(p));
    f[4] = neg_s(f[4]);
    f[2] = neg_s(f[2]);
    g.stf(p + 0x14u, f[0]);
    g.stf(p + 0x18u, f[4]);
    g.stf(p + 0x1Cu, f[2]);
    f[1] = mul_s(g.ldf(cam + 0x124u), f[0]);
    f[3] = mul_s(g.ldf(c + 4u), f[4]);
    f[5] = mul_s(g.ldf(c + 8u), f[2]);
    f[1] = add_s(f[1], f[3]);
    f[1] = add_s(f[1], f[5]);
    signs(p + 0x14u, p + 0x24u);
    g.stf(p + 0x20u, f[1]);

    // left: (corner 1 - far corner 1) x (far corner 2 - far corner 1), normalised
    f[2] = g.ldf(c + 0x3Cu);
    f[8] = g.ldf(c + 0x40u);
    f[1] = g.ldf(c + 0x44u);
    f[7] = sub_s(g.ldf(c + 0xCu), f[2]);
    f[6] = sub_s(g.ldf(c + 0x10u), f[8]);
    f[5] = sub_s(g.ldf(c + 0x14u), f[1]);
    g.stf(sp + 0u, f[7]);
    g.stf(sp + 4u, f[6]);
    g.stf(sp + 8u, f[5]);
    f[0] = sub_s(g.ldf(c + 0x48u), f[2]);
    f[4] = sub_s(g.ldf(c + 0x4Cu), f[8]);
    f[3] = sub_s(g.ldf(c + 0x50u), f[1]);
    g.stf(sp + 0x10u, f[0]);
    g.stf(sp + 0x14u, f[4]);
    g.stf(sp + 0x18u, f[3]);
    f[1] = mul_s(f[6], f[3]);
    f[6] = mul_s(f[6], f[0]);
    f[2] = mul_s(f[7], f[4]);
    f[0] = mul_s(f[5], f[0]);
    f[7] = mul_s(f[7], f[3]);
    f[5] = mul_s(f[5], f[4]);
    f[2] = sub_s(f[2], f[6]);
    f[0] = sub_s(f[0], f[7]);
    f[1] = sub_s(f[1], f[5]);
    g.stf(p + 0x30u, f[2]);
    g.stf(p + 0x2Cu, f[0]);
    g.stf(p + 0x28u, f[1]);
    f[1] = mul_s(f[1], f[1]);
    f[0] = mul_s(f[0], f[0]);
    f[2] = mul_s(f[2], f[2]);
    f[1] = add_s(f[1], f[0]);
    f[1] = add_s(f[1], f[2]);
    f[8] = sqrt_s(f[1]);
    f[0] = 0.0f;
    const bool leftPositive = setCC(ctx, lt_s(f[0], f[8]));
    f[0] = g.ldf(p + 0x28u);
    if (leftPositive)
        f[8] = div_s(f[20], f[8]);
    f[1] = g.ldf(p + 0x2Cu);
    f[2] = g.ldf(p + 0x30u);
    f[0] = mul_s(f[0], f[8]);
    f[1] = mul_s(f[1], f[8]);
    f[2] = mul_s(f[2], f[8]);
    g.stf(p + 0x28u, f[0]);
    g.stf(p + 0x2Cu, f[1]);
    g.stf(p + 0x30u, f[2]);
    f[3] = mul_s(g.ldf(c + 0xCu), f[0]);
    f[4] = mul_s(g.ldf(c + 0x10u), f[1]);
    f[5] = mul_s(g.ldf(c + 0x14u), f[2]);
    f[3] = add_s(f[3], f[4]);
    f[3] = add_s(f[3], f[5]);
    signs(p + 0x28u, p + 0x38u);
    g.stf(p + 0x34u, f[3]);

    // top: (far corner 0 - far corner 1) x (corner 1 - far corner 1), normalised
    f[2] = sub_s(g.ldf(c + 0x30u), g.ldf(c + 0x3Cu));
    f[4] = sub_s(g.ldf(c + 0x34u), g.ldf(c + 0x40u));
    f[3] = sub_s(g.ldf(c + 0x38u), g.ldf(c + 0x44u));
    g.stf(sp + 0x10u, f[2]);
    g.stf(sp + 0x14u, f[4]);
    g.stf(sp + 0x18u, f[3]);
    f[1] = g.ldf(sp + 8u);
    f[0] = g.ldf(sp + 0u);
    f[6] = mul_s(f[2], f[1]);
    f[1] = mul_s(f[4], f[1]);
    f[5] = g.ldf(sp + 4u);
    f[4] = mul_s(f[4], f[0]);
    f[0] = mul_s(f[3], f[0]);
    f[2] = mul_s(f[2], f[5]);
    f[3] = mul_s(f[3], f[5]);
    f[0] = sub_s(f[0], f[6]);
    f[2] = sub_s(f[2], f[4]);
    f[1] = sub_s(f[1], f[3]);
    g.stf(p + 0x40u, f[0]);
    g.stf(p + 0x44u, f[2]);
    g.stf(p + 0x3Cu, f[1]);
    f[1] = mul_s(f[1], f[1]);
    f[0] = mul_s(f[0], f[0]);
    f[2] = mul_s(f[2], f[2]);
    f[1] = add_s(f[1], f[0]);
    f[1] = add_s(f[1], f[2]);
    f[8] = sqrt_s(f[1]);
    f[0] = 0.0f;
    const bool topPositive = setCC(ctx, lt_s(f[0], f[8]));
    f[4] = g.ldf(p + 0x3Cu);
    if (topPositive)
    {
        f[0] = 1.0f;
        f[8] = div_s(f[0], f[8]);
    }
    f[5] = g.ldf(p + 0x40u);
    f[6] = g.ldf(p + 0x44u);
    f[4] = mul_s(f[4], f[8]);
    f[5] = mul_s(f[5], f[8]);
    f[6] = mul_s(f[6], f[8]);
    g.stf(p + 0x3Cu, f[4]);
    g.stf(p + 0x40u, f[5]);
    g.stf(p + 0x44u, f[6]);
    f[1] = mul_s(g.ldf(c + 0xCu), f[4]);
    f[0] = mul_s(g.ldf(c + 0x10u), f[5]);
    f[2] = mul_s(g.ldf(c + 0x14u), f[6]);
    f[1] = add_s(f[1], f[0]);
    f[1] = add_s(f[1], f[2]);
    signs(p + 0x3Cu, p + 0x4Cu);
    g.stf(p + 0x48u, f[1]);

    // right: the left plane negated, through corner 3 (+0x24)
    f[0] = neg_s(g.ldf(p + 0x28u));
    f[1] = neg_s(g.ldf(p + 0x2Cu));
    f[2] = neg_s(g.ldf(p + 0x30u));
    g.stf(p + 0x50u, f[0]);
    g.stf(p + 0x54u, f[1]);
    g.stf(p + 0x58u, f[2]);
    f[3] = mul_s(g.ldf(c + 0x24u), f[0]);
    f[7] = mul_s(g.ldf(c + 0x28u), f[1]);
    f[8] = mul_s(g.ldf(c + 0x2Cu), f[2]);
    f[3] = add_s(f[3], f[7]);
    f[3] = add_s(f[3], f[8]);
    signs(p + 0x50u, p + 0x60u);
    g.stf(p + 0x5Cu, f[3]);
    // bottom: the top plane negated, through corner 3
    f[4] = neg_s(f[4]);
    f[5] = neg_s(f[5]);
    g.stf(p + 0x64u, f[4]);
    f[6] = neg_s(f[6]);
    g.stf(p + 0x68u, f[5]);
    g.stf(p + 0x6Cu, f[6]);
    f[0] = mul_s(g.ldf(c + 0x24u), f[4]);
    f[1] = mul_s(g.ldf(c + 0x28u), f[5]);
    f[2] = mul_s(g.ldf(c + 0x2Cu), f[6]);
    f[0] = add_s(f[0], f[1]);
    f[0] = add_s(f[0], f[2]);
    signs(p + 0x64u, p + 0x74u);
    g.stf(p + 0x70u, f[0]);

    setReg64(ctx, 2, sext(static_cast<uint32_t>((static_cast<int32_t>(g.ld32(p + 0x6Cu)) >> 31) + 1)));
    for (int i = 0; i < 4; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
    f[20] = g.ldf(frame.at(0x70));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002244a8

// ===== 0x224A00 BuildTexProjectionB224A00 (was 00224a00_BuildTexProjectionB224A00.cpp) =====
// 0x224A00 BuildTexProjectionB224A00(obj): from the matrix at [obj+4]+0x50 (rows at +0, +0x10, +0x20, +0x30) and
// the scales at obj+0x70 / +0x74 and offsets at +0x78 / +0x7C builds a 4x4 matrix at obj+0x20 (the variant of
// 0x2242D0 without the 1/2 offsets): column 0 is row0 * (-sx/2) + row2 * (-(-sx/2) * ox), column 1 is
// row1 * (-sy/2) + row2 * ((-sy/2) * oy),
// column 2 is row2, and the bottom row holds 1/2 - (column . row3 + the row2 factor) and -(row2 . row3).
// Then 0x24B528(obj+0x20, 0) runs. Returns obj.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00224a00 {
PS2X_DECOMP(0x224A00, BuildTexProjectionB224A00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t obj = arg(ctx, 0);
    const uint32_t out = obj + 0x20u;
    const uint32_t tmp = frame.at(0);
    const float half = 0.5f, minusHalf = -0.5f;

    // one column: f = scale * -1/2, then row * f + row2 * (1/2 -/+ f * offset)
    float x = 0, y = 0, z = 0, w = 0;
    uint32_t rows = 0;
    for (int col = 0; col < 2; ++col)
    {
        const float scale = g.ldf(obj + (col ? 0x74u : 0x70u));
        float f = mul_s(scale, minusHalf);
        rows = g.ld32(obj + 4u) + 0x50u;
        const uint32_t row = rows + (col ? 0x10u : 0u);
        x = mul_s(g.ldf(row), f);
        g.stf(tmp, x);
        y = mul_s(g.ldf(row + 4u), f);
        g.stf(tmp + 4u, y);
        z = mul_s(g.ldf(row + 8u), f);
        g.stf(tmp + 8u, z);
        const float fo = mul_s(f, g.ldf(obj + (col ? 0x7Cu : 0x78u)));
        f = col ? fo : neg_s(fo);
        x = add_s(x, mul_s(g.ldf(rows + 0x20u), f));
        g.stf(tmp, x);
        y = add_s(y, mul_s(g.ldf(rows + 0x24u), f));
        g.stf(tmp + 4u, y);
        z = add_s(z, mul_s(g.ldf(rows + 0x28u), f));
        g.stf(tmp + 8u, z);
        const uint32_t c = out + (col ? 4u : 0u);
        g.stf(c, x);
        g.stf(c + 0x10u, y);
        g.stf(c + 0x20u, z);
        const float px = mul_s(g.ldf(rows + 0x30u), x);
        const float py = mul_s(g.ldf(rows + 0x34u), y);
        const float pz = mul_s(g.ldf(rows + 0x38u), z);
        w = sub_s(half, add_s(f, add_s(add_s(px, py), pz)));
        g.stf(c + 0x30u, w);
    }
    // column 2 is row 2 itself
    g.stf(out + 8u, g.ldf(rows + 0x20u));
    g.stf(out + 0x18u, g.ldf(rows + 0x24u));
    g.stf(out + 0x28u, g.ldf(rows + 0x28u));
    const float r0 = g.ldf(rows + 0x20u), r1 = g.ldf(rows + 0x24u), r2 = g.ldf(rows + 0x28u);
    const float d = neg_s(add_s(add_s(mul_s(g.ldf(rows + 0x30u), r0), mul_s(g.ldf(rows + 0x34u), r1)),
                                mul_s(g.ldf(rows + 0x38u), r2)));
    g.stf(out + 0x38u, d);
    ctx->f[0] = mul_s(g.ldf(rows + 0x38u), r2);
    ctx->f[1] = d;
    ctx->f[6] = w;
    setReg(ctx, 2, rows - 0x50u);
    setReg(ctx, 3, rows);
    call(rdram, ctx, runtime, 0x24B528u, {out, 0u});
    return ret(ctx, obj);
}
} // namespace fn_00224a00

// ===== 0x224BD8 DestroyByKindFull (was 00224bd8_DestroyByKindFull.cpp) =====
// 0x224BD8 DestroyByKindFull(obj): kind (+0x14) 1: 0x2242D0(obj) and 0x2239E8(obj); else 0x224A00(obj) and
// 0x2244A8(obj); then 0x222D28(obj + 0x10C, obj + 0x124, 8); returns obj.
#include "ps2x_decomp.h"
namespace fn_00224bd8 {
PS2X_DECOMP(0x224BD8, DestroyByKindFull, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t kind = g.ld32(obj + 0x14u);
    setReg(ctx, 3, 1);
    setReg(ctx, 2, kind);
    if (kind == 1)
    {
        call(rdram, ctx, runtime, 0x2242D0u);
        call(rdram, ctx, runtime, 0x2239E8u, {obj});
    }
    else
    {
        call(rdram, ctx, runtime, 0x224A00u, {obj});
        call(rdram, ctx, runtime, 0x2244A8u, {obj});
    }
    call(rdram, ctx, runtime, 0x222D28u, {obj + 0x10Cu, obj + 0x124u, 8});
    return ret(ctx, obj);
}
} // namespace fn_00224bd8

// ===== 0x224C48 DestroyByKindThenClear (was 00224c48_DestroyByKindThenClear.cpp) =====
// 0x224C48 DestroyByKindThenClear(obj): 0x2239E8(obj) when the kind at +0x14 is 1, else 0x2244A8(obj); then returns
// 0x222D28(obj + 0x10C, obj + 0x124, 8).
#include "ps2x_decomp.h"
namespace fn_00224c48 {
PS2X_DECOMP(0x224C48, DestroyByKindThenClear, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t kind = g.ld32(obj + 0x14u);
    setReg(ctx, 3, 1);
    setReg(ctx, 2, kind);
    call(rdram, ctx, runtime, kind == 1 ? 0x2239E8u : 0x2244A8u, {obj});
    call(rdram, ctx, runtime, 0x222D28u, {obj + 0x10Cu, obj + 0x124u, 8});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00224c48

// ===== 0x224CA0 CallEngine70AndReset (was 00224ca0_CallEngine70AndReset.cpp) =====
// 0x224CA0 CallEngine70AndReset(obj): the engine function at 0x731038 (0x730FC8 + 0x70)(0, obj, 0); when it worked
// clears the word at 0x730FC8 and returns obj, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00224ca0 {
PS2X_DECOMP(0x224CA0, CallEngine70AndReset, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t fn = g.ld32(rw_engine::kGlobals + 0x70u);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0, obj, 0});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    g.st32(rw_engine::kGlobals, 0);
    return ret(ctx, obj);
}
} // namespace fn_00224ca0

// ===== 0x224CF8 SetCurrentCameraAndStart (was 00224cf8_SetCurrentCameraAndStart.cpp) =====
// 0x224CF8 SetCurrentCameraAndStart(obj): stores obj at 0x730FC8, 0x2294C0(obj), then the engine function at
// 0x731014 (0x730FC8 + 0x4C)(0, obj, 0); when that worked 0x248AA8(obj) and returns obj, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00224cf8 {
PS2X_DECOMP(0x224CF8, SetCurrentCameraAndStart, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    g.st32(rw_engine::kGlobals, obj);
    call(rdram, ctx, runtime, 0x2294C0u);
    const uint32_t fn = g.ld32(rw_engine::kGlobals + 0x4Cu);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0, obj, 0});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x248AA8u, {obj});
    return ret(ctx, obj);
}
} // namespace fn_00224cf8

// ===== 0x224D58 ReleaseEngineSlot224D58 (was 00224d58_ReleaseEngineSlot224D58.cpp) =====
// 0x224D58 ReleaseEngineSlot224D58(x): unlinks the entry at +0 of the engine block 0x730FC8 + (the offset at 0x6B3E80) when
// there is one (0x24C418) and clears it; then counts down 0x6B3E84; returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00224d58 {
PS2X_DECOMP(0x224D58, ReleaseEngineSlot224D58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t slot = g.ld32(0x6B3E80u) + rw_engine::kGlobals + 0u;
    const uint32_t entry = g.ld32(slot);
    setReg(ctx, 3, slot - 0u);
    setReg(ctx, 2, 0x730000u);
    if (entry != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {entry});
        const uint32_t slot2 = g.ld32(0x6B3E80u) + rw_engine::kGlobals;
        g.st32(slot2 + 0u, 0);
    }
    const uint32_t count = g.ld32(0x6B3E84u) - 1u;
    g.st32(0x6B3E84u, count);
    setReg(ctx, 3, count);
    setReg(ctx, 1, 0x6B0000u);
    return ret(ctx, x);
}
} // namespace fn_00224d58

// ===== 0x224DD8 OpenFreeListPlugin224DD8 (was 00224dd8_OpenFreeListPlugin224DD8.cpp) =====
// 0x224DD8 OpenFreeListPlugin224DD8(instance, offset): an engine plugin's open callback. Keeps its offset in the engine instance at
// 0x6B3E80, creates its free list (0x24C338 RwFreeListCreateAndPreallocateSpace: entries of the size at 0x5C02D0, the count per
// block at gp - 0x7C6C, alignment 0x10, gp - 0x7C68 blocks preallocated in the space at 0x702D58, flags 0x40005) and stores it
// at the engine instance (0x730FC8) + that offset. With a list it counts the open (+1 at 0x6B3E84) and returns
// instance; else 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00224dd8 {
PS2X_DECOMP(0x224DD8, OpenFreeListPlugin224DD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint64_t instance = reg64(ctx, 4);
    g.st32(0x6B3E80u, reg(ctx, 5));
    setReg64(ctx, 16, instance); // s0 (the callee saves it)
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {g.ld32(0x5C02D0u), g.ld32(gp - 0x7C6Cu), 0x10u, g.ld32(gp - 0x7C68u), 0x702D58u, 0x40005u});
    g.st32(0x730FC8u + g.ld32(0x6B3E80u), list);
    uint64_t result = 0;
    if (list != 0)
    {
        g.st32(0x6B3E84u, g.ld32(0x6B3E84u) + 1u);
        result = instance;
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00224dd8

// ===== 0x224E68 RwCameraEndUpdate (was 00224e68_RwCameraEndUpdate.cpp) =====
// 0x224E68 RwCameraEndUpdate(camera) (RenderWare): calls the camera's own endUpdate function (+0x1C) with the same
// arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_00224e68 {
PS2X_DECOMP(0x224E68, RwCameraEndUpdate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    const uint32_t endUpdate = g.ld32(arg(ctx, 0) + 0x1C);
    setReg(ctx, 2, endUpdate);
    call(rdram, ctx, runtime, endUpdate);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00224e68

// ===== 0x224E88 RwCameraBeginUpdate (was 00224e88_RwCameraBeginUpdate.cpp) =====
// 0x224E88 RwCameraBeginUpdate(camera) (RenderWare): calls the camera's own beginUpdate function (+0x18) with the
// same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_00224e88 {
PS2X_DECOMP(0x224E88, RwCameraBeginUpdate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    const uint32_t beginUpdate = g.ld32(arg(ctx, 0) + 0x18);
    setReg(ctx, 2, beginUpdate); // v0 holds the pointer as the game calls through it
    call(rdram, ctx, runtime, beginUpdate);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00224e88

// ===== 0x224EA8 RwCameraSetViewOffset (was 00224ea8_RwCameraSetViewOffset.cpp) =====
// 0x224EA8 RwCameraSetViewOffset(camera, xy): copies the two floats at xy (any alignment) to camera+0x78. Then, if the
// camera has a frame (+4), 0x2264B8 RwFrameUpdateObjects(frame). Returns camera.
#include "ps2x_decomp.h"
namespace fn_00224ea8 {
PS2X_DECOMP(0x224EA8, RwCameraSetViewOffset, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t camera = arg(ctx, 0);
    g.stu64(camera + 0x78, g.ldu64(arg(ctx, 1)));
    if (const uint32_t frame = g.ld32(camera + 4); frame != 0)
        call(rdram, ctx, runtime, 0x2264B8u, {frame});
    ret(ctx, camera);
}
} // namespace fn_00224ea8

// ===== 0x224EF0 RwCameraSetNearClipPlane (was 00224ef0_RwCameraSetNearClipPlane.cpp) =====
// 0x224EF0 RwCameraSetNearClipPlane(camera, f12): camera+0x80 (near) = f12, then 0x223938 UpdateCameraZScale(camera).
// Then, if the camera has a frame (+4), 0x2264B8 RwFrameUpdateObjects(frame). Returns camera.
#include "ps2x_decomp.h"
namespace fn_00224ef0 {
PS2X_DECOMP(0x224EF0, RwCameraSetNearClipPlane, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t camera = arg(ctx, 0);
    g.stf(camera + 0x80, farg(ctx, 0));
    call(rdram, ctx, runtime, 0x223938u, {camera});
    if (const uint32_t frame = g.ld32(camera + 4); frame != 0)
        call(rdram, ctx, runtime, 0x2264B8u, {frame});
    ret(ctx, camera);
}
} // namespace fn_00224ef0

// ===== 0x224F30 RwCameraSetFarClipPlane (was 00224f30_RwCameraSetFarClipPlane.cpp) =====
// 0x224F30 RwCameraSetFarClipPlane(camera, f12): camera+0x84 (far) = f12, then 0x223938 UpdateCameraZScale(camera).
// Then, if the camera has a frame (+4), 0x2264B8 RwFrameUpdateObjects(frame). Returns camera.
#include "ps2x_decomp.h"
namespace fn_00224f30 {
PS2X_DECOMP(0x224F30, RwCameraSetFarClipPlane, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t camera = arg(ctx, 0);
    g.stf(camera + 0x84, farg(ctx, 0));
    call(rdram, ctx, runtime, 0x223938u, {camera});
    if (const uint32_t frame = g.ld32(camera + 4); frame != 0)
        call(rdram, ctx, runtime, 0x2264B8u, {frame});
    ret(ctx, camera);
}
} // namespace fn_00224f30

// ===== 0x224F70 SphereInFrustum (was 00224f70_SphereInFrustum.cpp) =====
// 0x224F70 SphereInFrustum(view, sphere): tests the sphere (x, y, z, r) against the 6 planes (20 bytes each) at
// view+0x94. Outside any plane: counts gp-0x7C5C, returns 0. Else, when plane 1's distance is below -1 and
// r / -distance is below the float at gp-0x7C64 (too small on screen): counts gp-0x7C58, returns 0. Else counts
// gp-0x7C60 and returns 2 (inside all) or 1 (crossing a plane). f0 as the original leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00224f70 {
PS2X_DECOMP(0x224F70, SphereInFrustum, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), sphere = arg(ctx, 1);
    const float x = g.ldf(sphere), y = g.ldf(sphere + 4), z = g.ldf(sphere + 8), r = g.ldf(sphere + 0xC);
    uint32_t plane = arg(ctx, 0) + 0x94, result = 2;
    float d1 = 0.0f;
    for (int i = 0; i < 6; ++i, plane += 0x14)
    {
        const float zp = mul_s(z, g.ldf(plane + 8));
        const float d = sub_s(add_s(add_s(mul_s(x, g.ldf(plane)), mul_s(y, g.ldf(plane + 4))), zp), g.ldf(plane + 0xC));
        if (lt_s(r, d))
        {
            ctx->f[0] = zp;
            g.st32(gp - 0x7C5Cu, g.ld32(gp - 0x7C5Cu) + 1);
            return ret(ctx, 0);
        }
        if (lt_s(neg_s(r), d))
            result = 1;
        if (i == 1)
            d1 = d;
    }
    const float minSize = g.ldf(gp - 0x7C64u);
    ctx->f[0] = fbits(0xBF800000u); // -1
    if (lt_s(d1, fbits(0xBF800000u)))
    {
        ctx->f[0] = neg_s(d1);
        if (lt_s(div_s(g.ldf(sphere + 0xC), neg_s(d1)), minSize))
        {
            g.st32(gp - 0x7C58u, g.ld32(gp - 0x7C58u) + 1);
            return ret(ctx, 0);
        }
    }
    g.st32(gp - 0x7C60u, g.ld32(gp - 0x7C60u) + 1);
    ret(ctx, result);
}
} // namespace fn_00224f70

// ===== 0x225070 RwCameraClear (was 00225070_RwCameraClear.cpp) =====
// 0x225070 RwCameraClear(camera, colour, clearMode) (RenderWare): the device's camera clear (stdFunc
// rwSTANDARDCAMERACLEAR) with the same arguments. Returns camera (whole register) when it worked, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00225070 {
PS2X_DECOMP(0x225070, RwCameraClear, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t camera = reg64(ctx, 4);
    const uint32_t clear = g.ld32(rw_engine::stdFunc(rw_engine::kCameraClear));
    setReg(ctx, 2, clear);
    call(rdram, ctx, runtime, clear);
    setReg64(ctx, 2, reg64(ctx, 2) != 0 ? camera : 0);
    retVoid(ctx);
}
} // namespace fn_00225070

// ===== 0x2250A8 RwCameraShowRaster (was 002250a8_RwCameraShowRaster.cpp) =====
// 0x2250A8 RwCameraShowRaster(camera, device, flags) (RenderWare): shows the camera's frame buffer (+0x60) with
// 0x2285B8 RwRasterShowRaster(frameBuffer, device, flags). Returns camera when that worked, else NULL.
#include "ps2x_decomp.h"
namespace fn_002250a8 {
PS2X_DECOMP(0x2250A8, RwCameraShowRaster, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint64_t camera = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x2285B8u, {g.ld32(static_cast<uint32_t>(camera) + 0x60)});
    setReg64(ctx, 2, reg64(ctx, 2) != 0 ? camera : 0);
    retVoid(ctx);
}
} // namespace fn_002250a8

// ===== 0x2250D8 RwCameraSetProjection (was 002250d8_RwCameraSetProjection.cpp) =====
// 0x2250D8 RwCameraSetProjection(camera, mode): mode 1 or 2: camera+0x14 = mode, then 0x2264B8
// RwFrameUpdateObjects(camera->+4) when that is set and 0x223938 UpdateCameraZScale(camera); returns camera. Other
// modes: the error report (0x24A120 DebugPrintf(0x80000003, 0x6AA748) and 0x24A068 FillCurrentSlot of {1, its result}
// on the stack); returns 0.
#include "ps2x_decomp.h"
namespace fn_002250d8 {
PS2X_DECOMP(0x2250D8, RwCameraSetProjection, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t camera = arg(ctx, 0), mode = arg(ctx, 1);
    if (mode < 3 && mode != 0)
    {
        g.st32(camera + 0x14, mode);
        if (const uint32_t frame = g.ld32(camera + 4); frame != 0)
            call(rdram, ctx, runtime, 0x2264B8u, {frame});
        call(rdram, ctx, runtime, 0x223938u, {camera});
        return ret(ctx, camera);
    }
    const Frame f(ctx, 0x30);
    setReg(ctx, 2, 1);
    g.st32(f.at(0), 1);
    const uint32_t r = call(rdram, ctx, runtime, 0x24A120u, {0x80000003u, 0x6AA748u});
    g.st32(f.at(4), r);
    call(rdram, ctx, runtime, 0x24A068u, {f.at(0)});
    ret(ctx, 0);
}
} // namespace fn_002250d8

// ===== 0x225158 RwCameraSetViewWindow (was 00225158_RwCameraSetViewWindow.cpp) =====
// 0x225158 RwCameraSetViewWindow(camera, xy): copies the two floats at xy (any alignment) to camera+0x68 and their
// inverses to +0x70 / +0x74; then, if camera->+4 is set, 0x2264B8 RwFrameUpdateObjects(camera->+4). Returns camera.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00225158 {
PS2X_DECOMP(0x225158, RwCameraSetViewWindow, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t camera = arg(ctx, 0);
    g.stu64(camera + 0x68, g.ldu64(arg(ctx, 1)));
    const float ix = div_s(1.0f, g.ldf(camera + 0x68)), iy = div_s(1.0f, g.ldf(camera + 0x6C));
    const uint32_t frame = g.ld32(camera + 4);
    g.stf(camera + 0x70, ix);
    g.stf(camera + 0x74, iy);
    ctx->f[0] = iy;
    if (frame != 0)
        call(rdram, ctx, runtime, 0x2264B8u, {frame});
    ret(ctx, camera);
}
} // namespace fn_00225158

// ===== 0x2251C0 PrintTo5C02D0 (was 002251c0_PrintTo5C02D0.cpp) =====
// 0x2251C0 PrintTo5C02D0(a, b, c, d, e): 0x24E278(0x5C02D0, a, b, c, d) (the arguments moved up one register).
#include "ps2x_decomp.h"
namespace fn_002251c0 {
PS2X_DECOMP(0x2251C0, PrintTo5C02D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6), d = reg64(ctx, 7), e = reg64(ctx, 8);
    setReg64(ctx, 2, a);
    setReg64(ctx, 3, b);
    setReg64(ctx, 10, c);
    setReg64(ctx, 11, d);
    setReg64(ctx, 9, e);
    setReg(ctx, 4, 0x5C02D0u);
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg64(ctx, 7, c);
    setReg64(ctx, 8, d);
    call(rdram, ctx, runtime, 0x24E278u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002251c0

// ===== 0x225210 RwCameraDestroy (was 00225210_RwCameraDestroy.cpp) =====
// 0x225210 RwCameraDestroy(camera) (RenderWare): runs the camera plugins' destructors (0x24E5F8 with the camera
// plugin registry 0x5C02D0), releases its frame (0x22B618), and gives it back to the camera free list (in the camera
// module's globals, offset at 0x6B3E80) with RwFreeListFree. Returns 1 (TRUE).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00225210 {
PS2X_DECOMP(0x225210, RwCameraDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t camera = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C02D0u, camera});
    call(rdram, ctx, runtime, 0x22B618u, {camera});
    const uint32_t moduleGlobals = g.ld32(0x6B3E80u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(moduleGlobals), camera, moduleGlobals});
    ret(ctx, 1);
}
} // namespace fn_00225210

// ===== 0x225270 CreateObject225270 (was 00225270_CreateObject225270.cpp) =====
// 0x225270 CreateObject225270() (an RwCamera-style object, type byte 4): takes one off the module's free list
// (module offset at 0x6B3E80, hint 0x30005), clears its header and links, sets its callbacks (+0x10 0x224BD8,
// +0x1C 0x224CA0, +0x18 0x224CF8), +0x14 = 1 and its view numbers (+0x68..+0x74 1.0, +0x78 / +0x7C 0, +0x80 0.05
// near, +0x84 10 far, +0x88 5), runs the plugin constructors (0x223938) and puts it in the list at 0x5C02D0
// (0x24E560). NULL when the free list is empty.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00225270 {
PS2X_DECOMP(0x225270, CreateObject225270, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    const uint32_t module = g.ld32(0x6B3E80u) + rw_engine::kGlobals;
    const uint32_t object = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(module), 0x30005u});
    if (object == 0)
        return ret(ctx, 0);
    const float one = asFloat(0x3F800000u), zero = 0.0f, nearZ = asFloat(0x3D4CCCCDu), farZ = asFloat(0x41200000u),
                five = asFloat(0x40A00000u);
    ctx->f[0] = one;
    ctx->f[1] = five;
    ctx->f[2] = zero;
    ctx->f[3] = nearZ;
    ctx->f[4] = farZ;
    g.st8(object + 1u, 0);
    g.st8(object + 2u, 0);
    g.st8(object + 3u, 0);
    g.st32(object + 4u, 0);
    g.st32(object + 0x60u, 0);
    g.st32(object + 0x64u, 0);
    g.st8(object, 4);
    g.st32(object + 0x10u, 0x224BD8u);
    g.st32(object + 0x1Cu, 0x224CA0u);
    g.stf(object + 0x70u, one);
    g.stf(object + 0x78u, zero);
    g.stf(object + 0x80u, nearZ);
    g.stf(object + 0x84u, farZ);
    g.stf(object + 0x88u, five);
    g.st32(object + 0x14u, 1);
    g.stf(object + 0x6Cu, one);
    g.stf(object + 0x68u, one);
    g.stf(object + 0x74u, one);
    g.stf(object + 0x7Cu, zero);
    g.st32(object + 0x18u, 0x224CF8u);
    setReg(ctx, 2, 0x224CF8u);
    call(rdram, ctx, runtime, 0x223938u, {object, 0x224BD8u, 4u, 1u});
    g.st32(object + 0x2Cu, 0);
    call(rdram, ctx, runtime, 0x24E560u, {0x5C02D0u, object});
    return ret(ctx, object);
}
} // namespace fn_00225270

// ===== 0x225388 RegisterEnginePlugins225388 (was 00225388_RegisterEnginePlugins225388.cpp) =====
// 0x225388 RegisterEnginePlugins225388(): registers the engine's built-in plugins with 0x225798(size, id,
// constructor, destructor) in a fixed order (ids 0x40F, 0x401, 0x40D, 0x402 ... 0x409, 0x412, then 0x248AA0(),
// then 0x40A, 0x40B) and ORs all the results together. Returns 1 when that OR is not negative (every call gave
// an offset), else 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00225388 {
namespace
{
struct Plugin
{
    uint32_t size, id, constructor, destructor;
};
const Plugin kFirst[] = {
    {0x8u, 0x40Fu, 0x24A008u, 0x24A048u},   {0x18u, 0x401u, 0x24ECC8u, 0x24ECA8u}, {0x0u, 0x40Du, 0x249FC8u, 0x249FE8u},
    {0x18u, 0x402u, 0x24B3F8u, 0x24B378u},  {0x4u, 0x403u, 0x225DE0u, 0x225E78u},  {0x4u, 0x404u, 0x24D108u, 0x24D190u},
    {0x4u, 0x405u, 0x224DD8u, 0x224D58u},   {0x220u, 0x406u, 0x226910u, 0x226AE0u}, {0x64u, 0x407u, 0x228888u, 0x228808u},
    {0x34u, 0x408u, 0x22B420u, 0x22B2D0u},  {0x60u, 0x409u, 0x248A40u, 0x248A78u}, {0x4u, 0x412u, 0x24EFB0u, 0x24F038u},
};
const Plugin kLast[] = {
    {0x84u, 0x40Au, 0x248980u, 0x248910u},
    {0x28u, 0x40Bu, 0x24CC58u, 0x24CCC0u},
};
}

PS2X_DECOMP(0x225388, RegisterEnginePlugins225388, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    uint64_t all = 0;
    auto reg = [&](const Plugin &p)
    {
        call(rdram, ctx, runtime, 0x225798u, {p.size, p.id, p.constructor, p.destructor});
        all |= reg64(ctx, 2);
    };
    for (const Plugin &p : kFirst)
        reg(p);
    call(rdram, ctx, runtime, 0x248AA0u);
    all |= reg64(ctx, 2);
    for (const Plugin &p : kLast)
        reg(p);
    return ret(ctx, static_cast<int64_t>(all) > -1 ? 1 : 0);
}
} // namespace fn_00225388

// ===== 0x225578 MallocWordSize225578 (was 00225578_MallocWordSize225578.cpp) =====
// 0x225578 MallocWordSize225578(sizeAt): RwEngineInstance memoryFuncs.rwmalloc(*sizeAt), with a1 left as the caller
// had it (the game passes no hint). Returns what rwmalloc returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00225578 {
PS2X_DECOMP(0x225578, MallocWordSize225578, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t fn = g.ld32(rw_engine::kMalloc);
    setReg(ctx, 3, 0x730000u); // the game's v1 / v0 as it reads the hook
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(arg(ctx, 0))});
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31); // v0 is the hook's
}
} // namespace fn_00225578

// ===== 0x2255A0 FreeSecondReturnFirst (was 002255a0_FreeSecondReturnFirst.cpp) =====
// 0x2255A0 FreeSecondReturnFirst(obj, block): frees block (memoryFuncs rwfree) and returns obj.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002255a0 {
PS2X_DECOMP(0x2255A0, FreeSecondReturnFirst, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t fn = g.ld32(rw_engine::kFree);
    setReg(ctx, 2, 0x730000u);
    setReg(ctx, 3, fn);
    setReg64(ctx, 4, reg64(ctx, 5));
    call(rdram, ctx, runtime, fn);
    return ret(ctx, obj);
}
} // namespace fn_002255a0

// ===== 0x2255D8 EngineOpenDevice (was 002255d8_EngineOpenDevice.cpp) =====
// 0x2255D8 EngineOpenDevice(device, openParams) (RenderWare, the device part of RwEngineOpen): through the device
// call 0x225678 registers the device (request 4 with the engine's device block 0x730FD8 and memoryFuncs 0x7310D0),
// opens it (request 0 with openParams; NULL fails: returns 0), then hands it the standard functions (request 0xB,
// stdFunc 0x731010, 0x1D of them). Counts the open in gp-0x7C54 and returns 1.
#include "ps2x_decomp.h"
namespace fn_002255d8 {
PS2X_DECOMP(0x2255D8, EngineOpenDevice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kDevice = 0x730FD8u, kMemoryFuncs = kDevice + 0xF8u, kStdFuncs = kDevice + 0x38u;
    const uint64_t device = reg64(ctx, 4), openParams = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x225678u, {static_cast<uint32_t>(device), 4u, kDevice, kMemoryFuncs, 0u});
    setReg64(ctx, 4, device);
    setReg64(ctx, 7, openParams);
    setReg64(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x225678u, {static_cast<uint32_t>(device), 0u, 0u});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x225678u, {static_cast<uint32_t>(device), 0xBu, kStdFuncs, 0u, 0x1Du});
    const uint32_t openCount = reg(ctx, 28) - 0x7C54u;
    g.st32(openCount, g.ld32(openCount) + 1u);
    return ret(ctx, 1);
}
} // namespace fn_002255d8

// ===== 0x225678 DeviceSystemRequest225678 (was 00225678_DeviceSystemRequest225678.cpp) =====
// 0x225678 DeviceSystemRequest225678(device, request, out, inOut, inInt) (RenderWare _rwDeviceSystemRequest; inInt in
// t0): asks the device first (its system function at +4 (request, out, inOut, inInt)); when that fails, the
// standard answers (a switch over requests 13-18, jump table at 0x6AA7C0): 13 = *out = 1;
// 14 = copies the default name at 0x6AA798 into out with the string-copy hook (engine globals + 0xCC), only when
// inInt is 0; 15 = *out = 0; 16 = success only when inInt is 0; 17 and 18 = success. Failure (any other request, or
// inInt set for 14 / 16) reports error 0x18 (with the request) through 0x24A120 / 0x24A068. Returns the device's
// result when it succeeded, else 1 or 0.
#include "ps2x_decomp.h"
namespace fn_00225678 {
PS2X_DECOMP(0x225678, DeviceSystemRequest225678, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t device = arg(ctx, 0), request = arg(ctx, 1), out = arg(ctx, 2), inInt = arg(ctx, 4);
    const uint32_t result = call(rdram, ctx, runtime, g.ld32(device + 4u), {request, out, arg(ctx, 3), inInt});
    if (result != 0)
        return ret(ctx, result);
    bool ok = false;
    switch (request)
    {
    case 13:
        g.st32(out, 1);
        ok = true;
        break;
    case 14:
        if (inInt == 0)
        {
            call(rdram, ctx, runtime, g.ld32(0x731094u), {out, 0x6AA798u});
            ok = true;
        }
        break;
    case 15:
        g.st32(out, 0);
        ok = true;
        break;
    case 16:
        ok = inInt == 0;
        break;
    case 17: case 18:
        ok = true;
        break;
    default:
        break;
    }
    if (ok)
        return ret(ctx, 1);
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x24A120u, {0x18u, request});
    g.st32(error + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
} // namespace fn_00225678

// ===== 0x225780 GpWord7C54_225780 (was 00225780_GpWord7C54_225780.cpp) =====
// 0x225780 GpWord7C54_225780(): the word at gp - 0x7C54.
#include "ps2x_decomp.h"
namespace fn_00225780 {
PS2X_DECOMP(0x225780, GpWord7C54_225780, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    ret(ctx, g.ld32(gp - 0x7C54));
}
} // namespace fn_00225780

// ===== 0x225788 Return37002 (was 00225788_Return37002.cpp) =====
// 0x225788 Return37002(): returns 0x37002 (a constant; what it means is not known yet).
#include "ps2x_decomp.h"
namespace fn_00225788 {
PS2X_DECOMP(0x225788, Return37002, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x37002u);
}
} // namespace fn_00225788

// ===== 0x225798 RwEngineRegisterPlugin (was 00225798_RwEngineRegisterPlugin.cpp) =====
// 0x225798 RwEngineRegisterPlugin(size, pluginID, constructCB, destructCB) (RenderWare): adds a plugin to the
// engine's plugin registry (0x5C02E8) with 0x24E278 _rwPluginRegistryAddPlugin(registry, size, pluginID,
// constructCB, destructCB, NULL). Returns the plugin's offset (or -1).
#include "ps2x_decomp.h"
namespace fn_00225798 {
namespace
{
    const uint32_t kEngineRegistry = 0x5C02E8u;
}

PS2X_DECOMP(0x225798, RwEngineRegisterPlugin, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t size = reg64(ctx, 4), pluginId = reg64(ctx, 5), construct = reg64(ctx, 6), destruct = reg64(ctx, 7);
    setReg64(ctx, 4, kEngineRegistry);
    setReg64(ctx, 5, size);
    setReg64(ctx, 6, pluginId);
    setReg64(ctx, 7, construct);
    setReg64(ctx, 8, destruct);
    setReg64(ctx, 9, 0); // no copy callback
    call(rdram, ctx, runtime, 0x24E278u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00225798

// ===== 0x2257D8 RwEngineGetPluginOffset (was 002257d8_RwEngineGetPluginOffset.cpp) =====
// 0x2257D8 RwEngineGetPluginOffset(id): 0x24E248 _rwPluginRegistryGetPluginOffset(0x5C02E8, id).
#include "ps2x_decomp.h"
namespace fn_002257d8 {
PS2X_DECOMP(0x2257D8, RwEngineGetPluginOffset, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24E248u, {0x5C02E8u, arg(ctx, 0)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_002257d8

// ===== 0x225800 RwEngineGetNumSubSystems (was 00225800_RwEngineGetNumSubSystems.cpp) =====
// 0x225800 RwEngineGetNumSubSystems() (RenderWare): numSubSystems = 1 (a word on the stack, 0x20-byte frame), then
// 0x225678 _rwDeviceSystemRequest(0x730FD8, rwDEVICESYSTEMGETNUMSUBSYSTEMS (13), &numSubSystems, NULL, 0).
// Returns numSubSystems (whatever the request did).
#include "ps2x_decomp.h"
namespace fn_00225800 {
PS2X_DECOMP(0x225800, RwEngineGetNumSubSystems, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    const uint32_t numSubSystems = frame.at(0);
    g.st32(numSubSystems, 1);
    setReg64(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 13, numSubSystems, 0});
    ret(ctx, g.ld32(numSubSystems));
}
} // namespace fn_00225800

// ===== 0x225840 Query225678TypeE (was 00225840_Query225678TypeE.cpp) =====
// 0x225840 Query225678TypeE(obj, x): 0x225678(0x730FD8, 0xE, obj, 0) with x in t0; returns obj when that gives
// non-zero, else NULL.
#include "ps2x_decomp.h"
namespace fn_00225840 {
PS2X_DECOMP(0x225840, Query225678TypeE, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 8, reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 0xEu, obj, 0});
    return ret(ctx, reg64(ctx, 2) != 0 ? obj : 0u);
}
} // namespace fn_00225840

// ===== 0x225890 RwEngineSetSubSystem (was 00225890_RwEngineSetSubSystem.cpp) =====
// 0x225890 RwEngineSetSubSystem(index) (RenderWare): asks the open device (0x730FD8, in RwEngineInstance) with
// 0x225678 _rwDeviceSystemRequest(device, rwDEVICESYSTEMSETSUBSYSTEM (16), NULL, NULL, index). Returns whether it
// worked (1 / 0).
#include "ps2x_decomp.h"
namespace fn_00225890 {
PS2X_DECOMP(0x225890, RwEngineSetSubSystem, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t index = reg64(ctx, 4);
    setReg64(ctx, 8, index);
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 16, 0, 0});
    ret(ctx, reg64(ctx, 2) != 0 ? 1 : 0);
}
} // namespace fn_00225890

// ===== 0x2258C8 RwEngineGetNumVideoModes (was 002258c8_RwEngineGetNumVideoModes.cpp) =====
// 0x2258C8 RwEngineGetNumVideoModes() (RenderWare): 0x225678 _rwDeviceSystemRequest(0x730FD8,
// rwDEVICESYSTEMGETNUMMODES (5), &numModes, NULL, 0), numModes a stack word (0x20-byte frame, not set first).
// Returns numModes when the request worked, else -1.
#include "ps2x_decomp.h"
namespace fn_002258c8 {
PS2X_DECOMP(0x2258C8, RwEngineGetNumVideoModes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    const uint32_t numModes = frame.at(0);
    setReg64(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 5, numModes, 0});
    ret(ctx, reg64(ctx, 2) != 0 ? g.ld32(numModes) : 0xFFFFFFFFu);
}
} // namespace fn_002258c8

// ===== 0x225908 RwEngineGetVideoModeInfo (was 00225908_RwEngineGetVideoModeInfo.cpp) =====
// 0x225908 RwEngineGetVideoModeInfo(modeInfo, modeIndex) (RenderWare): fills *modeInfo for video mode modeIndex with
// 0x225678 _rwDeviceSystemRequest(0x730FD8, rwDEVICESYSTEMGETMODEINFO (6), modeInfo, NULL, modeIndex). Returns
// modeInfo (whole register) when that worked, else NULL.
#include "ps2x_decomp.h"
namespace fn_00225908 {
PS2X_DECOMP(0x225908, RwEngineGetVideoModeInfo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t modeInfo = reg64(ctx, 4), modeIndex = reg64(ctx, 5);
    setReg64(ctx, 8, modeIndex);
    setReg64(ctx, 6, modeInfo);
    setReg64(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 6});
    setReg64(ctx, 2, reg64(ctx, 2) != 0 ? modeInfo : 0);
    retVoid(ctx);
}
} // namespace fn_00225908

// ===== 0x225950 RwEngineGetCurrentVideoMode (was 00225950_RwEngineGetCurrentVideoMode.cpp) =====
// 0x225950 RwEngineGetCurrentVideoMode() (RenderWare): 0x225678 _rwDeviceSystemRequest(0x730FD8,
// rwDEVICESYSTEMGETMODE (10), &mode, NULL, 0), mode a stack word (0x20-byte frame, not set first). Returns mode when
// the request worked, else -1.
#include "ps2x_decomp.h"
namespace fn_00225950 {
PS2X_DECOMP(0x225950, RwEngineGetCurrentVideoMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    const uint32_t mode = frame.at(0);
    setReg64(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 10, mode, 0});
    ret(ctx, reg64(ctx, 2) != 0 ? g.ld32(mode) : 0xFFFFFFFFu);
}
} // namespace fn_00225950

// ===== 0x225990 Query225678Type7 (was 00225990_Query225678Type7.cpp) =====
// 0x225990 Query225678Type7(x): 0x225678(0x730FD8, 7, 0, 0) with x left in t0; returns 1 when it gives non-zero.
#include "ps2x_decomp.h"
namespace fn_00225990 {
PS2X_DECOMP(0x225990, Query225678Type7, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg64(ctx, 8, reg64(ctx, 4));
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 7, 0, 0});
    return ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
} // namespace fn_00225990

// ===== 0x2259E8 RwEngineStop (was 002259e8_RwEngineStop.cpp) =====
// 0x2259E8 RwEngineStop() (RenderWare): tells the device (0x225678 _rwDeviceSystemRequest on the open device
// 0x730FD8) request 0x12 (finalize), runs the engine plugins' destructors on RwEngineInstance (0x24E5F8 with the
// engine registry 0x5C02E8), then request 3 (stop); when that worked, the engine status (+0x124) becomes 2
// (opened). Returns the request's result.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002259e8 {
PS2X_DECOMP(0x2259E8, RwEngineStop, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t device = rw_engine::kGlobals + 0x10u;
    call(rdram, ctx, runtime, 0x225678u, {device, 0x12, 0, 0, 0});
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C02E8u, rw_engine::kGlobals});
    call(rdram, ctx, runtime, 0x225678u, {device, 3, 0, 0, 0});
    const uint64_t result = reg64(ctx, 2);
    setReg64(ctx, 3, result);
    if (result != 0)
        g.st32(rw_engine::kGlobals + 0x124u, 2);
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002259e8

// ===== 0x225A70 StartEngine225A70 (was 00225a70_StartEngine225A70.cpp) =====
// 0x225A70 StartEngine225A70(): sends event 2 to the device (0x225678(engine globals + 0x10, 2, 0, 0, 0)); if that
// fails returns 0. Then 0x24E560(0x5C02E8, engine globals): on failure sends event 3 and returns 0; on success calls
// 0x227FD8(globals + 0x10) with f12 = the float at globals + 0x10, sends event 0x11, sets the engine state (globals
// + 0x124) to 3 and returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00225a70 {
PS2X_DECOMP(0x225A70, StartEngine225A70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t device = rw_engine::kGlobals + 0x10;
    call(rdram, ctx, runtime, 0x225678u, {device, 2, 0, 0, 0});
    if (reg64(ctx, 2) == 0)
    {
        setReg(ctx, 4, 0x5C0000);
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x24E560u, {0x5C02E8u, rw_engine::kGlobals});
    if (reg64(ctx, 2) == 0)
    {
        call(rdram, ctx, runtime, 0x225678u, {device, 3, 0, 0, 0});
        return ret(ctx, 0);
    }
    ctx->f[12] = g.ldf(rw_engine::kGlobals + 0x10);
    call(rdram, ctx, runtime, 0x227FD8u, {device});
    call(rdram, ctx, runtime, 0x225678u, {device, 0x11, 0, 0, 0});
    setReg(ctx, 3, 3);
    g.st32(rw_engine::kGlobals + 0x124, 3);
    ret(ctx, 1);
}
} // namespace fn_00225a70

// ===== 0x225B20 RwEngineClose (was 00225b20_RwEngineClose.cpp) =====
// 0x225B20 RwEngineClose() (RenderWare): closes the open device (0x225678 _rwDeviceSystemRequest(0x730FD8,
// rwDEVICESYSTEMCLOSE (1), NULL, NULL, 0)). When that worked: engine status (0x7310EC) = rwENGINESTATUSINITED (1) and
// the open count at gp-0x7C54 goes down by 1. Returns the request's result.
#include "ps2x_decomp.h"
namespace fn_00225b20 {
PS2X_DECOMP(0x225B20, RwEngineClose, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint32_t device = 0x730FD8u;
    setReg64(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x225678u, {device, 1, 0, 0});
    const uint64_t result = reg64(ctx, 2);
    if (result != 0)
    {
        const uint32_t openCount = g.ld32(reg(ctx, 28) - 0x7C54u);
        g.st32(device + 0x114, 1); // engineStatus
        g.st32(reg(ctx, 28) - 0x7C54u, openCount - 1);
    }
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_00225b20

// ===== 0x225B80 EngineOpen (was 00225b80_EngineOpen.cpp) =====
// 0x225B80 EngineOpen(params) (RenderWare RwEngineOpen): only when the engine status (RwEngineInstance globals
// +0x124) is 1 (initialised). NULL params reports error {1, 0x24A120(0x80000016)}; otherwise gets the device
// (0x23A4B8) and opens it with params (0x2255D8); on success the status becomes 2 (opened). A wrong status
// reports error {1, 0x24A120(0x80000001)}. Returns the open result (0 on any failure).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00225b80 {
PS2X_DECOMP(0x225B80, EngineOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t params = arg(ctx, 0);
    const uint32_t error = stackFrame.at(0);
    if (g.ld32(rw_engine::kGlobals + 0x124u) != 1) {
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000001u});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    if (params == 0) {
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000016u});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    const uint32_t device = call(rdram, ctx, runtime, 0x23A4B8u);
    if (device == 0)
        return ret(ctx, 0);
    const uint32_t opened = call(rdram, ctx, runtime, 0x2255D8u, {device, params});
    if (opened != 0)
        g.st32(rw_engine::kGlobals + 0x124u, 2);
    return ret(ctx, opened);
}
} // namespace fn_00225b80

// ===== 0x225C50 RwEngineTerm (was 00225c50_RwEngineTerm.cpp) =====
// 0x225C50 RwEngineTerm() (RenderWare): only when the engine is not open (open count at gp-0x7C54 is 0): closes the
// plugin registries (0x24E0E8) and the free lists (0x24CB30 FreeListModuleClose), then engine status (0x7310EC) =
// rwENGINESTATUSIDLE (0). Returns whether it did (1 / 0).
#include "ps2x_decomp.h"
namespace fn_00225c50 {
PS2X_DECOMP(0x225C50, RwEngineTerm, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const bool idle = g.ld32(reg(ctx, 28) - 0x7C54u) == 0;
    if (idle)
    {
        call(rdram, ctx, runtime, 0x24E0E8u);
        call(rdram, ctx, runtime, 0x24CB30u);
        g.st32(0x7310ECu, 0);
    }
    ret(ctx, idle ? 1 : 0);
}
} // namespace fn_00225c50

// ===== 0x225C98 EngineInit225C98 (was 00225c98_EngineInit225C98.cpp) =====
// 0x225C98 EngineInit225C98(memoryFuncs, flags, arenaSize) (RwEngineInit): picks the free-list functions (flag
// bit 0: 0x225578 / 0x2255A0, else 0x24C458 / 0x24C638, into the engine's +0x118 / +0x11C) and sets them up
// (0x24C060(0 or 1)), keeps the arena size (+0x128) and, unless already done (+0x124), opens the engine's parts in
// order (0x24F218, 0x24CA90(memoryFuncs), 0x24E048, 0x225388, 0x2385A0), closing the ones already open in reverse
// (0x24E0E8, 0x24CB30, 0x24F320) when one fails. Gives the last result (non-zero when it all opened), 0 when it had
// been done before.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00225c98 {
PS2X_DECOMP(0x225C98, EngineInit225C98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    const uint32_t engine = rw_engine::kGlobals, memoryFuncs = arg(ctx, 0), arena = arg(ctx, 2);
    const bool own = (arg(ctx, 1) & 1u) != 0;
    g.st32(engine + 0x11Cu, own ? 0x2255A0u : 0x24C638u);
    g.st32(engine + 0x118u, own ? 0x225578u : 0x24C458u);
    call(rdram, ctx, runtime, 0x24C060u, {own ? 0u : 1u, engine});
    g.st32(engine + 0x128u, arena);
    if (g.ld32(engine + 0x124u) != 0)
        return ret(ctx, 0);
    uint32_t result = call(rdram, ctx, runtime, 0x24F218u, {});
    if (result == 0)
        return ret(ctx, 0);
    // each part that opened is closed again (newest first) when a later one fails
    if ((result = call(rdram, ctx, runtime, 0x24CA90u, {memoryFuncs})) != 0)
    {
        if ((result = call(rdram, ctx, runtime, 0x24E048u, {})) != 0)
        {
            if ((result = call(rdram, ctx, runtime, 0x225388u, {})) != 0 &&
                (result = call(rdram, ctx, runtime, 0x2385A0u, {})) != 0)
            {
                g.st32(engine + 0x124u, 1);
                return ret(ctx, result);
            }
            call(rdram, ctx, runtime, 0x24E0E8u, {});
        }
        call(rdram, ctx, runtime, 0x24CB30u, {});
    }
    call(rdram, ctx, runtime, 0x24F320u, {});
    return ret(ctx, 0);
}
} // namespace fn_00225c98

// ===== 0x225DD0 SetGpPair7C50 (was 00225dd0_SetGpPair7C50.cpp) =====
// 0x225DD0 SetGpPair7C50(a, b): stores a at gp-0x7C50 and b at gp-0x7C4C. v0 is left as it came in.
#include "ps2x_decomp.h"
namespace fn_00225dd0 {
PS2X_DECOMP(0x225DD0, SetGpPair7C50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(reg(ctx, 28) - 0x7C50u, reg(ctx, 4));
    g.st32(reg(ctx, 28) - 0x7C4Cu, reg(ctx, 5));
    retVoid(ctx);
}
} // namespace fn_00225dd0

// ===== 0x225DE0 CreateImageFreeList (was 00225de0_CreateImageFreeList.cpp) =====
// 0x225DE0 CreateImageFreeList(x, offset): stores offset at 0x6B3E88 and creates a free list with
// 0x24C338(the word at 0x5C0400, gp-0x7C50, 0x10, gp-0x7C4C, 0x702D80, 0x4000E) into the engine-globals word at that
// offset. If it worked: counts it at 0x6B3E8C, makes the list head at engine globals + 0xBC empty (pointing at
// itself) and returns x; else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00225de0 {
PS2X_DECOMP(0x225DE0, CreateImageFreeList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t x = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    g.st32(0x6B3E88u, arg(ctx, 1));
    setReg(ctx, 2, 0x5C0000);
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {g.ld32(0x5C0400u), g.ld32(gp - 0x7C50u), 0x10, g.ld32(gp - 0x7C4Cu), 0x702D80u, 0x4000Eu});
    const uint64_t ok = reg64(ctx, 2);
    const uint32_t slot = g.ld32(0x6B3E88u) + rw_engine::kGlobals;
    setReg(ctx, 4, slot);
    setReg(ctx, 5, rw_engine::kGlobals);
    setReg(ctx, 3, 0x730000);
    g.st32(slot, list);
    if (ok == 0)
        return ret(ctx, 0);
    const uint32_t count = g.ld32(0x6B3E8Cu) + 1;
    const uint32_t head = rw_engine::kGlobals + 0xBC;
    g.st32(head, head);
    g.st32(head + 4, head);
    g.st32(0x6B3E8Cu, count);
    setReg(ctx, 4, count);
    setReg(ctx, 3, head);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00225de0

// ===== 0x225E78 ReleaseEngineSlot225E78 (was 00225e78_ReleaseEngineSlot225E78.cpp) =====
// 0x225E78 ReleaseEngineSlot225E78(x): unlinks the entry at +0 of the engine block 0x730FC8 + (the offset at 0x6B3E88) when
// there is one (0x24C418) and clears it; then counts down 0x6B3E8C; returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00225e78 {
PS2X_DECOMP(0x225E78, ReleaseEngineSlot225E78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t slot = g.ld32(0x6B3E88u) + rw_engine::kGlobals + 0u;
    const uint32_t entry = g.ld32(slot);
    setReg(ctx, 3, slot - 0u);
    setReg(ctx, 2, 0x730000u);
    if (entry != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {entry});
        const uint32_t slot2 = g.ld32(0x6B3E88u) + rw_engine::kGlobals;
        g.st32(slot2 + 0u, 0);
    }
    const uint32_t count = g.ld32(0x6B3E8Cu) - 1u;
    g.st32(0x6B3E8Cu, count);
    setReg(ctx, 3, count);
    setReg(ctx, 1, 0x6B0000u);
    return ret(ctx, x);
}
} // namespace fn_00225e78

// ===== 0x225EF0 RwSetHierarchyRoot (was 00225ef0_RwSetHierarchyRoot.cpp) =====
// 0x225EF0 _rwSetHierarchyRoot(frame, root) (RenderWare): frame->root (+0xA0) = root, and the same for every frame
// below it (children from +0x98, then each one's next sibling at +0x9C), depth first as the game recurses.
#include "ps2x_decomp.h"
namespace fn_00225ef0 {
PS2X_DECOMP(0x225EF0, RwSetHierarchyRoot, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint32_t frame = arg(ctx, 0), root = arg(ctx, 1);
    g.st32(frame + 0xA0, root);
    for (uint32_t child = g.ld32(frame + 0x98); child != 0; child = g.ld32(child + 0x9C))
        call(rdram, ctx, runtime, 0x225EF0u, {child, root});
    ctx->pc = reg(ctx, 31); // v0 untouched
}
} // namespace fn_00225ef0

// ===== 0x225F50 RwFrameCloneHierarchy225F50 (was 00225f50_RwFrameCloneHierarchy225F50.cpp) =====
// 0x225F50 RwFrameCloneHierarchy225F50(frame, root) (RenderWare _rwFrameCloneAndLinkClones): a copy of frame and,
// recursively, of all its children, from the frame free list (the module offset at 0x6B3E88, the RwFreeList alloc hook
// at 0x7310E0, hint 0x3000E). Each copy gets the object header (4 bytes) and the modelling matrix (0x10..0x4F), an empty
// object list at 0x90, no parent, and root (the first copy when root is NULL) at 0xA0; the original's 0xA0 points at
// its copy. Children are linked in reverse order (each new one goes at the head of 0x98, next at 0x9C). If a child
// cannot be made the copy so far is freed with 0x226498 RwFrameDestroyHierarchy and NULL is returned. Last, the frame
// plugins (registry 0x5C0400) are initialised (0x24E560) and copied (0x24E658).
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_00225f50 {
PS2X_DECOMP(0x225F50, RwFrameCloneHierarchy225F50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    struct Restore // s0-s3 come back from the frame on every way out
    {
        R5900Context *ctx;
        uint8_t *rdram;
        uint32_t at;
        ~Restore()
        {
            for (int i = 0; i < 4; ++i)
                std::memcpy(&ctx->r[16 + i], &rdram[ps2xRamOff9711(at + 0x40u - 0x10u * static_cast<uint32_t>(i))], 16);
        }
    };
    for (int i = 0; i < 4; ++i) // sq s0 0x40, s1 0x30, s2 0x20, s3 0x10
        std::memcpy(&rdram[frame.at(0x40u - 0x10u * static_cast<uint32_t>(i))], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    Restore restore{ctx, rdram, frame.at(0)};

    const uint32_t src = reg(ctx, 4);
    const uint64_t srcv = reg64(ctx, 4);
    const uint64_t rootIn = reg64(ctx, 5);
    const uint32_t module = g.ld32(0x6B3E88u) + rw_engine::kGlobals;
    setReg(ctx, 3, module);
    setReg(ctx, 6, rw_engine::kGlobals);
    const uint32_t copy = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(module), 0x3000E});
    const uint64_t copyv = reg64(ctx, 2);
    const uint64_t root = rootIn != 0 ? rootIn : copyv; // movz in the delay slot
    setReg64(ctx, 17, copyv);
    setReg64(ctx, 19, root);
    if (copyv == 0)
        return ret(ctx, 0);

    for (uint32_t i = 0; i < 4; ++i) // type, subType, flags, privateFlags
        g.st8(copy + i, g.ld8(src + i));
    g.st32(copy + 0x94u, copy + 0x90u);
    g.st32(copy + 0x90u, copy + 0x90u);
    g.st32(copy + 0x04u, 0);
    // the modelling matrix, in the game's order (lq / sq use the address with its low 4 bits clear)
    auto lq = [&](uint32_t a, uint64_t q[2]) { q[0] = ld<uint64_t>(rdram, a & ~15u); q[1] = ld<uint64_t>(rdram, (a & ~15u) + 8u); };
    auto sq = [&](uint32_t a, const uint64_t q[2]) { st<uint64_t>(rdram, a & ~15u, q[0]); st<uint64_t>(rdram, (a & ~15u) + 8u, q[1]); };
    uint64_t q[2];
    for (uint32_t o = 0x10; o < 0x40; o += 0x10)
    {
        lq(src + o, q);
        sq(copy + o, q);
    }
    lq(src + 0x40u, q);
    g.st32(copy + 0x98u, 0);
    sq(copy + 0x40u, q);
    g.st32(copy + 0x9Cu, 0);
    g.st32(copy + 0xA0u, static_cast<uint32_t>(root));
    g.st32(src + 0xA0u, copy);

    for (uint32_t child = g.ld32(src + 0x98u); child != 0; child = g.ld32(child + 0x9Cu))
    {
        setReg(ctx, 16, child);
        setReg64(ctx, 5, root);
        const uint32_t childCopy = call(rdram, ctx, runtime, 0x225F50u, {child});
        setReg64(ctx, 3, reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
        {
            call(rdram, ctx, runtime, 0x226498u, {copy});
            return ret(ctx, 0);
        }
        g.st32(childCopy + 0x9Cu, g.ld32(copy + 0x98u));
        g.st32(copy + 0x98u, childCopy);
        g.st32(childCopy + 0x04u, copy);
    }
    setReg(ctx, 16, 0x5C0400u);
    call(rdram, ctx, runtime, 0x24E560u, {0x5C0400u, copy});
    setReg64(ctx, 6, srcv);
    call(rdram, ctx, runtime, 0x24E658u, {0x5C0400u, copy});
    setReg64(ctx, 2, copyv);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00225f50

// ===== 0x2260A8 RwFrameCloneHierarchy (was 002260a8_RwFrameCloneHierarchy.cpp) =====
// 0x2260A8 RwFrameCloneHierarchy(root) (RenderWare): clones the frame tree (0x225F50(root, 0)); the clone's private
// flags lose their two "out of date" bits (byte at +3, bits 0 and 1) and it goes through 0x2264B8
// RwFrameUpdateObjects. Returns the clone (NULL when cloning failed).
#include "ps2x_decomp.h"
namespace fn_002260a8 {
PS2X_DECOMP(0x2260A8, RwFrameCloneHierarchy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x225F50u);
    const uint64_t clone = reg64(ctx, 2);
    if (clone != 0)
    {
        const uint32_t privateFlags = static_cast<uint32_t>(clone) + 3;
        g.st8(privateFlags, static_cast<uint8_t>(g.ld8(privateFlags) & 0xFC));
        setReg64(ctx, 4, clone);
        call(rdram, ctx, runtime, 0x2264B8u);
    }
    setReg64(ctx, 2, clone);
    retVoid(ctx);
}
} // namespace fn_002260a8
