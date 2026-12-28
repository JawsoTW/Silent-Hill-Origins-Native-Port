// Hand-written game functions 0x292E58 to 0x2979C0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x292E58 ForEachTriangleWithCallback
//   0x292E98 WordEqualsKey292E98
//   0x292EA8 AccumulateTexelDensity
//   0x293070 ForEachTriangle293070
//   0x2931D0 QuatRotateVectors
//   0x293348 MatrixToQuat293348
//   0x293450 QuatToAxisAngle
//   0x2935A8 MatrixToQuatX
//   0x293628 MatrixToQuatY
//   0x2936A8 MatrixToQuatZ
//   0x293728 PadLibraryInit
//   0x293878 PadDmaHandler
//   0x2938C0 PadInit
//   0x2939C0 PadSendCommandBlock
//   0x293AD8 PadPortOpen
//   0x293CC0 PadGetDmaState
//   0x293E18 ReadPortSlotData
//   0x293E90 PadGetState
//   0x293F10 PadSetReqState
//   0x293FC8 PortSlotStatus
//   0x294030 PadInfoMode
//   0x294168 PadSetMainMode
//   0x294220 PadSetActAlign
//   0x2942E8 PadSetActDirect
//   0x2943E0 SifRequest12
//   0x294450 GsResetGraph294450
//   0x2945E0 Global67E770
//   0x2945F0 GsResetPath
//   0x294658 IsRomNewerThan20010608
//   0x2946F8 GetGsDxDyOffset_2946F8
//   0x294708 GsSetDefDispEnv294708
//   0x294A80 GsPutDispEnv294A80
//   0x294B40 GsSetDefDrawEnv2
//   0x294D28 GsSyncVField294D28
//   0x294DC0 GsSyncPath294DC0
//   0x2950D8 BuildGsSetupPacket2950D8
//   0x295218 GsSyncStoreImage
//   0x2958A8 GsSetDefDrawEnv
//   0x295A88 UpdateVoiceBank
//   0x295AE8 GsBufferBlocks
//   0x295BB0 DmaSendGifPacket295BB0
//   0x295CA0 CreateCdSemaphores
//   0x295D88 ShutdownSoundRpc
//   0x295E28 RunPendingCallback7948
//   0x295E80 InstallHandler12
//   0x295EF8 GsRpcOpen295EF8
//   0x2961F8 Call295EF8NoFlags
//   0x296218 GsRpcBegin296218
//   0x296370 GsRpcSync296370
//   0x296410 GsRpcSync296410
//   0x296480 GsRpcBegin296480
//   0x2965D8 GsRpcInit2965D8
//   0x2968C0 GsRpcCommand2968C0
//   0x296AD8 GsRpcCommandRetry296AD8
//   0x296CF8 SoundRpcGetStatus
//   0x296DB0 SoundRpcSendValue
//   0x296E88 SifRpcRequest5
//   0x296EB8 SifRpcRequest1
//   0x296EF0 SifRpcRequest9
//   0x296F28 SifRpcRequest3
//   0x296F60 IopTransfer296F60
//   0x2970F0 GsRpcRequest2970F0
//   0x297258 DmaChannelStop297258
//   0x2972D0 ToKseg0
//   0x2972F8 ZeroBytes
//   0x297330 GetTable680388
//   0x297358 DmaReset297358
//   0x297438 DmaPutEnv297438
//   0x297618 StreamAttachFile
//   0x297680 SetChannelBuffer
//   0x297708 QueryFlagOrCall297258
//   0x297748 DmaChannelClearStr297748
//   0x2977F0 Vu0MulMatrixVectors
//   0x2978D8 IstreamConstruct
//   0x2979C0 StreambufSkipWhitespace

// ===== 0x292E58 ForEachTriangleWithCallback (was 00292e58_ForEachTriangleWithCallback.cpp) =====
// 0x292E58 ForEachTriangleWithCallback(atomic, query) (reached through a pointer; its funcs2 entry 0x292E50 starts
// with a dead epilogue): sets the query's callback (+0x18) to 0x292E98 and walks the atomic's triangles with
// ForEachTriangle293070(atomic, query). Returns atomic.
#include "ps2x_decomp.h"
namespace fn_00292e58 {
PS2X_DECOMP(0x292E58, ForEachTriangleWithCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t atomic = arg(ctx, 0), query = arg(ctx, 1);
    g.st32(query + 0x18u, 0x292E98u);
    call(rdram, ctx, runtime, 0x293070u, {atomic, query});
    return ret(ctx, atomic);
}
} // namespace fn_00292e58

// ===== 0x292E98 WordEqualsKey292E98 (was 00292e98_WordEqualsKey292E98.cpp) =====
// 0x292E98 WordEqualsKey292E98(p, key): 1 if the word at p (sign-extended) equals key (all 64 bits), else 0.
#include "ps2x_decomp.h"
namespace fn_00292e98 {
PS2X_DECOMP(0x292E98, WordEqualsKey292E98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, sext(g.ld32(arg(ctx, 0))) == reg64(ctx, 5) ? 1u : 0u);
}
} // namespace fn_00292e98

// ===== 0x292EA8 AccumulateTexelDensity (was 00292ea8_AccumulateTexelDensity.cpp) =====
// 0x292EA8 AccumulateTexelDensity(uvs, positions, i0, i1, i2, stats): for the triangle i0 i1 i2, the texture area
// |uv cross product| / 2 * (raster width * height) (raster = *stats[+8], its +0xC * +0x10) and the world area
// |(p1 - p0) x (p2 - p0)| / 2 (0x24EAA0 = vector length). When the world area is above 0 and the texture area above
// 1, sqrt(world * stats[+0x14] / texture) is added to stats[+0xC] and stats[+0x10] counts it.
// Returns what the game leaves in v0 (the new count, or what 0x24EAA0 left).
// PS2RECOMP-QUIRK: float results round to the nearest float here, and c.lt.s follows IEEE rules (upper_fpu.h); the
// EE FPU chops (rounds toward zero) and has no NaN / Inf / denormals.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00292ea8 {
PS2X_DECOMP(0x292EA8, AccumulateTexelDensity, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: the edges at +0 / +0x10, their cross product at +0x20
    const uint32_t uvs = arg(ctx, 0), positions = arg(ctx, 1);
    const uint32_t i0 = arg(ctx, 2), i1 = arg(ctx, 3), i2 = arg(ctx, 4), stats = arg(ctx, 5);
    const float savedF20 = ctx->f[20], savedF21 = ctx->f[21];
    const float half = fbits(0x3F000000u);

    // texture area: (u0 v1 - u1 v0 + u1 v2 - u2 v1 + u2 v0 - u0 v2) / 2, in texels
    const uint32_t t0 = uvs + i0 * 8u, t1 = uvs + i1 * 8u, t2 = uvs + i2 * 8u;
    const float v0 = g.ldf(t0 + 4u), u0 = g.ldf(t0), u1 = g.ldf(t1), v1 = g.ldf(t1 + 4u);
    const float u1v0 = mul_s(u1, v0);
    const float v2 = g.ldf(t2 + 4u);
    const float u0v1 = mul_s(u0, v1);
    const float u2 = g.ldf(t2);
    const float u1v2 = mul_s(u1, v2);
    const uint32_t raster = g.ld32(g.ld32(stats + 8u));
    const float u2v1 = mul_s(u2, v1);
    float sum = sub_s(u0v1, u1v0);
    const float u2v0 = mul_s(u2, v0);
    const float u0v2 = mul_s(u0, v2);
    sum = add_s(sum, u1v2);
    const int32_t texels = static_cast<int32_t>(g.ld32(raster + 0xCu) * g.ld32(raster + 0x10u));
    sum = add_s(sub_s(sum, u2v1), u2v0);
    const float texelCount = cvtsw(texels);
    const float textureArea = mul_s(abs_s(mul_s(sub_s(sum, u0v2), half)), texelCount);

    // world area: |(p1 - p0) x (p2 - p0)| / 2
    const uint32_t p0 = positions + i0 * 12u, p1 = positions + i1 * 12u, p2 = positions + i2 * 12u;
    const uint32_t e1 = stackFrame.at(0x00), e2 = stackFrame.at(0x10), cross = stackFrame.at(0x20);
    const float x0 = g.ldf(p0), y0 = g.ldf(p0 + 4u), z0 = g.ldf(p0 + 8u);
    const float ax = sub_s(g.ldf(p1), x0);
    g.stf(e1, ax);
    const float ay = sub_s(g.ldf(p1 + 4u), y0);
    g.stf(e1 + 4u, ay);
    const float az = sub_s(g.ldf(p1 + 8u), z0);
    g.stf(e1 + 8u, az);
    const float bx = sub_s(g.ldf(p2), x0);
    g.stf(e2, bx);
    const float by = sub_s(g.ldf(p2 + 4u), y0);
    g.stf(e2 + 4u, by);
    const float bz = sub_s(g.ldf(p2 + 8u), z0);
    g.stf(e2 + 8u, bz);
    const float crossX = sub_s(mul_s(ay, bz), mul_s(az, by));
    const float crossY = sub_s(mul_s(az, bx), mul_s(ax, bz));
    const float crossZ = sub_s(mul_s(ax, by), mul_s(ay, bx));
    g.stf(cross + 8u, crossZ);
    g.stf(cross + 4u, crossY);
    g.stf(cross, crossX);
    ctx->f[20] = half;
    ctx->f[21] = textureArea;
    setReg(ctx, 2, 0xCu); // what the game leaves in a2 / a3 / t0 / v0
    setReg(ctx, 6, p0);
    setReg(ctx, 7, p1);
    setReg(ctx, 8, p2);
    setReg(ctx, 4, cross);
    call(rdram, ctx, runtime, 0x24EAA0u);
    const float worldArea = mul_s(ctx->f[0], half);
    ctx->f[1] = worldArea;
    ctx->f[0] = 0.0f;
    if (lt_s(ctx->f[0], worldArea))
    {
        ctx->f[0] = fbits(0x3F800000u);
        if (lt_s(ctx->f[0], textureArea))
        {
            ctx->f[0] = sqrt_s(div_s(mul_s(worldArea, g.ldf(stats + 0x14u)), textureArea));
            ctx->f[1] = add_s(g.ldf(stats + 0xCu), ctx->f[0]);
            const uint32_t count = g.ld32(stats + 0x10u) + 1u;
            setReg(ctx, 2, count);
            g.st32(stats + 0x10u, count);
            g.stf(stats + 0xCu, ctx->f[1]);
        }
    }
    ctx->f[20] = savedF20;
    ctx->f[21] = savedF21;
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00292ea8

// ===== 0x293070 ForEachTriangle293070 (was 00293070_ForEachTriangle293070.cpp) =====
// 0x293070 ForEachTriangle293070(atomic, query) (RenderWare atomic triangle walk): the atomic's geometry (+0x18;
// its flags +8 are read before the NULL check, as in the game). Geometries flagged 0x1000000, NULL ones and ones
// with no morph targets (+0x1C) are skipped. Else a buffer of 12 bytes per vertex (+0x14) is allocated (RwMalloc, hint
// 0x10198) and filled with the morph target's (+0x5C) vertices (+0x14) transformed by the frame matrix
// (0x24EBE8(buffer, vertices, count, 0x226528(the atomic's frame +4))). Each triangle (+0x2C, 8 bytes: 3 vertex
// indexes, material index at +6) whose material (+0x20 list) passes the query's test (query +0x18 (material,
// query +8)) goes to 0x292EA8(+0x34, the untransformed vertices, i0, i1, i2, query). The buffer is freed. Returns
// the atomic.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00293070 {
PS2X_DECOMP(0x293070, ForEachTriangle293070, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    const uint32_t atomic = arg(ctx, 0), query = arg(ctx, 1), gl = rw_engine::kGlobals;
    const uint32_t geometry = g.ld32(atomic + 0x18u);
    if ((g.ld32(geometry + 8u) & 0x1000000u) != 0 || geometry == 0 ||
        static_cast<int32_t>(g.ld32(geometry + 0x1Cu)) <= 0)
        return ret(ctx, atomic);
    const uint32_t count = g.ld32(geometry + 0x14u);
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(count)) * 0xC;
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product))); // mult: LO / HI
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    const uint32_t buffer = call(rdram, ctx, runtime, g.ld32(gl + 0x108u), {static_cast<uint32_t>(product), 0x10198u});
    const uint32_t morph = g.ld32(geometry + 0x5Cu);
    const uint32_t matrix = call(rdram, ctx, runtime, 0x226528u, {g.ld32(atomic + 4u)});
    call(rdram, ctx, runtime, 0x24EBE8u, {buffer, g.ld32(morph + 0x14u), count, matrix});
    const uint32_t target = g.ld32(geometry + 0x34u);
    for (uint32_t i = 0; i < g.ld32(geometry + 0x10u); ++i)
    {
        const uint32_t triangle = g.ld32(geometry + 0x2Cu) + i * 8u;
        const uint32_t material = g.ld32(g.ld32(geometry + 0x20u) + (static_cast<uint32_t>(g.ld16(triangle + 6u)) << 2));
        if (call(rdram, ctx, runtime, g.ld32(query + 0x18u), {material, g.ld32(query + 8u)}) != 0)
            call(rdram, ctx, runtime, 0x292EA8u,
                 {target, g.ld32(morph + 0x14u), g.ld16(triangle), g.ld16(triangle + 2u), g.ld16(triangle + 4u), query});
    }
    call(rdram, ctx, runtime, g.ld32(gl + 0x10Cu), {buffer});
    return ret(ctx, atomic);
}
} // namespace fn_00293070

// ===== 0x2931D0 QuatRotateVectors (was 002931d0_QuatRotateVectors.cpp) =====
// 0x2931D0 QuatRotateVectors(out, v, n, q): out[i] = q * v[i] * q^-1 for n 3-float vectors, as (w^2 - |u|^2) v +
// 2 (u . v) u + 2 w (u x v) with q = (u, w), in the original's order. Returns out; f0 as the original leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002931d0 {
PS2X_DECOMP(0x2931D0, QuatRotateVectors, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), q = arg(ctx, 3);
    uint32_t v = arg(ctx, 1), o = out;
    int32_t n = static_cast<int32_t>(arg(ctx, 2));
    const float qx = g.ldf(q), qy = g.ldf(q + 4), qz = g.ldf(q + 8), qw = g.ldf(q + 0xC);
    const float k = sub_s(mul_s(qw, qw), add_s(add_s(mul_s(qx, qx), mul_s(qy, qy)), mul_s(qz, qz)));
    const float tx = add_s(qx, qx), ty = add_s(qy, qy), tz = add_s(qz, qz);           // 2u
    const float wx = mul_s(tx, qw), wy = mul_s(ty, qw), wz = mul_s(tz, qw);           // 2wu
    ctx->f[0] = wz;
    for (; n > 0; --n, v += 0xC, o += 0xC)
    {
        const float vx = g.ldf(v), vy = g.ldf(v + 4), vz = g.ldf(v + 8);
        const float d = add_s(add_s(mul_s(tx, vx), mul_s(ty, vy)), mul_s(tz, vz));
        const float cx = sub_s(mul_s(wy, vz), mul_s(wz, vy)), cy = sub_s(mul_s(wz, vx), mul_s(wx, vz)),
                    cz = sub_s(mul_s(wx, vy), mul_s(wy, vx));
        g.stf(o, cx);
        g.stf(o + 4, cy);
        g.stf(o + 8, cz);
        const float s0 = g.ldf(o), s1 = g.ldf(o + 4), s2 = g.ldf(o + 8);
        const float r0 = add_s(s0, mul_s(g.ldf(q), d));
        g.stf(o, r0);
        const float r1 = add_s(s1, mul_s(g.ldf(q + 4), d));
        g.stf(o + 4, r1);
        const float r2 = add_s(s2, mul_s(g.ldf(q + 8), d));
        g.stf(o + 8, r2);
        g.stf(o, add_s(r0, mul_s(g.ldf(v), k)));
        g.stf(o + 4, add_s(r1, mul_s(g.ldf(v + 4), k)));
        ctx->f[0] = mul_s(g.ldf(v + 8), k);
        g.stf(o + 8, add_s(r2, ctx->f[0]));
    }
    ret(ctx, out);
}
} // namespace fn_002931d0

// ===== 0x293348 MatrixToQuat293348 (was 00293348_MatrixToQuat293348.cpp) =====
// 0x293348 MatrixToQuat293348(quat, matrix) (3x3 rotation, rows 16 bytes apart): 0 when either pointer is NULL.
// With a positive trace: s = sqrt(trace + 1), w = s / 2 (+0xC) and x / y / z = (m12 - m21, m20 - m02, m01 - m10) *
// (0.5 / s). Otherwise the largest diagonal element picks one of three helpers (0x2935A8 for m00, 0x293628 for
// m11, 0x2936A8 for m22), called with the same arguments. Returns 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00293348 {
PS2X_DECOMP(0x293348, MatrixToQuat293348, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame
    const uint32_t q = arg(ctx, 0), m = arg(ctx, 1);
    if (q == 0 || m == 0)
        return ret(ctx, 0);
    const float m00 = g.ldf(m), m11 = g.ldf(m + 0x14u), m22 = g.ldf(m + 0x28u);
    ctx->f[4] = m00;
    ctx->f[2] = m11;
    ctx->f[3] = m22;
    ctx->f[0] = add_s(m00, m11);
    ctx->f[1] = 0.0f;
    const float trace = add_s(ctx->f[0], m22);
    ctx->f[5] = trace;
    if (lt_s(0.0f, trace))
    {
        const float s = sqrt_s(add_s(trace, fbits(0x3F800000u)));
        const float half = fbits(0x3F000000u);
        const float k = div_s(half, s);
        g.stf(q + 0xCu, mul_s(s, half));
        g.stf(q + 0u, mul_s(sub_s(g.ldf(m + 0x18u), g.ldf(m + 0x24u)), k));
        ctx->f[1] = mul_s(sub_s(g.ldf(m + 0x20u), g.ldf(m + 0x8u)), k);
        g.stf(q + 4u, ctx->f[1]);
        ctx->f[2] = g.ldf(m + 0x10u);
        ctx->f[0] = mul_s(sub_s(g.ldf(m + 4u), ctx->f[2]), k);
        g.stf(q + 8u, ctx->f[0]);
        ctx->f[3] = k;
        return ret(ctx, 1);
    }
    uint32_t helper;
    if (lt_s(m11, m00))
        helper = lt_s(m22, m00) ? 0x2935A8u : 0x2936A8u;
    else
        helper = lt_s(m22, m11) ? 0x293628u : 0x2936A8u;
    setReg(ctx, 2, helper);
    call(rdram, ctx, runtime, helper, {});
    return ret(ctx, 1);
}
} // namespace fn_00293348

// ===== 0x293450 QuatToAxisAngle (was 00293450_QuatToAxisAngle.cpp) =====
// 0x293450 QuatToAxisAngle(quat, axis, angle): splits a quaternion {x, y, z, w} into a unit axis and an angle.
// length = |xyz|; half = 0x26CE80(length, w) (an atan2); when half > gp[-0x7F80] the axis is -xyz / length and the
// angle (gp[-0x7F7C] - half) * gp[-0x7F78], else xyz / length and half * gp[-0x7F74]. A zero length gives a zero
// axis. Returns quat; any null pointer sets error {0x195, 0x24A120(0x80000016, axis)} (0x24A068) and returns 0.
// PS2RECOMP-QUIRK: float results round to the nearest float here, and c.lt.s follows IEEE rules (upper_fpu.h); the
// EE FPU chops (rounds toward zero) and has no NaN / Inf / denormals.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00293450 {
PS2X_DECOMP(0x293450, QuatToAxisAngle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the error record is built at +0
    const uint32_t quat = arg(ctx, 0), axis = arg(ctx, 1), angle = arg(ctx, 2);
    const uint32_t gp = reg(ctx, 28);
    if (quat == 0 || axis == 0 || angle == 0)
    {
        const uint32_t record = stackFrame.at(0);
        g.st32(record, 0x195u);
        setReg(ctx, 4, 0x80000016u);
        g.st32(record + 4u, call(rdram, ctx, runtime, 0x24A120u)); // a1 / a2 still hold axis / angle
        setReg(ctx, 4, record);
        call(rdram, ctx, runtime, 0x24A068u);
        return ret(ctx, 0);
    }
    const float savedF20 = ctx->f[20];
    const float x = g.ldf(quat), y = g.ldf(quat + 4u), z = g.ldf(quat + 8u);
    const float yy = mul_s(y, y), zz = mul_s(z, z);
    const float length = sqrt_s(add_s(add_s(mul_s(x, x), yy), zz));
    float scale = 0.0f; // 1 / length
    ctx->f[0] = 0.0f;
    if (lt_s(0.0f, length))
    {
        ctx->f[0] = fbits(0x3F800000u);
        scale = div_s(ctx->f[0], length);
    }
    ctx->f[1] = zz;
    ctx->f[2] = yy;
    ctx->f[12] = length;
    ctx->f[13] = g.ldf(quat + 0xCu);
    ctx->f[20] = scale;
    call(rdram, ctx, runtime, 0x26CE80u);
    const float half = ctx->f[0];
    ctx->f[3] = half;
    if (lt_s(g.ldf(gp - 0x7F80u), half))
    {
        const float negScale = neg_s(scale);
        ctx->f[2] = negScale;
        g.stf(axis, mul_s(g.ldf(quat), negScale));
        g.stf(axis + 4u, mul_s(g.ldf(quat + 4u), negScale));
        ctx->f[0] = mul_s(g.ldf(quat + 8u), negScale);
        g.stf(axis + 8u, ctx->f[0]);
        ctx->f[0] = g.ldf(gp - 0x7F78u);
        ctx->f[1] = mul_s(sub_s(g.ldf(gp - 0x7F7Cu), half), ctx->f[0]);
        g.stf(angle, ctx->f[1]);
    }
    else
    {
        g.stf(axis, mul_s(g.ldf(quat), scale));
        g.stf(axis + 4u, mul_s(g.ldf(quat + 4u), scale));
        ctx->f[0] = mul_s(g.ldf(quat + 8u), scale);
        g.stf(axis + 8u, ctx->f[0]);
        ctx->f[1] = mul_s(half, g.ldf(gp - 0x7F74u));
        g.stf(angle, ctx->f[1]);
    }
    ctx->f[20] = savedF20;
    return ret(ctx, quat);
}
} // namespace fn_00293450

// ===== 0x2935A8 MatrixToQuatX (was 002935a8_MatrixToQuatX.cpp) =====
// 0x2935A8 MatrixToQuatX(quat, matrix): the matrix -> quaternion case where the x term is biggest (RwMatrix: right
// +0x00, up +0x10, at +0x20): s = sqrt(rx - (uy + az) + 1); x = s / 2; with t = 0.5 / s: w = (uz - ay) t,
// y = (ry + ux) t, z = (rz + ax) t. Returns quat (f0 = z).
// PS2RECOMP-QUIRK: float results round to the nearest float here (upper_fpu.h); the EE FPU chops (rounds toward zero).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_002935a8 {
PS2X_DECOMP(0x2935A8, MatrixToQuatX, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t q = arg(ctx, 0), m = arg(ctx, 1);
    const float s = sqrt_s(add_s(sub_s(g.ldf(m + 0x00u), add_s(g.ldf(m + 0x14u), g.ldf(m + 0x28u))), 1.0f));
    const float t = div_s(0.5f, s);
    g.stf(q + 0x0u, mul_s(s, 0.5f));
    g.stf(q + 0xCu, mul_s(sub_s(g.ldf(m + 0x18u), g.ldf(m + 0x24u)), t));
    g.stf(q + 0x4u, mul_s(add_s(g.ldf(m + 0x04u), g.ldf(m + 0x10u)), t));
    const float z = mul_s(add_s(g.ldf(m + 0x08u), g.ldf(m + 0x20u)), t);
    g.stf(q + 0x8u, z);
    ctx->f[0] = z;
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_002935a8

// ===== 0x293628 MatrixToQuatY (was 00293628_MatrixToQuatY.cpp) =====
// 0x293628 MatrixToQuatY(quat, matrix): the matrix -> quaternion case where the y term is biggest:
// s = sqrt(uy - (az + rx) + 1); y = s / 2; with t = 0.5 / s: w = (ax - rz) t, z = (uz + ay) t, x = (ry + ux) t.
// Returns quat (f0 = x).
// PS2RECOMP-QUIRK: float results round to the nearest float here (upper_fpu.h); the EE FPU chops (rounds toward zero).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00293628 {
PS2X_DECOMP(0x293628, MatrixToQuatY, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t q = arg(ctx, 0), m = arg(ctx, 1);
    const float s = sqrt_s(add_s(sub_s(g.ldf(m + 0x14u), add_s(g.ldf(m + 0x28u), g.ldf(m + 0x00u))), 1.0f));
    const float t = div_s(0.5f, s);
    g.stf(q + 0x4u, mul_s(s, 0.5f));
    g.stf(q + 0xCu, mul_s(sub_s(g.ldf(m + 0x20u), g.ldf(m + 0x08u)), t));
    g.stf(q + 0x8u, mul_s(add_s(g.ldf(m + 0x18u), g.ldf(m + 0x24u)), t));
    const float x = mul_s(add_s(g.ldf(m + 0x10u), g.ldf(m + 0x04u)), t);
    g.stf(q + 0x0u, x);
    ctx->f[0] = x;
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_00293628

// ===== 0x2936A8 MatrixToQuatZ (was 002936a8_MatrixToQuatZ.cpp) =====
// 0x2936A8 MatrixToQuatZ(quat, matrix): the matrix -> quaternion case where the z term is biggest:
// s = sqrt(az - (rx + uy) + 1); z = s / 2; with t = 0.5 / s: w = (ry - ux) t, x = (rz + ax) t, y = (uz + ay) t.
// Returns quat (f0 = y).
// PS2RECOMP-QUIRK: float results round to the nearest float here (upper_fpu.h); the EE FPU chops (rounds toward zero).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_002936a8 {
PS2X_DECOMP(0x2936A8, MatrixToQuatZ, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t q = arg(ctx, 0), m = arg(ctx, 1);
    const float s = sqrt_s(add_s(sub_s(g.ldf(m + 0x28u), add_s(g.ldf(m + 0x00u), g.ldf(m + 0x14u))), 1.0f));
    const float t = div_s(0.5f, s);
    g.stf(q + 0x8u, mul_s(s, 0.5f));
    g.stf(q + 0xCu, mul_s(sub_s(g.ldf(m + 0x04u), g.ldf(m + 0x10u)), t));
    g.stf(q + 0x0u, mul_s(add_s(g.ldf(m + 0x20u), g.ldf(m + 0x08u)), t));
    const float y = mul_s(add_s(g.ldf(m + 0x18u), g.ldf(m + 0x24u)), t);
    g.stf(q + 0x4u, y);
    ctx->f[0] = y;
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_002936a8

// ===== 0x293728 PadLibraryInit (was 00293728_PadLibraryInit.cpp) =====
// 0x293728 PadLibraryInit(mode) (pad library): the first time (0x67E720 clear) binds the two pad RPC clients,
// 0x707640 to server 0x80000100 and 0x707668 to 0x80000101 (0x3249D8, retried after a 0x10000 busy-wait until the
// client's server pointer +0x24 is set), then asks the pad module for its version (0x2943E0). A version whose
// major part (>> 8) is not 4 returns 0, first printing two messages when 0x67E724 is set (0x6ACEE8, then
// 0x6ACF10 with 4, 0, major, minor). Otherwise, and on every later call, it clears the pad tables (PadInit 0x2938C0(mode)),
// sets 0x67E720 and returns PadInit's result.
#include "ps2x_decomp.h"
namespace fn_00293728 {
PS2X_DECOMP(0x293728, PadLibraryInit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const int kSave[4] = {16, 17, 18, 19};
    static const uint32_t kAt[4] = {0x00, 0x10, 0x20, 0x30};
    for (int i = 0; i < 4; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 4; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x40)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t kInitDone = 0x67E720u, kVerbose = 0x67E724u;
    const uint64_t mode = reg64(ctx, 4);
    setReg64(ctx, 19, sext(0x680000u));
    setReg64(ctx, 18, mode);
    auto padInit = [&]() {
        call(rdram, ctx, runtime, 0x2938C0u, {static_cast<uint32_t>(mode)});
        setReg64(ctx, 3, 1);
        g.st32(kInitDone, 1);
        return finish(reg64(ctx, 2));
    };
    if (g.ld32(kInitDone) != 0)
        return padInit();

    // bind client 0 (the busy-wait only between tries; in registers it leaves v0 = v1 = -1)
    const uint32_t client0 = 0x707640u, client1 = 0x707668u;
    setReg64(ctx, 17, sext(0x700000u));
    setReg64(ctx, 16, sext(client0));
    for (bool first = true;; first = false)
    {
        if (!first)
        {
            for (int32_t spin = 0x10000; spin != -1; --spin)
            {
            }
            setReg64(ctx, 2, ~0ull);
            setReg64(ctx, 3, ~0ull);
        }
        call(rdram, ctx, runtime, 0x3249D8u, {client0, 0x80000100u, 0u});
        setReg64(ctx, 3, sext(g.ld32(client0 + 0x24u)));
        if (g.ld32(client0 + 0x24u) != 0)
            break;
        setReg64(ctx, 2, 0x10000u);
    }
    setReg64(ctx, 2, 0x10000u);
    setReg64(ctx, 17, sext(client0));
    setReg64(ctx, 16, sext(client1));
    for (bool first = true;; first = false)
    {
        if (!first)
        {
            for (int32_t spin = 0x10000; spin != -1; --spin)
            {
            }
            setReg64(ctx, 2, ~0ull);
            setReg64(ctx, 3, ~0ull);
        }
        call(rdram, ctx, runtime, 0x3249D8u, {client1, 0x80000101u, 0u});
        setReg64(ctx, 3, sext(g.ld32(client0 + 0x4Cu)));
        if (g.ld32(client0 + 0x4Cu) != 0)
            break;
        setReg64(ctx, 2, 0x10000u);
    }
    setReg64(ctx, 2, 0x10000u);

    const uint32_t version = call(rdram, ctx, runtime, 0x2943E0u);
    const int32_t major = static_cast<int32_t>(version) >> 8;
    setReg64(ctx, 17, reg64(ctx, 2));
    setReg64(ctx, 16, sext(static_cast<uint32_t>(major)));
    if (major == 4)
        return padInit();
    const uint32_t verbose = g.ld32(kVerbose);
    setReg64(ctx, 3, sext(verbose));
    setReg64(ctx, 2, sext(0x680000u));
    setReg64(ctx, 4, sext(0x6B0000u));
    if (verbose != 0)
    {
        call(rdram, ctx, runtime, 0x323AF0u, {0x6ACEE8u});
        call(rdram, ctx, runtime, 0x323AF0u, {0x6ACF10u, 4u, 0u, static_cast<uint32_t>(major), version & 0xFFu});
    }
    return finish(0);
}
} // namespace fn_00293728

// ===== 0x293878 PadDmaHandler (was 00293878_PadDmaHandler.cpp) =====
// 0x293878 PadDmaHandler(info) (pad library interrupt handler): when a user callback is set (0x67E728) calls it with
// info+0xC, under the gp the library saved at 0x707900 (the caller's gp is kept in s0 and put back); then sync and ei
// (interrupts back on, cop0 status bit 16). Returns the callback's result, or 0x680000 (the address part the game
// leaves in v0) without one.
#include "ps2x_decomp.h"
namespace fn_00293878 {
PS2X_DECOMP(0x293878, PadDmaHandler, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    st<uint64_t>(rdram, frame.at(0x00), reg64(ctx, 16));
    const uint32_t callback = g.ld32(0x67E728u);
    setReg64(ctx, 3, sext(callback));
    setReg64(ctx, 2, sext(0x680000u));
    if (callback != 0)
    {
        const uint64_t callerGp = reg64(ctx, 28);
        setReg64(ctx, 16, callerGp);
        setReg64(ctx, 28, sext(g.ld32(0x707900u)));
        const uint32_t info = static_cast<uint32_t>(reg64(ctx, 4));
        call(rdram, ctx, runtime, callback, {g.ld32(info + 0xCu)});
        setReg64(ctx, 28, callerGp);
    }
    ctx->cop0_status |= 0x10000; // ei
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0x00)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00293878

// ===== 0x2938C0 PadInit (was 002938c0_PadInit.cpp) =====
// 0x2938C0 PadInit() (pad library): clears the open / data fields of the 4 slots of both ports in 0x707690 (+0x10,
// +0x14, +0x18 and the second port's at +0x80), sends command 0x10 (with *0x67E72C) to the pad server (SIF RPC
// 0x324BB8, client 0x707640, function 1, buffer 0x707880 both ways); 0 when that fails; else clears 0x67E728 and,
// with interrupts off (0x326E90, back on with 0x326EE0 when they were on), adds interrupt handler 0x293878 for
// cause 0x80000019 (0x323F18). Returns the reply's +0xC.
#include "ps2x_decomp.h"
namespace fn_002938c0 {
PS2X_DECOMP(0x2938C0, PadInit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: the RPC's end-callback argument is at its +0
    constexpr uint32_t kBuffer = 0x707880u;
    for (uint32_t slot = 0; slot < 4; ++slot)
    {
        const uint32_t entry = 0x707690u + slot * 0x1Cu;
        g.st32(entry + 0x10u, 0);
        g.st32(entry + 0x18u, 0);
        g.st32(entry + 0x14u, 0);
        g.st32(entry + 0x80u, 0);
        g.st32(entry + 0x88u, 0);
        g.st32(entry + 0x84u, 0);
    }
    g.st32(kBuffer + 0x10u, 0);
    g.st32(kBuffer, 0x10);
    g.st32(kBuffer + 0x14u, g.ld32(0x67E72Cu));
    g.st32(stackFrame.at(0), 0);
    const uint32_t result =
        call(rdram, ctx, runtime, 0x324BB8u, {0x707640u, 1, 0, kBuffer, 0x80u, kBuffer, 0x80u, 0});
    if (static_cast<int32_t>(result) < 0)
        return ret(ctx, 0);
    g.st32(0x67E728u, 0);
    const uint32_t wasOn = call(rdram, ctx, runtime, 0x326E90u);
    call(rdram, ctx, runtime, 0x323F18u, {0x80000019u, 0x293878u, 0});
    if (wasOn == 1)
        call(rdram, ctx, runtime, 0x326EE0u);
    return ret(ctx, g.ld32(kBuffer + 0xCu));
}
} // namespace fn_002938c0

// ===== 0x2939C0 PadSendCommandBlock (was 002939c0_PadSendCommandBlock.cpp) =====
// 0x2939C0 PadSendCommandBlock(port, slot) (pad library): sends the slot's command block (+4 of the entry 0x707690 +
// port * 0x70 + slot * 0x1C) to the pad module by SIF DMA: fails while the previous transfer (+0xC) is still running
// (0x3216C0 gives 0 or more); else bumps the block's counter (+0), writes it back (0x321B90, 0x20 bytes) and queues
// it (0x3216E0, one 0x20-byte transfer to the entry's +8 area, the half picked by the counter's low bit), keeping
// the transfer id in +0xC and returning 1. A failed send prints a message (0x6ACF38, 0x323AF0) when 0x67E724 is set
// and returns 0.
// (0791: from the seventh worker's held_1006, now with the game's register saves in the frame.)
#include "ps2x_decomp.h"
namespace fn_002939c0 {
PS2X_DECOMP(0x2939C0, PadSendCommandBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x150); // the transfer description is at its +0
    static const int kSave[4] = {16, 17, 18, 19};
    static const uint32_t kAt[4] = {0x100, 0x110, 0x120, 0x130};
    for (int i = 0; i < 4; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x140), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 4; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x140)));
        ctx->pc = reg(ctx, 31);
    };
    const uint64_t port64 = reg64(ctx, 4), slot64 = reg64(ctx, 5);
    const uint32_t port = static_cast<uint32_t>(port64), slot = static_cast<uint32_t>(slot64);
    const uint32_t entry = 0x707690u + slot * 0x1Cu + port * 0x70u;
    const uint32_t block = g.ld32(entry + 4u);
    setReg64(ctx, 18, port64);
    setReg64(ctx, 16, slot64);
    setReg64(ctx, 19, sext(0x700000u));
    setReg64(ctx, 17, sext(block));
    auto fail = [&]() {
        if (g.ld32(0x67E724u) != 0)
            call(rdram, ctx, runtime, 0x323AF0u, {0x6ACF38u});
        return finish(0);
    };
    const uint32_t previous = g.ld32(entry + 0xCu);
    if (previous != 0)
    {
        setReg64(ctx, 2, sext(entry)); // a syscall stub: in the kit v0 stays what the game had there
        call(rdram, ctx, runtime, 0x3216C0u, {previous, entry});
        if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
            return fail();
    }
    const uint32_t counter = g.ld32(block) + 1u;
    const uint32_t destination = g.ld32(entry + 8u) + ((counter & 1u) << 5);
    setReg64(ctx, 19, sext(0x707690u));
    setReg64(ctx, 18, sext(slot * 0x1Cu + port * 0x70u));
    setReg64(ctx, 16, sext(destination));
    g.st32(block, counter);
    setReg64(ctx, 2, (counter & 1u) << 5);
    call(rdram, ctx, runtime, 0x321B90u, {block, block + 0x1Fu, counter, slot * 0x1Cu});
    const uint32_t transfer = frame.at(0); // {source, destination, size, mode}
    g.st32(transfer + 4u, destination);
    g.st32(transfer, block);
    g.st32(transfer + 8u, 0x20);
    g.st32(transfer + 0xCu, 0);
    setReg64(ctx, 2, 0x20u); // (as above)
    call(rdram, ctx, runtime, 0x3216E0u, {transfer, 1u});
    const uint64_t id = reg64(ctx, 2);
    if (id == 0)
        return fail();
    g.st32(entry + 0xCu, static_cast<uint32_t>(id));
    return finish(1);
}
} // namespace fn_002939c0

// ===== 0x293AD8 PadPortOpen (was 00293ad8_PadPortOpen.cpp) =====
// 0x293AD8 PadPortOpen(port, slot, buffer) (pad library, scePadPortOpen): the DMA buffer must be 64-byte aligned and
// the port / slot entry (0x707690 + port * 0x70 + slot * 0x1C) not already open (+0x10 == 1), else a message is
// printed (0x323AF0, when 0x67E724 is set) and 0 returned. Both 0x80-byte halves of the buffer are reset (+0x58 0,
// +0x70 5, +0x71 2, +0x67 0, the first 0x20 bytes 0xFF by 0x3124F4, +0x60 0), then the open command {1, port, slot,
// _, buffer} at 0x707880 goes to the pad module (0x324BB8 sceSifCallRpc on 0x707640, function 1, 0x80 bytes each
// way; < 0 gives 0). The entry is then marked open with the buffer, the module's reply +0x14 at +8, +0xC 0 and its
// own word at 0x707780 + port * 0x80 + slot * 0x20 (cleared) at +4. Returns the reply's +0xC.
#include "ps2x_decomp.h"
namespace fn_00293ad8 {
PS2X_DECOMP(0x293AD8, PadPortOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: the RPC call's 9th argument (0) is at its +0
    constexpr uint32_t kCommand = 0x707880u;
    const uint32_t port = arg(ctx, 0), slot = arg(ctx, 1), buffer = arg(ctx, 2);
    const bool debug = g.ld32(0x67E724u) != 0;
    if ((buffer & 0x3Fu) != 0)
    {
        if (debug)
            call(rdram, ctx, runtime, 0x323AF0u, {0x6ACF58u, buffer});
        return ret(ctx, 0);
    }
    const uint32_t entry = 0x707690u + slot * 0x1Cu + port * 0x70u;
    if (g.ld32(entry + 0x10u) == 1)
    {
        if (debug)
            call(rdram, ctx, runtime, 0x323AF0u, {0x6ACF88u, port, slot});
        return ret(ctx, 0);
    }
    for (uint32_t half = buffer; half < buffer + 0x100u; half += 0x80u)
    {
        g.st32(half + 0x58u, 0);
        g.st8(half + 0x70u, 5);
        g.st8(half + 0x71u, 2);
        g.st8(half + 0x67u, 0);
        call(rdram, ctx, runtime, 0x3124F4u, {half, 0xFFu, 0x20u});
        g.st32(half + 0x60u, 0);
    }
    g.st32(kCommand, 1);
    g.st32(kCommand + 4u, port);
    g.st32(kCommand + 8u, slot);
    g.st32(kCommand + 0x10u, buffer);
    g.st32(stackFrame.at(0), 0);
    if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x324BB8u,
                                  {0x707640u, 1, 0, kCommand, 0x80u, kCommand, 0x80u, 0})) < 0)
        return ret(ctx, 0);
    const uint32_t word = 0x707780u + slot * 0x20u + port * 0x80u;
    const uint32_t reply = g.ld32(kCommand + 0x14u);
    g.st32(entry + 0x10u, 1);
    g.st32(word, 0);
    g.st32(entry + 0xCu, 0);
    g.st32(entry + 8u, reply);
    g.st32(entry, buffer);
    g.st32(entry + 4u, word);
    return ret(ctx, g.ld32(kCommand + 0xCu));
}
} // namespace fn_00293ad8

// ===== 0x293CC0 PadGetDmaState (was 00293cc0_PadGetDmaState.cpp) =====
// 0x293CC0 PadGetDmaState(port, slot, copy) (pad library): with interrupts off (0x326E90, which gives 1 when they
// were on; 0x326EE0 turns them back on), takes the slot's DMA buffer (*(0x707690 + port * 0x70 + slot * 0x1C)),
// drops it from the data cache (0x321B90, 0x100 bytes) and picks the newer of its two 0x80-byte halves (the second
// when the first's frame count +0x58 is below the second's +0xD8). The half is copied to copy when copy is set.
// Returns the half's address.
#include "ps2x_decomp.h"
namespace fn_00293cc0 {
PS2X_DECOMP(0x293CC0, PadGetDmaState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t port = arg(ctx, 0), slot = arg(ctx, 1), copy = arg(ctx, 2);
    const uint32_t wasOn = call(rdram, ctx, runtime, 0x326E90u);
    const uint32_t buffer = g.ld32(0x707690u + slot * 0x1Cu + port * 0x70u);
    call(rdram, ctx, runtime, 0x321B90u, {buffer, buffer + 0xFFu});
    const uint32_t half = static_cast<int32_t>(g.ld32(buffer + 0x58u)) < static_cast<int32_t>(g.ld32(buffer + 0xD8u))
                              ? 0x80u : 0u;
    if (copy != 0)
        for (uint32_t o = 0; o < 0x80u; o += 8) // the game copies by doublewords (ldl/ldr when not aligned)
            g.stu64(copy + o, g.ldu64(buffer + half + o));
    if (wasOn == 1)
        call(rdram, ctx, runtime, 0x326EE0u);
    return ret(ctx, buffer + half);
}
} // namespace fn_00293cc0

// ===== 0x293E18 ReadPortSlotData (was 00293e18_ReadPortSlotData.cpp) =====
// 0x293E18 ReadPortSlotData(port, slot, out): 0 when the entry at 0x707690 + port * 0x70 + slot * 0x1C has nothing at
// +0x10; else reads it into a stack buffer with 0x293CC0(port, slot, buffer), copies the buffer's size (buffer +0x60)
// bytes to out (0x1D7F70 memcpy) and returns that size.
#include "ps2x_decomp.h"
namespace fn_00293e18 {
PS2X_DECOMP(0x293E18, ReadPortSlotData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t port = reg64(ctx, 4), out = reg64(ctx, 6);
    const int64_t p70 = static_cast<int64_t>(static_cast<int32_t>(port)) * 0x70; // mult1: LO1 / HI1
    ctx->lo1 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(p70)));
    ctx->hi1 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(p70 >> 32)));
    const int64_t s1c = static_cast<int64_t>(static_cast<int32_t>(reg(ctx, 5))) * 0x1C; // mult: LO / HI
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(s1c)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(s1c >> 32)));
    Frame stackFrame(ctx, 0xA0); // the game's stack frame: callees see the same stack addresses
    const uint32_t entry = 0x707690u + static_cast<uint32_t>(s1c) + static_cast<uint32_t>(p70);
    const uint32_t word = g.ld32(entry + 0x10u);
    setReg64(ctx, 7, port);
    setReg(ctx, 4, static_cast<uint32_t>(s1c) + static_cast<uint32_t>(p70));
    setReg(ctx, 3, word);
    setReg(ctx, 2, entry);
    if (word == 0)
        return ret(ctx, 0);
    const uint32_t buffer = stackFrame.at(0);
    setReg64(ctx, 4, port);
    setReg(ctx, 6, buffer);
    call(rdram, ctx, runtime, 0x293CC0u);
    setReg(ctx, 6, g.ld32(buffer + 0x60u));
    setReg64(ctx, 4, out);
    setReg(ctx, 5, buffer);
    call(rdram, ctx, runtime, 0x1D7F70u);
    return ret(ctx, g.ld32(buffer + 0x60u));
}
} // namespace fn_00293e18

// ===== 0x293E90 PadGetState (was 00293e90_PadGetState.cpp) =====
// 0x293E90 PadGetState(port, slot) (pad library): 0x63 when the port / slot has no buffer open (0x707690 + port *
// 0x70 + slot * 0x1C, word +0x10); else reads its state record into a stack buffer (0x293CC0) and returns its state
// byte (+0x70), with state 6 and sub-state 2 (+0x71) reported as 5.
#include "ps2x_decomp.h"
namespace fn_00293e90 {
PS2X_DECOMP(0x293E90, PadGetState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the game's stack frame: the record is read into its first 0x80 bytes
    const uint32_t port = arg(ctx, 0), slot = arg(ctx, 1);
    const uint32_t entry = 0x707690u + slot * 0x1Cu + port * 0x70u;
    if (g.ld32(entry + 0x10u) == 0)
        return ret(ctx, 0x63);
    call(rdram, ctx, runtime, 0x293CC0u, {port, slot, stackFrame.at(0)});
    const uint32_t state = g.ld8(stackFrame.at(0x70));
    if (state == 6u && g.ld8(stackFrame.at(0x71)) == 2u)
        return ret(ctx, 5);
    return ret(ctx, state);
}
} // namespace fn_00293e90

// ===== 0x293F10 PadSetReqState (was 00293f10_PadSetReqState.cpp) =====
// 0x293F10 PadSetReqState(port, slot, state) (pad library): 0 when the port/slot entry (0x707690 + port * 0x70 +
// slot * 0x1C) is not open (+0x10); else, with interrupts off (0x326E90, back on with 0x326EE0 when they were on),
// stores the requested state at +0x71 of the pad's data block (0x293CC0(port, slot, 0)) and writes the block back
// (0x321B90, 0x80 bytes); returns 1.
#include "ps2x_decomp.h"
namespace fn_00293f10 {
PS2X_DECOMP(0x293F10, PadSetReqState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t port = arg(ctx, 0), slot = arg(ctx, 1), state = arg(ctx, 2);
    const uint32_t entry = 0x707690u + slot * 0x1Cu + port * 0x70u;
    if (g.ld32(entry + 0x10u) == 0)
        return ret(ctx, 0);
    setReg(ctx, 4, slot * 0x1Cu + port * 0x70u); // the game's leftover a0
    const uint32_t wasOn = call(rdram, ctx, runtime, 0x326E90u);
    const uint32_t data = call(rdram, ctx, runtime, 0x293CC0u, {port, slot, 0});
    g.st8(data + 0x71u, static_cast<uint8_t>(state));
    call(rdram, ctx, runtime, 0x321B90u, {data, data + 0x7Fu});
    if (wasOn == 1)
        call(rdram, ctx, runtime, 0x326EE0u);
    return ret(ctx, 1);
}
} // namespace fn_00293f10

// ===== 0x293FC8 PortSlotStatus (was 00293fc8_PortSlotStatus.cpp) =====
// 0x293FC8 PortSlotStatus(port, slot): 0 when the entry at 0x707690 + port * 0x70 + slot * 0x1C has nothing at +0x10;
// else the byte at +0x71 of what 0x293CC0(port, slot, 0) returns.
#include "ps2x_decomp.h"
namespace fn_00293fc8 {
PS2X_DECOMP(0x293FC8, PortSlotStatus, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t port = reg64(ctx, 4);
    const int64_t p70 = static_cast<int64_t>(static_cast<int32_t>(port)) * 0x70; // mult1: LO1 / HI1
    ctx->lo1 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(p70)));
    ctx->hi1 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(p70 >> 32)));
    const int64_t s1c = static_cast<int64_t>(static_cast<int32_t>(reg(ctx, 5))) * 0x1C; // mult: LO / HI
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(s1c)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(s1c >> 32)));
    const uint32_t entry = 0x707690u + static_cast<uint32_t>(s1c) + static_cast<uint32_t>(p70);
    const uint32_t word = g.ld32(entry + 0x10u);
    setReg64(ctx, 4, port);
    setReg64(ctx, 6, port);
    setReg(ctx, 3, word);
    if (word == 0)
        return ret(ctx, 0);
    setReg(ctx, 2, entry);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x293CC0u);
    return ret(ctx, g.ld8(reg(ctx, 2) + 0x71u));
}
} // namespace fn_00293fc8

// ===== 0x294030 PadInfoMode (was 00294030_PadInfoMode.cpp) =====
// 0x294030 PadInfoMode(port, slot, term, index) (pad library, scePadInfoMode): 0 when the port / slot entry (0x707690
// + port * 0x70 + slot * 0x1C, +0x10) is not open. Else reads the pad's state block into the stack (0x293CC0(port,
// slot, buffer)); 0 unless the block is valid (+0x72 == 1) and the pad is not in state 2 (+0x71). Then by term:
// 1 = the current mode's id (+0x65) >> 4 (0 for 0xF3); 2 = the current mode's id from the mode table (+0x50, half
// words) at the current index (+0x69); 3 = the current index; 4 = the number of modes (+0x68) when index is -1,
// else table entry index when index < that number (else 0). Terms 2-4 give 0 when +0x64 is 1. Anything else gives 0.
#include "ps2x_decomp.h"
namespace fn_00294030 {
PS2X_DECOMP(0x294030, PadInfoMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: the state block is at its +0
    const uint32_t port = arg(ctx, 0), slot = arg(ctx, 1), term = arg(ctx, 2);
    const int32_t index = static_cast<int32_t>(arg(ctx, 3));
    if (g.ld32(0x707690u + slot * 0x1Cu + port * 0x70u + 0x10u) == 0)
        return ret(ctx, 0);
    const uint32_t info = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x293CC0u, {port, slot, info});
    if (g.ld8(info + 0x72u) != 1 || g.ld8(info + 0x71u) == 2)
        return ret(ctx, 0);
    auto modeId = [&](uint32_t i) { return static_cast<uint32_t>(g.ld16(info + 0x50u + i * 2u)); };
    switch (static_cast<int32_t>(term))
    {
    case 1:
    {
        const uint32_t current = g.ld8(info + 0x65u);
        return ret(ctx, current == 0xF3u ? 0u : current >> 4);
    }
    case 2:
        if (g.ld8(info + 0x64u) == 1)
            return ret(ctx, 0);
        return ret(ctx, modeId(g.ld8(info + 0x69u)));
    case 3:
        if (g.ld8(info + 0x64u) == 1)
            return ret(ctx, 0);
        return ret(ctx, g.ld8(info + 0x69u));
    case 4:
        if (g.ld8(info + 0x64u) == 1)
            return ret(ctx, 0);
        if (index == -1)
            return ret(ctx, g.ld8(info + 0x68u));
        if (index < static_cast<int32_t>(g.ld8(info + 0x68u)))
            return ret(ctx, modeId(static_cast<uint32_t>(index)));
        return ret(ctx, 0);
    default:
        return ret(ctx, 0);
    }
}
} // namespace fn_00294030

// ===== 0x294168 PadSetMainMode (was 00294168_PadSetMainMode.cpp) =====
// 0x294168 PadSetMainMode(port, slot, mode, lock) (pad library): sends command 6 {port, slot, mode, lock} to the pad
// server (SIF RPC 0x324BB8 on the client at 0x707640, function 1, buffer 0x707880 both ways, 0x80 bytes); 0 when the
// call fails, else the reply's +0x14, after asking for state 2 with PadSetReqState when the reply is 1.
#include "ps2x_decomp.h"
namespace fn_00294168 {
PS2X_DECOMP(0x294168, PadSetMainMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: the RPC's end-callback argument is at its +0
    constexpr uint32_t kBuffer = 0x707880u;
    const uint32_t port = arg(ctx, 0), slot = arg(ctx, 1);
    g.st32(kBuffer + 0xCu, arg(ctx, 2));
    g.st32(kBuffer + 0x10u, arg(ctx, 3));
    g.st32(kBuffer, 6);
    g.st32(kBuffer + 4u, port);
    g.st32(kBuffer + 8u, slot);
    g.st32(stackFrame.at(0), 0);
    const uint32_t result =
        call(rdram, ctx, runtime, 0x324BB8u, {0x707640u, 1, 0, kBuffer, 0x80u, kBuffer, 0x80u, 0});
    if (static_cast<int32_t>(result) < 0)
        return ret(ctx, 0);
    if (g.ld32(kBuffer + 0x14u) == 1)
        call(rdram, ctx, runtime, 0x293F10u, {port, slot, 2});
    return ret(ctx, g.ld32(kBuffer + 0x14u));
}
} // namespace fn_00294168

// ===== 0x294220 PadSetActAlign (was 00294220_PadSetActAlign.cpp) =====
// 0x294220 PadSetActAlign(port, slot, align) (pad library): 0 unless the pad's state (0x293CC0 copies its data block
// to the stack; byte +0x72) is 1; else copies the 6 actuator bytes to +0xC of the slot's command block (+4 of the
// entry 0x707690 + port * 0x70 + slot * 0x1C), sets its +4 = 1 and +8 = 6, and sends it (0x2939C0); returns 1 when
// that gives 1, else 0.
#include "ps2x_decomp.h"
namespace fn_00294220 {
PS2X_DECOMP(0x294220, PadSetActAlign, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xC0); // the game's stack frame: the data block copy is at its +0
    const uint32_t port = arg(ctx, 0), slot = arg(ctx, 1), align = arg(ctx, 2);
    const uint32_t copy = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x293CC0u, {port, slot, copy});
    if (g.ld8(copy + 0x72u) != 1)
        return ret(ctx, 0);
    const uint32_t block = g.ld32(0x707690u + slot * 0x1Cu + port * 0x70u + 4u);
    for (uint32_t i = 0; i < 6; ++i)
        g.st8(block + 0xCu + i, g.ld8(align + i));
    g.st32(block + 4u, 1);
    g.st32(block + 8u, 6);
    setReg(ctx, 6, block);
    setReg(ctx, 7, block + 0xCu);
    const uint32_t sent = call(rdram, ctx, runtime, 0x2939C0u, {port, slot});
    return ret(ctx, sent == 1 ? 1u : 0u);
}
} // namespace fn_00294220

// ===== 0x2942E8 PadSetActDirect (was 002942e8_PadSetActDirect.cpp) =====
// 0x2942E8 PadSetActDirect(port, slot, values) (pad library): sends command 8 {port, slot, the 6 actuator bytes} to
// the pad server (SIF RPC 0x324BB8 on the client at 0x707640, function 1, buffer 0x707880 both ways, 0x80 bytes); 0
// when the call fails, else the reply's +0x14, after asking for state 2 with PadSetReqState when the reply is 1.
#include "ps2x_decomp.h"
namespace fn_002942e8 {
PS2X_DECOMP(0x2942E8, PadSetActDirect, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: the RPC's end-callback argument is at its +0
    constexpr uint32_t kBuffer = 0x707880u;
    const uint32_t port = arg(ctx, 0), slot = arg(ctx, 1), values = arg(ctx, 2);
    g.st32(kBuffer, 8);
    g.st32(kBuffer + 4u, port);
    g.st32(kBuffer + 8u, slot);
    for (uint32_t i = 0; i < 6; ++i)
        g.st8(kBuffer + 0xCu + i, g.ld8(values + i));
    g.st32(stackFrame.at(0), 0);
    const uint32_t result =
        call(rdram, ctx, runtime, 0x324BB8u, {0x707640u, 1, 0, kBuffer, 0x80u, kBuffer, 0x80u, 0});
    if (static_cast<int32_t>(result) < 0)
        return ret(ctx, 0);
    if (g.ld32(kBuffer + 0x14u) == 1)
        call(rdram, ctx, runtime, 0x293F10u, {port, slot, 2});
    return ret(ctx, g.ld32(kBuffer + 0x14u));
}
} // namespace fn_002942e8

// ===== 0x2943E0 SifRequest12 (was 002943e0_SifRequest12.cpp) =====
// 0x2943E0 SifRequest12(): asks the IOP module for function 0x12 (0x324BB8 SifCallRpc(0x707640, 1, 0, the buffer
// 0x707880 in and out, 0x80 bytes each, no end function)); returns the buffer's word +0xC, or 0 when the call failed.
#include "ps2x_decomp.h"
namespace fn_002943e0 {
PS2X_DECOMP(0x2943E0, SifRequest12, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kBuffer = 0x707880u;
    g.st32(kBuffer, 0x12);
    g.st32(stackFrame.at(0), 0); // the 9th argument (end-function argument) on the stack
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 3, 0x12);
    call(rdram, ctx, runtime, 0x324BB8u, {0x707640u, 1, 0, kBuffer, 0x80u, kBuffer, 0x80u, 0});
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
        return ret(ctx, 0);
    return ret(ctx, g.ld32(kBuffer + 0xCu));
}
} // namespace fn_002943e0

// ===== 0x294450 GsResetGraph294450 (was 00294450_GsResetGraph294450.cpp) =====
// 0x294450 GsResetGraph294450(mode, interlace, videoMode, frameMode): sceGsResetGraph. The arguments are shorts.
//  mode 0: full reset. GS CSR = 0x200 (reset); the library state (0x2945E0(): 0x67E770) gets +0 interlace,
//          +2 videoMode, +4 frameMode != 0, +6 the GS revision (CSR bits 16-23); 0x321660(0xFF00) (the kernel's
//          GS reset); if +8 is set (a pending vsync handler): 0x321D58(2), 0x321020(2, +0xC), then +0xC = +8 = 0.
//          Then SetGsCrt (0x320F20: interlace & 1, videoMode & 0xFF, frameMode & 1), a tail call.
//  mode 1: GS CSR = 0x100 (flush) only; returns 0x12001000 (the CSR address the game leaves in v0).
//  mode 5: the state as for mode 0 without the reset or the handler, then SetGsCrt.
//  other modes: nothing (returns 1 for a negative mode, 5 for 2-4 and 6+).
#include "ps2x_decomp.h"
namespace fn_00294450 {
PS2X_DECOMP(0x294450, GsResetGraph294450, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kCsr = 0x12001000u;
    Frame frame(ctx, 0x50);
    static const int kSave[4] = {16, 17, 18, 19};
    static const uint32_t kAt[4] = {0x00, 0x10, 0x20, 0x30};
    for (int i = 0; i < 4; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    auto restore = [&]() {
        for (int i = 0; i < 4; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x40)));
    };
    auto finish = [&](uint64_t v0) {
        restore();
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    // the arguments as the game shifts them: a1-a3 stay << 16 in their registers
    const int32_t mode = static_cast<int16_t>(arg(ctx, 0));
    const int32_t interlace = static_cast<int16_t>(arg(ctx, 1));
    const int32_t videoMode = static_cast<int16_t>(arg(ctx, 2));
    const int32_t frameMode = static_cast<int16_t>(arg(ctx, 3));
    setReg64(ctx, 4, sext(static_cast<uint32_t>(mode)));
    for (int r = 5; r <= 7; ++r)
        setReg64(ctx, r, sext(reg(ctx, r) << 16));
    setReg64(ctx, 17, sext(static_cast<uint32_t>(interlace)));
    setReg64(ctx, 18, sext(static_cast<uint32_t>(videoMode)));
    setReg64(ctx, 19, sext(static_cast<uint32_t>(frameMode)));
    if (mode == 1)
    {
        g.st64(kCsr, 0x100u);
        return finish(kCsr);
    }
    if (mode != 0 && mode != 5)
        return finish(mode < 2 ? 1u : 5u);
    const uint32_t state = call(rdram, ctx, runtime, 0x2945E0u, {}); // a0-a3 go on as they are
    setReg64(ctx, 16, reg64(ctx, 2));
    uint64_t v0;
    if (mode == 0)
    {
        g.st64(kCsr, 0x200u);
        g.st16(state, static_cast<uint16_t>(interlace));
        const uint64_t csr = g.ld64(kCsr);
        g.st16(state + 2u, static_cast<uint16_t>(videoMode));
        g.st16(state + 6u, static_cast<uint16_t>((csr >> 16) & 0xFFu));
        call(rdram, ctx, runtime, 0x321660u, {0xFF00u});
        g.st16(state + 4u, frameMode != 0 ? 1u : 0u);
        v0 = sext(g.ld32(state + 8u));
        if (v0 != 0)
        {
            call(rdram, ctx, runtime, 0x321D58u, {2u});
            call(rdram, ctx, runtime, 0x321020u, {2u, g.ld32(state + 0xCu)});
            v0 = reg64(ctx, 2);
            g.st32(state + 0xCu, 0);
            g.st32(state + 8u, 0);
        }
    }
    else
    {
        const uint64_t csr = g.ld64(kCsr);
        g.st16(state + 4u, frameMode != 0 ? 1u : 0u);
        g.st16(state, static_cast<uint16_t>(interlace));
        v0 = (csr >> 16) & 0xFFu;
        g.st16(state + 2u, static_cast<uint16_t>(videoMode));
        g.st16(state + 6u, static_cast<uint16_t>(v0));
        setReg64(ctx, 3, kCsr);
    }
    // SetGsCrt, as the game's tail jump: the frame is gone and ra is the caller's
    restore();
    setReg64(ctx, 2, v0);
    setReg64(ctx, 4, static_cast<uint32_t>(interlace) & 1u);
    setReg64(ctx, 5, static_cast<uint32_t>(videoMode) & 0xFFu);
    setReg64(ctx, 6, static_cast<uint32_t>(frameMode) & 1u);
    call(rdram, ctx, runtime, 0x320F20u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00294450

// ===== 0x2945E0 Global67E770 (was 002945e0_Global67E770.cpp) =====
// 0x2945E0 Global67E770(): the address 0x67E770 (a game object kept there).
#include "ps2x_decomp.h"
namespace fn_002945e0 {
PS2X_DECOMP(0x2945E0, Global67E770, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x67E770u);
}
} // namespace fn_002945e0

// ===== 0x2945F0 GsResetPath (was 002945f0_GsResetPath.cpp) =====
// 0x2945F0 GsResetPath() (graphics library): resets the paths to the GS. VIF1: FBRST = 1 (reset), ERR = 2; VU1 reset
// (bit 9 of the VU0 FBRST register vi28, which PS2Recomp keeps masked to bits 0xC0C, so nothing changes there); sends
// the two quadwords at 0x67E780 (a VIF1 init packet) to the VIF1 FIFO 0x10005000; GIF CTRL = 1 (reset).
#include "ps2x_decomp.h"
namespace fn_002945f0 {
PS2X_DECOMP(0x2945F0, GsResetPath, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kVif1Fbrst = 0x10003C10u, kVif1Err = 0x10003C20u, kVif1Fifo = 0x10005000u, kGifCtrl = 0x10003000u;
    const uint32_t packet = 0x67E780u;
    g.st32(kVif1Fbrst, 1);
    g.st32(kVif1Err, 2);
    // cfc2 / ctc2 vi28 (FBRST): set the VU1 reset bit, as the recompiler keeps it
    const uint32_t fbrst = (ctx->vu0_fbrst | 0x200u);
    ctx->vu0_fbrst = fbrst & 0x00000C0Cu;
    // the two quadwords, as lq / sq through a0 and v0
    std::memcpy(&ctx->r[4], rdram + packet, 16);
    runtime->Store128(rdram, ctx, kVif1Fifo, ctx->r[4]);
    std::memcpy(&ctx->r[2], rdram + packet + 0x10u, 16);
    runtime->Store128(rdram, ctx, kVif1Fifo, ctx->r[2]);
    g.st32(kGifCtrl, 1);
    setReg64(ctx, 7, 1);
    setReg64(ctx, 5, sext(packet));
    setReg64(ctx, 6, sext(kVif1Fifo));
    setReg64(ctx, 3, sext(kGifCtrl));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002945f0

// ===== 0x294658 IsRomNewerThan20010608 (was 00294658_IsRomNewerThan20010608.cpp) =====
// 0x294658 IsRomNewerThan20010608(): reads "rom0:ROMVER" (0x3257D8 open, 0x325E20 one byte at a time up to the
// terminating 0 or 256 bytes, 0x325A68 close) and returns 1 when the date at its end (the 8 digits that end 9 bytes
// before the stop, read with 0x314F78 atoi) is after 20010608, else 0; -1 when the file can't be opened.
#include "ps2x_decomp.h"
namespace fn_00294658 {
PS2X_DECOMP(0x294658, IsRomNewerThan20010608, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x140); // the game's stack frame: the text is read to its +0
    const uint32_t text = stackFrame.at(0);
    // the game saves s0, s1, s2 and ra right after the text: the number read at its end can run on into them
    g.st64(stackFrame.at(0x100), reg64(ctx, 16));
    g.st64(stackFrame.at(0x110), reg64(ctx, 17));
    g.st64(stackFrame.at(0x120), reg64(ctx, 18));
    g.st64(stackFrame.at(0x130), reg64(ctx, 31));
    const uint32_t file = call(rdram, ctx, runtime, 0x3257D8u, {0x6AD018u, 1});
    if (static_cast<int32_t>(file) < 0)
        return ret(ctx, 0xFFFFFFFFu);
    uint32_t length = 0;
    while (length < 0x100u)
    {
        call(rdram, ctx, runtime, 0x325E20u, {file, text + length, 1});
        if (g.ld8(text + length) == 0)
            break;
        ++length;
    }
    if (length == 0x100u)
        setReg(ctx, 5, text + length); // the game's a1 when the text fills the buffer
    call(rdram, ctx, runtime, 0x325A68u, {file});
    const int32_t date = static_cast<int32_t>(call(rdram, ctx, runtime, 0x314F78u, {text + length - 9u}));
    return ret(ctx, date > 20010608 ? 1u : 0u);
}
} // namespace fn_00294658

// ===== 0x2946F8 GetGsDxDyOffset_2946F8 (was 002946f8_GetGsDxDyOffset_2946F8.cpp) =====
// 0x2946F8 GetGsDxDyOffset: a private copy of the libkernel stub (in the code at 0x29xxxx). Kernel call 0x80: GetGsDxDyOffset(mode, dx, dy, dw, dh): the screen offsets for a video mode.
// addiu v1, zero, 0x80; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_002946f8 {
PS2X_DECOMP(0x2946F8, GetGsDxDyOffset_2946F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x2946F8u, 0x80);
}
} // namespace fn_002946f8

// ===== 0x294708 GsSetDefDispEnv294708 (was 00294708_GsSetDefDispEnv294708.cpp) =====
// 0x294708 GsSetDefDispEnv294708(disp, psm, w, h, dx, dy): sceGsSetDefDispEnv. The size / offset arguments are
// shorts. Fills the display environment for the library's video mode (state +2: 2 NTSC, 3 PAL, 0x50 480p):
//  - the display offset correction: (0, 0, 0, 0), or for modes other than NTSC / PAL, when 0x294658(mode) says the
//    mode has one, the four words 0x2946F8(mode, ...) gives;
//  - +0 PMODE 0x66; +8 SMODE2: 2 progressive, else 1 / 3 (field / frame) by the frame mode (state +4);
//  - +0x10 DISPFB: FBW (w + 63) / 64, PSM;
//  - +0x18 DISPLAY: NTSC / PAL: MAGH = (w + 2559) / w, DX = 636 / 656 + offset + dx * MAGH, DY = 50 / 72 + offset
//    + dy (interlace) or 25 / 36 + ... (progressive), DW = w * MAGH - 1, DH = 2h - 1 in frame mode, else h - 1;
//    480p: MAGH 1, DX = (720 - w) / 2 * 2 + offset + 2 dx + 232, DY = offset + dy + 35, DW = 2w - 1, DH = h - 1;
//    other modes: not written, the "unsupported mode" message at 0x6AD028 is printed (0x323AF0);
//  - +0x20 BGCOLOR 0.
// Returns what the game leaves in v0 (DISPLAY for NTSC / PAL, 0x800000 for 480p, the print's result otherwise).
// A zero w divides by zero as the game does (break 7, then the R5900's quotient: -1, or 1 for a negative dividend).
#include "ps2x_decomp.h"
namespace fn_00294708 {
PS2X_DECOMP(0x294708, GsSetDefDispEnv294708, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    static const int kSave[7] = {16, 17, 18, 19, 20, 21, 22};
    static const uint32_t kAt[7] = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70};
    for (int i = 0; i < 7; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x80), reg64(ctx, 31));
    const uint32_t sp = frame.at(0);
    const uint32_t disp = arg(ctx, 0);
    const int32_t psm = static_cast<int16_t>(arg(ctx, 1));
    const int32_t w = static_cast<int16_t>(arg(ctx, 2));
    const int32_t h = static_cast<int16_t>(arg(ctx, 3));
    const int32_t dx = static_cast<int16_t>(arg(ctx, 4));
    const int32_t dy = static_cast<int16_t>(arg(ctx, 5));
    for (int r = 5; r <= 9; ++r) // the game shifts a1-t1 up in place
        setReg64(ctx, r, sext(reg(ctx, r) << 16));
    setReg64(ctx, 16, sext(static_cast<uint32_t>(w)));
    setReg64(ctx, 18, sext(static_cast<uint32_t>(h)));
    setReg64(ctx, 19, reg64(ctx, 4));
    setReg64(ctx, 20, sext(static_cast<uint32_t>(dy)));
    setReg64(ctx, 21, sext(static_cast<uint32_t>(dx)));
    setReg64(ctx, 22, sext(static_cast<uint32_t>(psm)));
    const uint32_t state = call(rdram, ctx, runtime, 0x2945E0u, {});
    setReg64(ctx, 17, reg64(ctx, 2));

    // the display offset correction (four words on the stack)
    const uint16_t videoMode = g.ld16(state + 2u);
    bool haveOffsets = false;
    if (static_cast<uint32_t>(videoMode) - 2u >= 2u)
        haveOffsets = call(rdram, ctx, runtime, 0x294658u, {videoMode}) != 0;
    if (haveOffsets)
        call(rdram, ctx, runtime, 0x2946F8u, {static_cast<uint32_t>(static_cast<int16_t>(g.ld16(state + 2u))), sp, sp + 4u, sp + 8u, sp + 0xCu});
    else
        for (uint32_t o = 0; o < 0x10u; o += 4u)
            g.st32(sp + o, 0);
    const int32_t mode = static_cast<int16_t>(g.ld16(state + 2u));
    const uint16_t interlace = g.ld16(state);

    g.st64(disp, 0x66u);
    uint64_t smode2;
    if (static_cast<int16_t>(interlace) == 0)
        smode2 = 2;
    else
        smode2 = static_cast<int16_t>(g.ld16(state + 4u)) != 0 ? 3 : 1;
    g.st64(disp + 8u, smode2);
    g.st64(disp + 0x10u, (static_cast<uint64_t>(psm & 0xF) << 15) | (static_cast<uint64_t>(((w + 0x3F) >> 6) & 0x3F) << 9));

    const int64_t offX = static_cast<int32_t>(g.ld32(sp)), offY = static_cast<int32_t>(g.ld32(sp + 4u));
    auto divide = [&](int32_t dividend) -> int32_t {
        if (w == 0)
        {
            runtime->handleBreak(rdram, ctx);
            return dividend < 0 ? 1 : -1;
        }
        return dividend / w;
    };
    auto s32 = [](int64_t v) { return static_cast<int64_t>(static_cast<int32_t>(v)); };
    // DISPLAY for NTSC / PAL: DX base, DY base for interlace / progressive
    auto display = [&](int64_t baseX, int32_t baseYInterlace, int32_t baseYProgressive) -> uint64_t {
        const int32_t magh = divide(w + 0x9FF);
        const int64_t dwField = s32(s32(static_cast<int64_t>(magh) * w) - 1); // DW
        const uint64_t maghBits = static_cast<uint64_t>(s32(magh - 1)) << 23;
        const uint64_t x = static_cast<uint64_t>(s32(static_cast<int64_t>(dx) * magh) + offX + baseX) & 0xFFFu;
        uint64_t dh, y;
        if (static_cast<int16_t>(interlace) == 1)
        {
            y = (static_cast<uint64_t>(dy + static_cast<int32_t>(offY) + baseYInterlace) & 0xFFFu) << 12;
            dh = static_cast<int16_t>(g.ld16(state + 4u)) != 0 ? static_cast<uint64_t>(s32(2 * h - 1)) : static_cast<uint64_t>(s32(h - 1));
        }
        else
        {
            y = (static_cast<uint64_t>(dy + static_cast<int32_t>(offY) + baseYProgressive) & 0xFFFu) << 12;
            dh = static_cast<uint64_t>(s32(h - 1));
        }
        return maghBits | (static_cast<uint64_t>(dwField) << 32) | x | (dh << 44) | y;
    };
    uint64_t v0;
    if (mode == 2)
        v0 = display(0x27C, 0x32, 0x19);
    else if (mode == 3)
        v0 = display(0x290, 0x48, 0x24);
    else if (mode == 0x50)
    {
        const int32_t half = (0x2D0 - w) / 2;
        const int64_t x = s32(static_cast<int64_t>(half) * 2) + offX + (s32(static_cast<int64_t>(dx) * 2) + 0xE8);
        v0 = 0x800000u;
        g.st64(disp + 0x18u, (static_cast<uint64_t>(s32(h - 1)) << 44) | (static_cast<uint64_t>(s32(2 * w - 1)) << 32) |
                                 (static_cast<uint64_t>(x) & 0xFFFu) | v0 |
                                 ((static_cast<uint64_t>(dy + static_cast<int32_t>(offY) + 0x23) & 0xFFFu) << 12));
    }
    else
    {
        setReg64(ctx, 5, sext(static_cast<uint32_t>(mode)));
        setReg64(ctx, 6, interlace);
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD028u});
        v0 = reg64(ctx, 2);
    }
    if (mode == 2 || mode == 3)
        g.st64(disp + 0x18u, v0);
    g.st64(disp + 0x20u, 0);
    setReg64(ctx, 2, v0);
    for (int i = 0; i < 7; ++i)
        setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x80)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00294708

// ===== 0x294A80 GsPutDispEnv294A80 (was 00294a80_GsPutDispEnv294A80.cpp) =====
// 0x294A80 GsPutDispEnv294A80(env): sceGsPutDispEnv. Writes the display environment's registers to the GS:
// PMODE (env+0) always; for the GS revision 1 (state +6 == 1) DISPFB2 / DISPLAY2 (+0x10 / +0x18) and +0x20 to
// 0x120000C0; otherwise SMODE2 (+8), DISPFB2 / DISPLAY2 at 0x12000090 / 0x120000A0 and BGCOLOR (+0x20).
// Returns what the game leaves in v0: +0x18 for revision 1, else +0x20.
#include "ps2x_decomp.h"
namespace fn_00294a80 {
PS2X_DECOMP(0x294A80, GsPutDispEnv294A80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t env = arg(ctx, 0);
    setReg64(ctx, 16, reg64(ctx, 4));
    const uint32_t state = call(rdram, ctx, runtime, 0x2945E0u, {});
    uint64_t v0;
    g.st64(0x12000000u, g.ld64(env));
    if (static_cast<int16_t>(g.ld16(state + 6u)) == 1)
    {
        g.st64(0x12000070u, g.ld64(env + 0x10u));
        v0 = g.ld64(env + 0x18u);
        g.st64(0x12000080u, v0);
        g.st64(0x120000C0u, g.ld64(env + 0x20u));
    }
    else
    {
        g.st64(0x12000020u, g.ld64(env + 8u));
        g.st64(0x12000090u, g.ld64(env + 0x10u));
        g.st64(0x120000A0u, g.ld64(env + 0x18u));
        v0 = g.ld64(env + 0x20u);
        g.st64(0x120000E0u, v0);
    }
    setReg64(ctx, 2, v0);
    setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00294a80

// ===== 0x294B40 GsSetDefDrawEnv2 (was 00294b40_GsSetDefDrawEnv2.cpp) =====
// 0x294B40 GsSetDefDrawEnv2(env, psm, width, height, ztest, zpsm) (GS library, sceGsSetDefDrawEnv2; the shorts are
// sign-extended): 0x2958A8 for the second drawing context: FRAME_2 (0x4C: buffer width rounded up to 64, psm),
// ZBUF_2 (0x4E: the z buffer's block from 0x295AE8(psm, width, height), zpsm, ZMSK when ztest is 0), XYOFFSET_2
// (0x18: the centre of the 4096 space minus half the size, in 1/16 pixels), SCISSOR_2 (0x40: 0..w-1, 0..h-1),
// PRMODECONT (0x1A, bit 0 set), COLCLAMP (0x46, bit 0 set), DTHE (0x45: bit 0 = psm bit 1) and TEST_2 (0x47: ZTE
// with the given ztest, or always-pass when 0). Returns 8 (the number of pairs).
#include "ps2x_decomp.h"
namespace fn_00294b40 {
PS2X_DECOMP(0x294B40, GsSetDefDrawEnv2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint32_t env = arg(ctx, 0);
    const int32_t psm = static_cast<int16_t>(arg(ctx, 1)), width = static_cast<int16_t>(arg(ctx, 2));
    const int32_t height = static_cast<int16_t>(arg(ctx, 3)), ztest = static_cast<int16_t>(arg(ctx, 4));
    const int32_t zpsm = static_cast<int16_t>(arg(ctx, 5));
    auto sext16 = [](int64_t v) { return static_cast<int64_t>(static_cast<int16_t>(v)); };
    g.st64(env + 8u, 0x4C);
    g.st64(env, (static_cast<uint64_t>(((width + 0x3F) >> 6) & 0x3F) << 16) | (static_cast<uint64_t>(psm & 0xF) << 24));
    g.st64(env + 0x18u, 0x4E);
    setReg(ctx, 7, arg(ctx, 3) << 16); // the game's shifted copies stay in a3 / t0 / t1
    setReg(ctx, 8, arg(ctx, 4) << 16);
    setReg(ctx, 9, arg(ctx, 5) << 16);
    const uint32_t block = call(rdram, ctx, runtime, 0x295AE8u,
                                {static_cast<uint32_t>(psm), static_cast<uint32_t>(width), static_cast<uint32_t>(height)});
    uint64_t zbuf = static_cast<uint64_t>(sext16(static_cast<int32_t>(block))) | (static_cast<uint64_t>(zpsm & 0xF) << 24);
    if (ztest == 0)
        zbuf |= 1ull << 32;
    g.st64(env + 0x10u, zbuf);
    const int64_t halfH = sext16(height >> 1), halfW = sext16(width >> 1);
    const uint64_t prmodecont = g.ld64(env + 0x40u), colclamp = g.ld64(env + 0x50u);
    g.st64(env + 0x28u, 0x18);
    g.st64(env + 0x20u, (static_cast<uint64_t>(0x800 - halfW) << 4) | (static_cast<uint64_t>(0x800 - halfH) << 36));
    g.st64(env + 0x38u, 0x40);
    g.st64(env + 0x30u, (static_cast<uint64_t>(static_cast<int64_t>(width - 1)) << 16) |
                            (static_cast<uint64_t>(static_cast<int64_t>(height - 1)) << 48));
    g.st64(env + 0x48u, 0x1A);
    g.st64(env + 0x40u, prmodecont | 1u);
    g.st64(env + 0x58u, 0x46);
    g.st64(env + 0x50u, colclamp | 1u);
    g.st64(env + 0x68u, 0x45);
    const uint64_t dthe = g.ld64(env + 0x60u);
    g.st64(env + 0x60u, (psm & 2) ? (dthe | 1u) : (dthe & ~1ull));
    g.st64(env + 0x78u, 0x47);
    g.st64(env + 0x70u, ztest != 0 ? ((static_cast<uint64_t>(ztest & 3) << 17) | 0x10000u) : 0x30000u);
    return ret(ctx, 8);
}
} // namespace fn_00294b40

// ===== 0x294D28 GsSyncVField294D28 (was 00294d28_GsSyncVField294D28.cpp) =====
// 0x294D28 GsSyncVField294D28(mode): the GS library's vsync-wait. g = 0x2945E0() (the library state at 0x67E770).
// If g->+8 is 0: 0x3217B0(mode) (wait for the vblank / DMA) and the field bit from GS CSR (bit 13); if it is set:
// 0x321840() (the field read back through the kernel), bit 13 of it. Returns that bit in interlace mode 1
// (g->+0 == 1), else 1.
#include "ps2x_decomp.h"
namespace fn_00294d28 {
PS2X_DECOMP(0x294D28, GsSyncVField294D28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t state = call(rdram, ctx, runtime, 0x2945E0u, {}); // a0 (the mode) goes on as it came
    setReg64(ctx, 16, reg64(ctx, 2));
    if (g.ld32(state + 8u) == 0)
    {
        call(rdram, ctx, runtime, 0x3217B0u, {});
        if (static_cast<int16_t>(g.ld16(state)) != 1)
            return finish(1);
        const uint64_t csr = g.ld64(0x12001000u);
        return finish(sext(static_cast<uint32_t>((csr >> 13) & 1u)));
    }
    call(rdram, ctx, runtime, 0x321840u, {});
    const uint64_t field = (static_cast<uint64_t>(static_cast<int64_t>(reg64(ctx, 2)) >> 13)) & 1u;
    setReg64(ctx, 4, field); // the game leaves the bit in a0
    if (static_cast<int16_t>(g.ld16(state)) != 1)
        return finish(1);
    return finish(field);
}
} // namespace fn_00294d28

// ===== 0x294DC0 GsSyncPath294DC0 (was 00294dc0_GsSyncPath294DC0.cpp) =====
// 0x294DC0 GsSyncPath294DC0(mode, timeout): sceGsSyncPath. mode != 0: returns which paths are busy, as bits:
// 1 DMA channel 1 (VIF1) running, 2 channel 2 (GIF) running, 4 VIF1 busy (VIF1_STAT & 0x1F000003), 8 VU1 running
// (VPU_STAT & 0x100), 0x10 GIF busy (GIF_STAT & 0xC00). mode 0: waits for each of those in turn to clear, with one
// count over all the waits (the timeout argument is not used: the limit is 0x1000000); returns 0, or on a timeout
// prints which one did not finish and the DMA / VIF / GIF registers (0x323AF0) and returns -1.
#include "ps2x_decomp.h"

namespace ps2x_decomp
{
    // port 5534 (ps2x_decomp.cpp): pollStop that also works inside an interrupt handler
    void pollStopAnyDepth(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt);
}

PS2X_DECOMP(0x294DC0, GsSyncPath294DC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t kD1Chcr = 0x10009000u, kD2Chcr = 0x1000A000u, kVif1Stat = 0x10003C00u, kGifStat = 0x10003020u;
    auto vpuStat = [&]() { return ctx->vu0_vpu_stat; };
    const uint32_t mode = arg(ctx, 0);
    if (mode != 0)
    {
        uint32_t busy = (g.ld32(kD1Chcr) & 0x100u) != 0 ? 1u : 0u;
        if (g.ld32(kD2Chcr) & 0x100u)
            busy |= 2u;
        if (g.ld32(kVif1Stat) & 0x1F000003u)
            busy |= 4u;
        if (vpuStat() & 0x100u)
            busy |= 8u;
        if (g.ld32(kGifStat) & 0xC00u)
            busy |= 0x10u;
        return finish(busy);
    }
    uint32_t count = 0;
    // one wait: true when it timed out (the count goes up once more on the way out, as in the game)
    auto wait = [&](auto busy) {
        if (!busy())
            return false;
        do
        {
            const bool out = count > 0x1000000u;
            count++;
            if (out)
                return true;
            pollStopAnyDepth(rdram, ctx, runtime); // port 5534: the clock and the DMA / GS ends go on meanwhile
        } while (busy());
        return false;
    };
    uint32_t message = 0;
    if (wait([&] { return (g.ld32(kD1Chcr) & 0x100u) != 0; }))
        message = 0x6AD060u; // DMA ch.1 (VIF1)
    else if (wait([&] { return (g.ld32(kD2Chcr) & 0x100u) != 0; }))
        message = 0x6AD140u; // DMA ch.2 (GIF)
    else if (setReg64(ctx, 6, 0x1000000u), wait([&] { return (g.ld32(kVif1Stat) & 0x1F000003u) != 0; }))
        message = 0x6AD170u; // VIF1
    else if (wait([&] {
                 setReg64(ctx, 6, sext(vpuStat()));
                 return (vpuStat() & 0x100u) != 0;
             }))
        message = 0x6AD1A0u; // VU1
    else if (wait([&] { return (g.ld32(kGifStat) & 0xC00u) != 0; }))
        message = 0x6AD1C8u; // GIF
    if (message == 0)
    {
        setReg64(ctx, 5, count);
        return finish(0);
    }
    call(rdram, ctx, runtime, 0x323AF0u, {message, count});
    static const uint32_t kDump[10][2] = {
        {0x6AD090u, 0x10009000u}, {0x6AD0A0u, 0x10009030u}, {0x6AD0B0u, 0x10009010u}, {0x6AD0C0u, 0x10009020u},
        {0x6AD0D0u, 0x1000A000u}, {0x6AD0E0u, 0x1000A030u}, {0x6AD0F0u, 0x1000A010u}, {0x6AD100u, 0x1000A020u},
        {0x6AD110u, 0x10003C00u}, {0x6AD128u, 0x10003020u}};
    for (const auto &d : kDump)
        call(rdram, ctx, runtime, 0x323AF0u, {d[0], g.ld32(d[1])});
    return finish(0xFFFFFFFFFFFFFFFFull);
}

// ===== 0x2950D8 BuildGsSetupPacket2950D8 (was 002950d8_BuildGsSetupPacket2950D8.cpp) =====
// 0x2950D8 BuildGsSetupPacket2950D8(packet, x0, y0, x1, y1, w, x2, y2) (GS packet): fills a 0x70-byte packet:
// DMA/VIF words (+4 0x06008000, +8 0x13000000, +0xC 0x50000006), a GIF tag (+0x10 NLOOP 5, EOP, NREG 1 at bit 60,
// +0x18 REGS 0xE = A+D), then register pairs: +0x20 {x0, y0 << 16, x1 << 24}, reg 0x50; +0x30 {y1, w << 16}, reg
// 0x51; +0x40 {x2, y2 << 32}, reg 0x52; +0x50 0, reg 0x61; +0x60 1, reg 0x53; +0 = 0. The 16-bit values are
// sign-extended as the game does. Returns 7 (quadwords).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002950d8 {
PS2X_DECOMP(0x2950D8, BuildGsSetupPacket2950D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t packet = arg(ctx, 0);
    const auto s16 = [&](int r) { return static_cast<int64_t>(static_cast<int16_t>(reg(ctx, r))); };
    const auto shl16 = [&](int r) { // sll by 16, the 32-bit result sign-extended
        return static_cast<int64_t>(static_cast<int32_t>(reg(ctx, r) << 16));
    };
    // sq $zero, 0x10(a0) (the quadword store ignores the low 4 address bits), then the tag is merged into what is
    // there now
    std::memset(mem(rdram, (packet + 0x10u) & ~0xFu), 0, 16);
    const uint64_t tag = ((((g.ld64(packet + 0x10u) & ~0x7FFFull) | 5u | 0x8000u) & (~0ull >> 4)) | (1ull << 60));
    const uint64_t regs = (g.ld64(packet + 0x18u) & ~0xFull) | 0xEu;
    const uint64_t first = static_cast<uint64_t>(shl16(6)) | static_cast<uint64_t>(s16(5)) |
                           (static_cast<uint64_t>(s16(7)) << 24);
    const uint64_t second = static_cast<uint64_t>(shl16(9)) | static_cast<uint64_t>(s16(8));
    const uint64_t third = static_cast<uint64_t>(s16(10)) | (static_cast<uint64_t>(s16(11)) << 32);
    g.st32(packet + 4u, 0x06008000u);
    g.st64(packet + 0x68u, 0x53);
    g.st32(packet + 8u, 0x13000000u);
    g.st32(packet + 0xCu, 0x50000006u);
    g.st64(packet + 0x10u, tag);
    g.st64(packet + 0x18u, regs);
    g.st64(packet + 0x20u, first);
    g.st64(packet + 0x28u, 0x50);
    g.st64(packet + 0x30u, second);
    g.st64(packet + 0x38u, 0x51);
    g.st64(packet + 0x40u, third);
    g.st64(packet + 0x48u, 0x52);
    g.st64(packet + 0x58u, 0x61);
    g.st64(packet + 0x60u, 1);
    g.st32(packet, 0);
    g.st64(packet + 0x50u, 0);
    // the registers as the game leaves them
    setReg(ctx, 3, 0x06008000u);
    setReg64(ctx, 5, first);
    setReg(ctx, 6, 0x50000006u);
    setReg(ctx, 7, 0x13000000u);
    setReg64(ctx, 8, second);
    setReg(ctx, 9, 0x50);
    setReg64(ctx, 10, third);
    setReg(ctx, 11, 0x51);
    setReg64(ctx, 12, tag);
    setReg64(ctx, 13, regs);
    setReg(ctx, 14, 0x52);
    setReg(ctx, 15, 0x61);
    return ret(ctx, 7);
}
} // namespace fn_002950d8

// ===== 0x295218 GsSyncStoreImage (was 00295218_GsSyncStoreImage.cpp) =====
// 0x295218 GsSyncStoreImage(packet, dest) (graphics library, sceGsSyncStoreImage): reads a rectangle of GS memory back
// into main RAM through VIF1. packet is the 7-quadword GIF packet (BITBLTBUF at +0x20, TRXREG at +0x40 with the
// width in bits 0-11 and the height in bits 32-43).
//  1. Size by pixel format (BITBLTBUF bits 24-29): 32-bit, 24-bit, 16-bit (0x02 / 0x0A / 0x32 / 0x3A), 8-bit
//     (0x13 / 0x1B), 4-bit (0x14 / 0x24 / 0x2C); 0x30 / 0x31 as 32 / 24; other formats size 0. bytes = w * h * bpp:
//     whole quadwords split into blocks of 8 (s2) and the rest (s1), the odd bytes (s3). With odd bytes the height
//     is padded (to 4 rows for 32-bit, 16 for 24-bit, else 8) and written back to TRXREG (uncached), and the extra
//     quadwords of the padding (s6) are read and dropped.
//  2. Waits for VIF1 DMA (CHCR bit 8), masks the GS interrupts (GsGetIMR / GsPutIMR | 0x200), clears CSR FINISH,
//     sends the packet (QWC 7, CHCR 0x101) and waits for that DMA and for FINISH (CSR bit 1).
//  3. Turns the bus around (VIF1_STAT FDR, BUSDIR = 1), DMAs the 8-quadword blocks to dest (CHCR 0x100), then reads
//     the rest from the VIF1 FIFO by hand (each after FQC != 0), the odd bytes through the stack, drops the padding.
//  4. Turns the bus back (VIF1_STAT = 0, BUSDIR = 0), puts the IMR back, CSR = 2, sends the quadword at 0x67E7A0 to
//     the FIFO and returns 0.
// Every wait shares one budget of 0x1000000 polls (s0). Running out: VIF1 DMA -> message 0x6AD1F0; FINISH ->
// 0x6AD228 and the 0x67E7A0 quadword to the FIFO; the read-back DMA -> 0x6AD258, the FIFO -> 0x6AD298, both then
// resetting the GS side (CSR 0x100, BUSDIR 0, GIF CTRL 1, VIF1 FBRST 1). All return -1.
#include "ps2x_decomp.h"

namespace ps2x_decomp
{
    // port 5534 (ps2x_decomp.cpp): pollStop that also works inside an interrupt handler
    void pollStopAnyDepth(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt);
}
#include <cstring>

PS2X_DECOMP(0x295218, GsSyncStoreImage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    static const int kSave[7] = {16, 17, 18, 19, 20, 21, 22};
    for (int i = 0; i < 7; ++i)
        st<uint64_t>(rdram, frame.at(0x10u * (i + 1)), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x80), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 7; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(0x10u * (i + 1))));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x80)));
        ctx->pc = reg(ctx, 31);
    };
    auto ld128 = [&](uint32_t addr) {
        __m128i v;
        if (PS2Runtime::isSpecialAddress(addr))
            v = runtime->Load128(rdram, ctx, addr);
        else
            std::memcpy(&v, rdram + (ps2xRamOff9711(addr & ~15u)), 16);
        return v;
    };
    auto st128 = [&](uint32_t addr, const __m128i &v) {
        if (PS2Runtime::isSpecialAddress(addr))
            runtime->Store128(rdram, ctx, addr, v);
        else
            std::memcpy(rdram + (ps2xRamOff9711(addr & ~15u)), &v, 16);
    };
    const uint32_t kVif1Chcr = 0x10009000u, kVif1Madr = 0x10009010u, kVif1Qwc = 0x10009020u;
    const uint32_t kVif1Stat = 0x10003C00u, kVif1Fbrst = 0x10003C10u, kVif1Fifo = 0x10005000u, kGifCtrl = 0x10003000u;
    const uint32_t kCsr = 0x12001000u, kBusDir = 0x12001040u, kEndPacket = 0x67E7A0u;
    const uint32_t packet = static_cast<uint32_t>(reg64(ctx, 4)), dest = static_cast<uint32_t>(reg64(ctx, 5));
    auto dmaAddress = [](uint32_t addr) {
        return (addr & 0x70000000u) == 0x70000000u ? (addr & 0x0FFFFFFFu) | 0x80000000u : addr & 0x0FFFFFFFu;
    };

    // 1. the size
    const uint64_t trxreg = g.ld64(packet + 0x40u);
    const uint32_t psm = static_cast<uint32_t>(g.ld64(packet + 0x20u) >> 24) & 0x3Fu;
    const int32_t width = static_cast<int32_t>(trxreg & 0xFFFu);
    const int32_t height = static_cast<int32_t>((trxreg >> 32) & 0xFFFu);
    int32_t blocks = 0, rest = 0, oddBytes = 0, padding = 0, paddedHeight = 0;
    // bytes (as the game shifts them) and how a padded height turns into quadwords
    int32_t bytes = 0, quadwords = 0;
    int32_t paddedQuadwords = 0;
    bool sized = true;
    switch (psm)
    {
    case 0x00: case 0x30: // 32 bits
        bytes = (width * height) << 2;
        quadwords = bytes >> 4;
        break;
    case 0x01: case 0x31: // 24 bits
        bytes = width * height * 3;
        quadwords = bytes >> 4;
        break;
    case 0x02: case 0x0A: case 0x32: case 0x3A: // 16 bits
        bytes = (width * height) << 1;
        quadwords = bytes >> 4;
        break;
    case 0x13: case 0x1B: // 8 bits
        bytes = width * height;
        quadwords = bytes >> 4;
        break;
    case 0x14: case 0x24: case 0x2C: // 4 bits
        bytes = (width * height) >> 1;
        quadwords = (width * height) >> 5;
        break;
    default:
        sized = false;
        break;
    }
    if (sized)
    {
        oddBytes = bytes & 0xF;
        blocks = quadwords & ~7;
        rest = quadwords & 7;
        if (oddBytes == 0)
            paddedHeight = height;
        else
        {
            switch (psm)
            {
            case 0x00: case 0x30:
                paddedHeight = (height + 3) & 0x1FFC;
                paddedQuadwords = (width * paddedHeight) >> 2;
                break;
            case 0x01: case 0x31:
                paddedHeight = (height + 15) & 0x1FF0;
                paddedQuadwords = (width * paddedHeight * 3) >> 4;
                break;
            case 0x02: case 0x0A: case 0x32: case 0x3A:
                paddedHeight = (height + 7) & ~7;
                paddedQuadwords = (width * paddedHeight) >> 3;
                break;
            case 0x13: case 0x1B:
                paddedHeight = (height + 7) & ~7;
                paddedQuadwords = (width * paddedHeight) >> 4;
                break;
            default:
                paddedHeight = (height + 7) & ~7;
                paddedQuadwords = (width * paddedHeight) >> 5;
                break;
            }
            padding = paddedQuadwords - blocks - rest - 1;
        }
    }
    setReg64(ctx, 22, sext(static_cast<uint32_t>(padding)));
    setReg64(ctx, 21, reg64(ctx, 5));
    setReg64(ctx, 20, reg64(ctx, 4));
    setReg64(ctx, 19, sext(static_cast<uint32_t>(oddBytes)));
    setReg64(ctx, 18, sext(static_cast<uint32_t>(blocks)));
    setReg64(ctx, 17, sext(static_cast<uint32_t>(rest)));
    if (oddBytes != 0) // the padded height into TRXREG, through the uncached view
        g.st64((packet + 0x40u) | 0x20000000u,
               (trxreg & 0xFFFu) | (static_cast<uint64_t>(static_cast<uint32_t>(paddedHeight)) << 32));

    uint32_t polls = 0; // s0, one budget for every wait
    auto outOfTime = [&]() { pollStopAnyDepth(rdram, ctx, runtime); /* port 5534 */ return polls++ > 0x1000000u; }; // port 5510: + a safe point
    auto stopped = [&](uint32_t message) {
        setReg64(ctx, 16, polls);
        call(rdram, ctx, runtime, 0x323AF0u, {message});
        return finish(~0ull);
    };
    auto resetGs = [&](uint32_t message) {
        setReg64(ctx, 16, polls);
        call(rdram, ctx, runtime, 0x323AF0u, {message});
        g.st64(kCsr, 0x100);
        g.st64(kBusDir, 0);
        g.st32(kGifCtrl, 1);
        g.st32(kVif1Fbrst, 1);
        return finish(~0ull);
    };

    // 2. send the packet
    uint64_t v0 = kVif1Chcr;
    if (g.ld32(kVif1Chcr) & 0x100u)
    {
        do
        {
            if (outOfTime())
                return stopped(0x6AD1F0u);
        } while (g.ld32(kVif1Chcr) & 0x100u);
        v0 = polls;
    }
    setReg64(ctx, 16, polls);
    setReg64(ctx, 2, v0); // GsGetIMR / GsPutIMR are syscall stubs: in the kit v0 stays what the game had there
    call(rdram, ctx, runtime, 0x321640u);
    const uint64_t imr = reg64(ctx, 2);
    call(rdram, ctx, runtime, 0x321660u, {static_cast<uint32_t>(imr) | 0x200u});
    const uint64_t oldImr = reg64(ctx, 2);
    g.st64(kCsr, 2);
    g.st32(kVif1Qwc, 7);
    g.st32(kVif1Madr, dmaAddress(packet));
    g.st32(kVif1Chcr, 0x101);
    if (g.ld32(kVif1Chcr) & 0x100u)
    {
        do
        {
            if (outOfTime())
                return stopped(0x6AD1F0u);
        } while (g.ld32(kVif1Chcr) & 0x100u);
    }
    if ((g.ld64(kCsr) & 2u) == 0)
    {
        do
        {
            if (outOfTime())
            {
                setReg64(ctx, 16, polls);
                call(rdram, ctx, runtime, 0x323AF0u, {0x6AD228u});
                st128(kVif1Fifo, ld128(kEndPacket));
                return finish(~0ull);
            }
        } while ((g.ld64(kCsr) & 2u) == 0);
    }

    // 3. read back
    g.st32(kVif1Stat, 0x800000u);
    g.st64(kBusDir, 1);
    if (blocks != 0)
    {
        g.st32(kVif1Qwc, static_cast<uint32_t>(blocks));
        g.st32(kVif1Madr, dmaAddress(dest));
        g.st32(kVif1Chcr, 0x100);
        if (g.ld32(kVif1Chcr) & 0x100u)
        {
            do
            {
                if (outOfTime())
                    return resetGs(0x6AD258u);
            } while (g.ld32(kVif1Chcr) & 0x100u);
        }
    }
    auto waitFifo = [&]() {
        if (g.ld32(kVif1Stat) & 0x1F000000u)
            return true;
        do
        {
            if (outOfTime())
                return false;
        } while ((g.ld32(kVif1Stat) & 0x1F000000u) == 0);
        return true;
    };
    for (int32_t i = 0; i < rest; ++i)
    {
        if (!waitFifo())
            return resetGs(0x6AD298u);
        st128(dest + static_cast<uint32_t>(blocks + i) * 16u, ld128(kVif1Fifo));
    }
    if (oddBytes != 0)
    {
        if (!waitFifo())
            return resetGs(0x6AD298u);
        const uint32_t odd = frame.at(0);
        st128(odd, ld128(kVif1Fifo));
        const uint32_t to = dest + static_cast<uint32_t>(blocks + rest) * 16u;
        for (int32_t i = 0; i < oddBytes; ++i)
            g.st8(to + i, g.ld8(odd + i));
        for (int32_t i = 0; i < padding; ++i)
        {
            if (!waitFifo())
                return resetGs(0x6AD298u);
            st128(odd, ld128(kVif1Fifo));
        }
    }

    // 4. done
    g.st32(kVif1Stat, 0);
    g.st64(kBusDir, 0);
    setReg64(ctx, 16, polls);
    call(rdram, ctx, runtime, 0x321660u, {static_cast<uint32_t>(oldImr)});
    g.st64(kCsr, 2);
    st128(kVif1Fifo, ld128(kEndPacket));
    return finish(0);
}

// ===== 0x2958A8 GsSetDefDrawEnv (was 002958a8_GsSetDefDrawEnv.cpp) =====
// 0x2958A8 GsSetDefDrawEnv(env, psm, width, height, ztest, zpsm) (GS library, sceGsSetDefDrawEnv; the shorts are
// sign-extended): fills the 8 register / address pairs of a draw environment: FRAME_1 (0x4D: buffer width / 64,
// psm), ZBUF_1 (0x4F: the z buffer's block from 0x295AE8(psm, width, height), zpsm, ZMSK when ztest is 0),
// XYOFFSET_1 (0x19: the centre of the 4096 space minus half the size, in 1/16 pixels), SCISSOR_1 (0x41: 0..w-1,
// 0..h-1), PRMODECONT (0x1A, bit 0 set), COLCLAMP (0x46, bit 0 set), DTHE (0x45: bit 0 = psm bit 1) and TEST_1 (0x48:
// ZTE with the given ztest, or always-pass when 0). Returns 8 (the number of pairs).
#include "ps2x_decomp.h"
namespace fn_002958a8 {
PS2X_DECOMP(0x2958A8, GsSetDefDrawEnv, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint32_t env = arg(ctx, 0);
    const int32_t psm = static_cast<int16_t>(arg(ctx, 1)), width = static_cast<int16_t>(arg(ctx, 2));
    const int32_t height = static_cast<int16_t>(arg(ctx, 3)), ztest = static_cast<int16_t>(arg(ctx, 4));
    const int32_t zpsm = static_cast<int16_t>(arg(ctx, 5));
    auto sext16 = [](int64_t v) { return static_cast<int64_t>(static_cast<int16_t>(v)); };
    g.st64(env + 8u, 0x4D);
    g.st64(env, (static_cast<uint64_t>((width >> 6) & 0x3F) << 16) | (static_cast<uint64_t>(psm & 0xF) << 24));
    g.st64(env + 0x18u, 0x4F);
    setReg(ctx, 7, arg(ctx, 3) << 16); // the game's shifted copies stay in a3 / t0 / t1
    setReg(ctx, 8, arg(ctx, 4) << 16);
    setReg(ctx, 9, arg(ctx, 5) << 16);
    const uint32_t block = call(rdram, ctx, runtime, 0x295AE8u,
                                {static_cast<uint32_t>(psm), static_cast<uint32_t>(width), static_cast<uint32_t>(height)});
    uint64_t zbuf = static_cast<uint64_t>(sext16(static_cast<int32_t>(block))) | (static_cast<uint64_t>(zpsm & 0xF) << 24);
    if (ztest == 0)
        zbuf |= 1ull << 32;
    g.st64(env + 0x10u, zbuf);
    const int64_t halfH = sext16(height >> 1), halfW = sext16(width >> 1);
    const uint64_t prmodecont = g.ld64(env + 0x40u), colclamp = g.ld64(env + 0x50u);
    g.st64(env + 0x28u, 0x19);
    g.st64(env + 0x20u, (static_cast<uint64_t>(0x800 - halfW) << 4) | (static_cast<uint64_t>(0x800 - halfH) << 36));
    g.st64(env + 0x38u, 0x41);
    g.st64(env + 0x30u, (static_cast<uint64_t>(static_cast<int64_t>(width - 1)) << 16) |
                            (static_cast<uint64_t>(static_cast<int64_t>(height - 1)) << 48));
    g.st64(env + 0x48u, 0x1A);
    g.st64(env + 0x40u, prmodecont | 1u);
    g.st64(env + 0x58u, 0x46);
    g.st64(env + 0x50u, colclamp | 1u);
    g.st64(env + 0x68u, 0x45);
    const uint64_t dthe = g.ld64(env + 0x60u);
    g.st64(env + 0x60u, (psm & 2) ? (dthe | 1u) : (dthe & ~1ull));
    g.st64(env + 0x78u, 0x48);
    g.st64(env + 0x70u, ztest != 0 ? ((static_cast<uint64_t>(ztest & 3) << 17) | 0x10000u) : 0x30000u);
    return ret(ctx, 8);
}
} // namespace fn_002958a8

// ===== 0x295A88 UpdateVoiceBank (was 00295a88_UpdateVoiceBank.cpp) =====
// 0x295A88 UpdateVoiceBank(state, bank): b = bank & 1; 0x294A80(state + b * 0x28), then 0x295BB0(state + 0x1C0) for
// bank 1 or 0x295BB0(state + 0x50) for bank 0. Returns what that returns.
#include "ps2x_decomp.h"
namespace fn_00295a88 {
PS2X_DECOMP(0x295A88, UpdateVoiceBank, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t state = arg(ctx, 0);
    const uint32_t bank = arg(ctx, 1) & 1u;
    setReg(ctx, 2, bank * 0x28u); // mult
    call(rdram, ctx, runtime, 0x294A80u, {state + bank * 0x28u});
    call(rdram, ctx, runtime, 0x295BB0u, {state + (bank != 0 ? 0x1C0u : 0x50u)});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00295a88

// ===== 0x295AE8 GsBufferBlocks (was 00295ae8_GsBufferBlocks.cpp) =====
// 0x295AE8 GsBufferBlocks(flags, width, height) (all three 16-bit): the size of a width x height buffer in GS
// blocks: width in 64-pixel pages times height in pages (64 lines with flag 2, else 32), doubled unless the current
// GS mode (0x2945E0's first word pair, 48 bits) is 1; returned as a 16-bit number.
#include "ps2x_decomp.h"
namespace fn_00295ae8 {
PS2X_DECOMP(0x295AE8, GsBufferBlocks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const int32_t flags = static_cast<int16_t>(arg(ctx, 0));
    const int32_t width = static_cast<int16_t>(arg(ctx, 1));
    const int32_t height = static_cast<int16_t>(arg(ctx, 2));
    setReg(ctx, 6, static_cast<uint32_t>(height) << 16); // the game's a2 at the call
    const uint32_t mode = call(rdram, ctx, runtime, 0x2945E0u);
    const int32_t pagesWide = (width + 63) / 64;
    const int32_t pagesHigh = (flags & 2) ? (height + 63) / 64 : (height + 31) / 32;
    const uint32_t blocks = static_cast<uint32_t>(pagesWide * pagesHigh);
    const bool single = (g.ld64(mode) & 0x0000FFFF0000FFFFull) == 1;
    return ret(ctx, static_cast<uint32_t>(static_cast<int16_t>(single ? blocks : blocks << 1)));
}
} // namespace fn_00295ae8

// ===== 0x295BB0 DmaSendGifPacket295BB0 (was 00295bb0_DmaSendGifPacket295BB0.cpp) =====
// 0x295BB0 DmaSendGifPacket295BB0(packet): sends a GS packet on DMA channel 2 (GIF) in normal mode. Waits for the
// channel to finish (0x1000000 polls; then prints the message at 0x6AD3C0 and returns -1), QWC = the first tag's
// count (packet's first doubleword & 0x7FFF) + 1, MADR = the packet (scratchpad addresses 0x7xxxxxxx get the SPR
// bit 0x80000000), CHCR = 0x101 (start, from memory). Returns 0.
#include "ps2x_decomp.h"

namespace ps2x_decomp
{
    // port 5534 (ps2x_decomp.cpp): pollStop that also works inside an interrupt handler
    void pollStopAnyDepth(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt);
}

PS2X_DECOMP(0x295BB0, DmaSendGifPacket295BB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t kChcr = 0x1000A000u, kMadr = 0x1000A010u, kQwc = 0x1000A020u;
    const uint32_t packet = arg(ctx, 0);
    if (g.ld32(kChcr) & 0x100u)
    {
        uint32_t count = 0;
        do
        {
            const bool out = count > 0x1000000u;
            count++;
            if (out)
            {
                setReg64(ctx, 5, 0x1000000u);
                setReg64(ctx, 6, reg64(ctx, 4));
                call(rdram, ctx, runtime, 0x323AF0u, {0x6AD3C0u});
                return finish(0xFFFFFFFFFFFFFFFFull);
            }
            pollStopAnyDepth(rdram, ctx, runtime); // port 5534: the clock and the DMA end go on meanwhile
        } while (g.ld32(kChcr) & 0x100u);
    }
    g.st32(kQwc, static_cast<uint32_t>(g.ld64(packet) & 0x7FFFu) + 1u);
    if ((packet & 0x70000000u) == 0x70000000u)
        g.st32(kMadr, (packet & 0x0FFFFFFFu) | 0x80000000u);
    else
        g.st32(kMadr, packet & 0x0FFFFFFFu);
    g.st32(kChcr, 0x101u);
    return finish(0);
}

// ===== 0x295CA0 CreateCdSemaphores (was 00295ca0_CreateCdSemaphores.cpp) =====
// 0x295CA0 CreateCdSemaphores(): unless all three command semaphores exist already (0x67E7E8 / 0x67E7EC / 0x67E7F0
// not -1; then returns the third), creates them (CreateSema 0x321320, count 1 of 1: "SceCdNcmdSema",
// "SceCdScmdSema", "SceCdRcmdSema") and the callback one (0x67E7E0, "SceCdCallbackSema", starting at 0), clears
// 0x67E7F4 and returns 0x680000 (the game's leftover v0).
#include "ps2x_decomp.h"
namespace fn_00295ca0 {
PS2X_DECOMP(0x295CA0, CreateCdSemaphores, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: the semaphore settings are at its +0
    constexpr uint32_t kNcmd = 0x67E7E8u, kScmd = 0x67E7ECu, kRcmd = 0x67E7F0u, kCallback = 0x67E7E0u;
    if (g.ld32(kNcmd) != 0xFFFFFFFFu && g.ld32(kScmd) != 0xFFFFFFFFu && g.ld32(kRcmd) != 0xFFFFFFFFu)
        return ret(ctx, g.ld32(kRcmd));
    const uint32_t settings = stackFrame.at(0); // ee_sema_t: +4 max count, +8 initial count, +0x14 option (a name)
    g.st32(settings + 4u, 1);
    g.st32(settings + 0x14u, 0x6AD430u);
    g.st32(settings + 8u, 1);
    g.st32(kNcmd, call(rdram, ctx, runtime, 0x321320u, {settings}));
    g.st32(settings + 0x14u, 0x6AD440u);
    g.st32(kScmd, call(rdram, ctx, runtime, 0x321320u, {settings}));
    g.st32(settings + 0x14u, 0x6AD450u);
    g.st32(kRcmd, call(rdram, ctx, runtime, 0x321320u, {settings}));
    g.st32(settings + 0x14u, 0x6AD460u);
    g.st32(settings + 8u, 0);
    g.st32(kCallback, call(rdram, ctx, runtime, 0x321320u, {settings}));
    g.st32(0x67E7F4u, 0);
    return ret(ctx, 0x680000u);
}
} // namespace fn_00295ca0

// ===== 0x295D88 ShutdownSoundRpc (was 00295d88_ShutdownSoundRpc.cpp) =====
// 0x295D88 ShutdownSoundRpc(): when the sound RPC is running (0x67E7D4), marks it stopped (0x67E820 = -1) and signals
// its semaphore (0x321340(*0x67E7E0)); deletes the four semaphores (0x321330: *0x67E7E8, *0x67E7EC, *0x67E7F0,
// *0x67E7E0), then with interrupts off (0x326E90) removes interrupt handler 0x80000012 (0x323F90) and turns them back
// on (0x326EE0) when they were on. Returns the last call's result.
#include "ps2x_decomp.h"
namespace fn_00295d88 {
PS2X_DECOMP(0x295D88, ShutdownSoundRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    if (g.ld32(0x67E7D4u) != 0)
    {
        g.st32(0x67E820u, 0xFFFFFFFFu);
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(0x67E7E0u)});
    }
    call(rdram, ctx, runtime, 0x321330u, {g.ld32(0x67E7E8u)});
    call(rdram, ctx, runtime, 0x321330u, {g.ld32(0x67E7ECu)});
    call(rdram, ctx, runtime, 0x321330u, {g.ld32(0x67E7F0u)});
    call(rdram, ctx, runtime, 0x321330u, {g.ld32(0x67E7E0u)});
    const uint32_t wasOn = call(rdram, ctx, runtime, 0x326E90u);
    call(rdram, ctx, runtime, 0x323F90u, {0x80000012u});
    if (wasOn != 0)
        call(rdram, ctx, runtime, 0x326EE0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00295d88

// ===== 0x295E28 RunPendingCallback7948 (was 00295e28_RunPendingCallback7948.cpp) =====
// 0x295E28 RunPendingCallback7948(): when a callback is set at 0x707948 and the busy word at 0x67E7E4 is 0, calls it
// with the argument at 0x707950 and the callback's own gp (0x70794C) in gp; gp is put back afterwards.
#include "ps2x_decomp.h"
namespace fn_00295e28 {
PS2X_DECOMP(0x295E28, RunPendingCallback7948, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t fn = g.ld32(0x707948u);
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 5, fn);
    if (fn == 0)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t busy = g.ld32(0x67E7E4u);
    setReg(ctx, 2, 0x680000u);
    setReg(ctx, 3, busy);
    if (busy != 0)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint64_t savedGp = reg64(ctx, 28);
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 28, g.ld32(0x70794Cu));
    setReg(ctx, 3, 0x700000u);
    setReg(ctx, 4, g.ld32(0x707950u));
    call(rdram, ctx, runtime, fn);
    setReg64(ctx, 28, savedGp);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00295e28

// ===== 0x295E80 InstallHandler12 (was 00295e80_InstallHandler12.cpp) =====
// 0x295E80 InstallHandler12(): with the word at 0x67E7E4 = 1 meanwhile: interrupts off (0x326E90), handle 0x80000012 =
// {0x295E28, 0} (0x323F18 SetHandleEntry), interrupts back on (0x326EE0) if they were on. Then 0x67E7E4 = 0 and
// 0x67E808 = 1. Returns 1.
#include "ps2x_decomp.h"
namespace fn_00295e80 {
PS2X_DECOMP(0x295E80, InstallHandler12, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x67E7E4u, 1);
    const uint32_t wasOn = call(rdram, ctx, runtime, 0x326E90u);
    call(rdram, ctx, runtime, 0x323F18u, {0x80000012u, 0x295E28u, 0});
    if (wasOn != 0)
        call(rdram, ctx, runtime, 0x326EE0u);
    g.st32(0x67E7E4u, 0);
    g.st32(0x67E808u, 1);
    ret(ctx, 1);
}
} // namespace fn_00295e80

// ===== 0x295EF8 GsRpcOpen295EF8 (was 00295ef8_GsRpcOpen295EF8.cpp) =====
// 0x295EF8 GsRpcOpen295EF8(info, name, flags): asks the GS library's IOP module to open name (function 0 on the
// client at 0x707B40) and returns its answer. Makes the semaphores (0x295CA0) and polls the lock (0x321370 on
// 0x67E7E8): not given -> returns 0. Notes the caller (0x67E7DC = 1); a call still pending (0x296370(1)) releases the
// lock (0x321340) and returns 0. Then sceSifInitRpc (0x324390); unless bound (0x67E80C >= 0) binds the client to
// server 0x80000597 (0x3249D8), retried after a busy-wait of 0x100000 loops while it fails (printing 0x6AD478 at
// debug level (0x67E7D0) > 0) or gives no server (+0x24); then 0x67E80C = 0.
// The 0x12C-byte send block at 0x7079C0 gets the name at +0x24 (at most 0x100 bytes; ended at +0x123 when it does not
// fit), the block's own address at +0x124 and flags at +0x128; it is written back (0x3242E0) and sent with
// sceSifCallRpc (0x324BB8), the 4-byte answer going to 0x707B00. A failed call releases the lock and returns 0.
// Otherwise the first 0x24 bytes of the block (read uncached; the module fills them in) are copied to info, printed at
// debug level > 0 (0x6AD4B0 info + 8, 0x6AD4C0 word +4, 0x6AD4D0 word +0), the lock is released, and the answer
// (read uncached) returned.
#include "ps2x_decomp.h"
namespace fn_00295ef8 {
PS2X_DECOMP(0x295EF8, GsRpcOpen295EF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xC0); // the game's stack frame: the RPC's end-callback argument is at its +0
    constexpr uint32_t kDebug = 0x67E7D0u, kCaller = 0x67E7DCu, kLockSema = 0x67E7E8u, kBound = 0x67E80Cu;
    constexpr uint32_t kClient = 0x707B40u, kSend = 0x7079C0u, kAnswer = 0x707B00u, kUncached = 0x20000000u;
    const uint32_t info = arg(ctx, 0), name = arg(ctx, 1), flags = arg(ctx, 2);
    auto debugOn = [&] { return static_cast<int32_t>(g.ld32(kDebug)) > 0; };
    auto busyWait = [&] {
        for (volatile int32_t n = 0x100000; n != -1; --n)
        {
        }
        setReg64(ctx, 2, 0xFFFFFFFFFFFFFFFFull); // the count, down to -1
        setReg64(ctx, 3, 0xFFFFFFFFFFFFFFFFull);
    };
    auto release = [&] { call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLockSema)}); };

    call(rdram, ctx, runtime, 0x295CA0u);
    call(rdram, ctx, runtime, 0x321370u, {g.ld32(kLockSema)});
    if (sext(g.ld32(kLockSema)) != reg64(ctx, 2))
        return ret(ctx, 0);
    g.st32(kCaller, 1);
    call(rdram, ctx, runtime, 0x296370u, {1u});
    if (reg64(ctx, 2) != 0)
    {
        release();
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x324390u, {0u});
    if (static_cast<int32_t>(g.ld32(kBound)) < 0)
    {
        for (;;)
        {
            call(rdram, ctx, runtime, 0x3249D8u, {kClient, 0x80000597u, 0u});
            if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
            {
                if (g.ld32(kClient + 0x24u) != 0)
                    break;
            }
            else if (debugOn())
                call(rdram, ctx, runtime, 0x323AF0u, {0x6AD478u});
            busyWait();
        }
        g.st32(kBound, 0);
    }

    // the name, as the module wants it
    const uint32_t nameAt = kSend + 0x24u;
    uint32_t length = 0;
    g.st8(nameAt, g.ld8(name));
    if (g.ld8(name) != 0)
    {
        setReg(ctx, 6, nameAt); // the copy loop's base register, still set at the printf
        for (length = 1; length < 0x100u; ++length)
        {
            const uint8_t c = g.ld8(name + length);
            g.st8(nameAt + length, c);
            if (c == 0)
                break;
        }
    }
    if (length == 0x100u)
        g.st8(kSend + 0x123u, 0);
    if (debugOn())
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD498u, nameAt});
    g.st32(kSend + 0x128u, flags);
    g.st32(kSend + 0x124u, kSend);
    call(rdram, ctx, runtime, 0x3242E0u, {kSend, 0x12Cu});
    g.st32(stackFrame.at(0), 0);
    call(rdram, ctx, runtime, 0x324BB8u, {kClient, 0u, 0u, kSend, 0x12Cu, kAnswer, 4u, 0u});
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        release();
        return ret(ctx, 0);
    }

    // the module's reply in the first 0x24 bytes
    for (uint32_t i = 0; i < 0x24u; ++i)
        g.st8(info + i, g.ld8((kSend | kUncached) + i));
    setReg64(ctx, 5, g.ld64((kSend | kUncached) + 0x10u)); // the copy's registers, still set at the calls below
    setReg64(ctx, 6, g.ld64((kSend | kUncached) + 0x18u));
    if (debugOn())
    {
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD4B0u, info + 8u});
        if (debugOn())
        {
            call(rdram, ctx, runtime, 0x323AF0u, {0x6AD4C0u, g.ld32(info + 4u)});
            if (debugOn())
                call(rdram, ctx, runtime, 0x323AF0u, {0x6AD4D0u, g.ld32(info)});
        }
    }
    const uint32_t answer = g.ld32(kAnswer | kUncached);
    release();
    return ret(ctx, answer);
}
} // namespace fn_00295ef8

// ===== 0x2961F8 Call295EF8NoFlags (was 002961f8_Call295EF8NoFlags.cpp) =====
// 0x2961F8 Call295EF8NoFlags(a, b): 0x295EF8(a, b, 0) and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_002961f8 {
PS2X_DECOMP(0x2961F8, Call295EF8NoFlags, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg64(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x295EF8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002961f8

// ===== 0x296218 GsRpcBegin296218 (was 00296218_GsRpcBegin296218.cpp) =====
// 0x296218 GsRpcBegin296218(caller): starts an RPC to the GS library's IOP module. Makes the semaphores
// (0x295CA0), polls the lock semaphore (0x321370 on 0x67E7E8); when that does not give the semaphore back, prints
// "busy" (0x6AD4E8, with caller and the last caller at 0x67E7DC) if the debug level (0x67E7D0) is above 0 and
// returns 0. Otherwise the caller is noted (0x67E7DC); a call still pending (0x296370(1)) releases the lock again
// (0x321340) and returns 0. Then sceSifInitRpc (0x324390), and unless the client is bound already (0x67E7FC >= 0)
// binds it (0x3249D8: the client at 0x67F990 to server 0x80000595), retrying after a busy-wait of 0x100000 loops
// while the bind fails (printing 0x6AD510 at debug level > 0) or gives no server (+0x24); then 0x67E7FC = 0.
// Returns 1.
#include "ps2x_decomp.h"
namespace fn_00296218 {
PS2X_DECOMP(0x296218, GsRpcBegin296218, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const int kSave[3] = {16, 17, 18};
    static const uint32_t kAt[3] = {0x00, 0x10, 0x20};
    for (int i = 0; i < 3; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 3; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x30)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t kLockSema = 0x67E7E8u, kDebug = 0x67E7D0u, kCaller = 0x67E7DCu, kBound = 0x67E7FCu;
    const uint32_t kClient = 0x67F990u;
    const uint64_t caller = reg64(ctx, 4);
    setReg64(ctx, 17, caller);
    setReg64(ctx, 16, sext(0x680000u));
    call(rdram, ctx, runtime, 0x295CA0u, {});
    call(rdram, ctx, runtime, 0x321370u, {g.ld32(kLockSema)});
    if (sext(g.ld32(kLockSema)) != reg64(ctx, 2))
    {
        if (static_cast<int32_t>(g.ld32(kDebug)) > 0)
        {
            setReg64(ctx, 5, caller);
            setReg64(ctx, 6, sext(g.ld32(kCaller)));
            call(rdram, ctx, runtime, 0x323AF0u, {0x6AD4E8u});
        }
        return finish(0);
    }
    g.st32(kCaller, static_cast<uint32_t>(caller));
    call(rdram, ctx, runtime, 0x296370u, {1u});
    if (reg64(ctx, 2) != 0)
    {
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLockSema)});
        return finish(0);
    }
    setReg64(ctx, 18, sext(0x680000u));
    call(rdram, ctx, runtime, 0x324390u, {0u});
    if (static_cast<int32_t>(g.ld32(kBound)) >= 0)
        return finish(1);
    setReg64(ctx, 17, sext(0x680000u));
    setReg64(ctx, 16, sext(kClient));
    for (;;)
    {
        call(rdram, ctx, runtime, 0x3249D8u, {kClient, 0x80000595u, 0u});
        if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
        {
            if (g.ld32(kClient + 0x24u) != 0)
            {
                g.st32(kBound, 0);
                return finish(1);
            }
        }
        else if (static_cast<int32_t>(g.ld32(kDebug)) > 0)
            call(rdram, ctx, runtime, 0x323AF0u, {0x6AD510u});
        // the game's busy-wait: v0 counts 0xFFFFF down to -1
        setReg64(ctx, 2, 0xFFFFFFFFFFFFFFFFull);
        setReg64(ctx, 3, 0xFFFFFFFFFFFFFFFFull);
    }
}
} // namespace fn_00296218

// ===== 0x296370 GsRpcSync296370 (was 00296370_GsRpcSync296370.cpp) =====
// 0x296370 GsRpcSync296370(mode): the same for the RPC client at 0x67F990, which also has a pending flag at
// 0x67E7F4. mode != 0: 1 if the flag is set or the call is busy (0x324DB8), else 0. mode 0: prints the message at
// 0x6AD528 when the debug level (0x67E7D0) is above 0, then sleeps 4000 us (0x322160) while the flag is set or the
// call is busy; returns 0.
#include "ps2x_decomp.h"
namespace fn_00296370 {
PS2X_DECOMP(0x296370, GsRpcSync296370, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 17, ld<uint64_t>(rdram, frame.at(0x10)));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t kClient = 0x67F990u, kPending = 0x67E7F4u;
    if (arg(ctx, 0) != 0)
    {
        if (g.ld32(kPending) != 0)
            return finish(1);
        return finish(call(rdram, ctx, runtime, 0x324DB8u, {kClient}) != 0 ? 1u : 0u);
    }
    if (static_cast<int32_t>(g.ld32(0x67E7D0u)) > 0)
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD528u});
    setReg64(ctx, 17, sext(0x680000u));
    setReg64(ctx, 16, sext(0x680000u));
    for (;;)
    {
        if (g.ld32(kPending) == 0 && call(rdram, ctx, runtime, 0x324DB8u, {kClient}) == 0)
            return finish(0);
        call(rdram, ctx, runtime, 0x322160u, {0xFA0u});
    }
}
} // namespace fn_00296370

// ===== 0x296410 GsRpcSync296410 (was 00296410_GsRpcSync296410.cpp) =====
// 0x296410 GsRpcSync296410(mode): waits for / checks the RPC client at 0x680340. mode != 0: returns
// sceSifCheckStatRpc (0x324DB8) of it (1 busy). mode 0: prints the message at 0x6AD538 when the debug level (0x67E7D0)
// is above 0, then sleeps 4000 us (0x322160) while the call is busy; returns 0.
#include "ps2x_decomp.h"
namespace fn_00296410 {
PS2X_DECOMP(0x296410, GsRpcSync296410, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t kClient = 0x680340u;
    if (arg(ctx, 0) != 0)
    {
        call(rdram, ctx, runtime, 0x324DB8u, {kClient});
        return finish(reg64(ctx, 2));
    }
    if (static_cast<int32_t>(g.ld32(0x67E7D0u)) > 0)
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD538u});
    setReg64(ctx, 16, sext(0x680000u));
    while (call(rdram, ctx, runtime, 0x324DB8u, {kClient}) != 0)
        call(rdram, ctx, runtime, 0x322160u, {0xFA0u});
    return finish(0);
}
} // namespace fn_00296410

// ===== 0x296480 GsRpcBegin296480 (was 00296480_GsRpcBegin296480.cpp) =====
// 0x296480 GsRpcBegin296480(caller): 0x296218 for the GS library's second IOP client (0x680340). Makes the
// semaphores (0x295CA0), polls the lock semaphore (0x321370 on 0x67E7EC); when that does not give the semaphore back, prints
// "busy" (0x6AD548, with caller and the last caller at 0x67E7D8) if the debug level (0x67E7D0) is above 0 and
// returns 0. Otherwise the caller is noted (0x67E7D8); a call still pending (0x296410(1)) releases the lock again
// (0x321340) and returns 0. Then sceSifInitRpc (0x324390), and unless the client is bound already (0x67E814 >= 0)
// binds it (0x3249D8: the client at 0x680340 to server 0x80000593), retrying after a busy-wait of 0x100000 loops
// while the bind fails (printing 0x6AD570 at debug level > 0) or gives no server (+0x24); then 0x67E814 = 0.
// Returns 1.
#include "ps2x_decomp.h"
namespace fn_00296480 {
PS2X_DECOMP(0x296480, GsRpcBegin296480, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const int kSave[3] = {16, 17, 18};
    static const uint32_t kAt[3] = {0x00, 0x10, 0x20};
    for (int i = 0; i < 3; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 3; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x30)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t kLockSema = 0x67E7ECu, kDebug = 0x67E7D0u, kCaller = 0x67E7D8u, kBound = 0x67E814u;
    const uint32_t kClient = 0x680340u;
    const uint64_t caller = reg64(ctx, 4);
    setReg64(ctx, 17, caller);
    setReg64(ctx, 16, sext(0x680000u));
    call(rdram, ctx, runtime, 0x295CA0u, {});
    call(rdram, ctx, runtime, 0x321370u, {g.ld32(kLockSema)});
    if (sext(g.ld32(kLockSema)) != reg64(ctx, 2))
    {
        if (static_cast<int32_t>(g.ld32(kDebug)) > 0)
        {
            setReg64(ctx, 5, caller);
            setReg64(ctx, 6, sext(g.ld32(kCaller)));
            call(rdram, ctx, runtime, 0x323AF0u, {0x6AD548u});
        }
        return finish(0);
    }
    g.st32(kCaller, static_cast<uint32_t>(caller));
    call(rdram, ctx, runtime, 0x296410u, {1u});
    if (reg64(ctx, 2) != 0)
    {
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLockSema)});
        return finish(0);
    }
    setReg64(ctx, 18, sext(0x680000u));
    call(rdram, ctx, runtime, 0x324390u, {0u});
    if (static_cast<int32_t>(g.ld32(kBound)) >= 0)
        return finish(1);
    setReg64(ctx, 17, sext(0x680000u));
    setReg64(ctx, 16, sext(kClient));
    for (;;)
    {
        call(rdram, ctx, runtime, 0x3249D8u, {kClient, 0x80000593u, 0u});
        if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
        {
            if (g.ld32(kClient + 0x24u) != 0)
            {
                g.st32(kBound, 0);
                return finish(1);
            }
        }
        else if (static_cast<int32_t>(g.ld32(kDebug)) > 0)
            call(rdram, ctx, runtime, 0x323AF0u, {0x6AD570u});
        // the game's busy-wait: v0 counts 0xFFFFF down to -1
        setReg64(ctx, 2, 0xFFFFFFFFFFFFFFFFull);
        setReg64(ctx, 3, 0xFFFFFFFFFFFFFFFFull);
    }
}
} // namespace fn_00296480

// ===== 0x2965D8 GsRpcInit2965D8 (was 002965d8_GsRpcInit2965D8.cpp) =====
// 0x2965D8 GsRpcInit2965D8(mode): (re)starts the GS library's IOP side. Unless an RPC on the second client is still
// pending (0x296410(1): returns 0): sceSifInitRpc (0x324390); the RPC state is reset (0x67E7E4 busy = 1, the bound
// flags 0x67E7FC / 0x67E808..0x67E818 = -1, 0x67E7F8 = 0, the init count 0x67E81C + 1); binds the client at
// 0x707B68 to server 0x80000592 (0x3249D8; retried after a busy-wait of 0x100000 loops while it fails, printing
// 0x6AD588 at debug level > 0, or gives no server), then calls it (sceSifCallRpc 0x324BB8, function 0) with mode
// (0x707BC0, written back first by 0x3242E0) and a 16-byte answer at 0x67F9C0. A failed call: busy = 0, returns 0.
// The answer (read uncached) picks the result: +0xC 0xFF -> 1; 0xFE -> 1 and debug level 1; else 2 when the
// sizes at +4 or +8, / 256 (rounded toward zero), are below 2, else 1. Then busy = 0 and: mode 5 (a shutdown)
// prints 0x6AD5A8 at debug level > 0, deletes the semaphores (0x295D88: ids 0x67E7E8 / 0x67E7EC / 0x67E7E0 back to
// -1) and clears 0x67E804; modes 2-4 and 6+ make the semaphores (0x295CA0) and 0x295E80, 0x67E804 = 1; negative
// modes and 0 / 1 as well.
#include "ps2x_decomp.h"
namespace fn_002965d8 {
PS2X_DECOMP(0x2965D8, GsRpcInit2965D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    static const int kSave[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    static const uint32_t kAt[9] = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80, 0x90};
    for (int i = 0; i < 9; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0xA0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 9; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0xA0)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t sp = frame.at(0);
    const uint32_t kDebug = 0x67E7D0u, kBusy = 0x67E7E4u, kCount = 0x67E81Cu;
    const uint32_t kClient = 0x707B68u, kSend = 0x707BC0u, kAnswer = 0x67F9C0u;
    const uint64_t mode = reg64(ctx, 4);
    setReg64(ctx, 19, mode);
    call(rdram, ctx, runtime, 0x296410u, {1u});
    if (reg64(ctx, 2) != 0)
        return finish(0);
    setReg64(ctx, 21, sext(0x680000u));
    call(rdram, ctx, runtime, 0x324390u, {0u});
    g.st32(kBusy, 1);
    const uint32_t count = g.ld32(kCount) + 1u;
    for (uint32_t a : {0x67E808u, 0x67E80Cu, 0x67E7FCu, 0x67E814u, 0x67E810u})
        g.st32(a, 0xFFFFFFFFu);
    g.st32(0x67E7F8u, 0);
    g.st32(kCount, count);
    g.st32(0x67E818u, 0xFFFFFFFFu);
    setReg64(ctx, 20, sext(0x680000u));
    setReg64(ctx, 16, sext(0x700000u));
    setReg64(ctx, 17, sext(kClient));
    setReg64(ctx, 18, sext(kSend));
    setReg64(ctx, 30, sext(0x680000u));
    setReg64(ctx, 23, sext(0x680000u));
    setReg64(ctx, 22, sext(0x6B0000u));
    // what the game has in a3-t1 at the first bind
    setReg64(ctx, 7, sext(0x680000u));
    setReg64(ctx, 8, sext(0x680000u));
    setReg64(ctx, 9, sext(0x680000u));
    for (;;)
    {
        call(rdram, ctx, runtime, 0x3249D8u, {kClient, 0x80000592u, 0u});
        const uint64_t bound = reg64(ctx, 2);
        setReg64(ctx, 5, bound);
        if (static_cast<int64_t>(bound) >= 0)
        {
            setReg64(ctx, 4, sext(kSend));
            if (g.ld32(kClient + 0x24u) != 0)
                break;
        }
        else
        {
            setReg64(ctx, 6, sext(g.ld32(kCount)));
            if (static_cast<int32_t>(g.ld32(kDebug)) > 0)
                call(rdram, ctx, runtime, 0x323AF0u, {0x6AD588u});
        }
        setReg64(ctx, 2, 0xFFFFFFFFFFFFFFFFull); // the busy-wait's count, down to -1
        setReg64(ctx, 3, 0xFFFFFFFFFFFFFFFFull);
    }
    g.st32(kSend, static_cast<uint32_t>(mode));
    g.st32(0x67E818u, 0);
    call(rdram, ctx, runtime, 0x3242E0u, {kSend, 4u});
    setReg64(ctx, 16, sext(kAnswer));
    g.st32(sp, 0);
    setReg64(ctx, 10, 0x10u);
    setReg64(ctx, 11, 0);
    call(rdram, ctx, runtime, 0x324BB8u, {kClient, 0u, 0u, kSend, 4u, kAnswer});
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        g.st32(kBusy, 0);
        return finish(0);
    }
    const uint32_t kUncached = 0x20000000u;
    const uint32_t status = g.ld32((kAnswer + 0xCu) | kUncached);
    const int32_t size1 = static_cast<int32_t>(g.ld32((kAnswer + 4u) | kUncached));
    const int32_t size2 = static_cast<int32_t>(g.ld32((kAnswer + 8u) | kUncached));
    uint32_t result = 1;
    uint64_t leftA2 = status;
    if (status == 0xFFu)
        ;
    else if (leftA2 = 0xFFFFFFFFFFFFFFFFull, status == 0xFEu)
        g.st32(kDebug, 1);
    else if (size1 / 256 < 2 || size2 / 256 < 2)
        result = 2;
    g.st32(kBusy, 0);
    setReg64(ctx, 16, result);
    // what the game leaves in a0-a2: the answer words it read
    setReg64(ctx, 4, sext(static_cast<uint32_t>(size2)));
    setReg64(ctx, 5, sext(static_cast<uint32_t>(size1)));
    setReg64(ctx, 6, leftA2);
    if (static_cast<int64_t>(mode) == 5)
    {
        setReg64(ctx, 4, sext(0x6B0000u));
        if (static_cast<int32_t>(g.ld32(kDebug)) > 0)
            call(rdram, ctx, runtime, 0x323AF0u, {0x6AD5A8u});
        call(rdram, ctx, runtime, 0x295D88u);
        g.st32(0x67E7E8u, 0xFFFFFFFFu);
        g.st32(0x67E7ECu, 0xFFFFFFFFu);
        g.st32(0x67E7E0u, 0xFFFFFFFFu);
        g.st32(0x67E804u, 0);
    }
    else
    {
        call(rdram, ctx, runtime, 0x295CA0u);
        call(rdram, ctx, runtime, 0x295E80u);
        g.st32(0x67E804u, 1);
    }
    return finish(result);
}
} // namespace fn_002965d8

// ===== 0x2968C0 GsRpcCommand2968C0 (was 002968c0_GsRpcCommand2968C0.cpp) =====
// 0x2968C0 GsRpcCommand2968C0(command): sends one command word to the GS library's IOP module and returns its
// answer. Prints 0x6AD5B8 at debug level (0x67E7D0) > 0; sets 0x67E800 = 1 with interrupts off (0x326E90 /
// 0x326EE0). Makes the semaphores (0x295CA0) and polls the lock (0x321370 on 0x67E7EC): not given -> returns 6.
// An RPC still pending on the second client (0x296410(1)) releases the lock (0x321340) and returns -1 for command
// 8, else 6. Then sceSifInitRpc (0x324390); unless bound (0x67E810 >= 0) binds the client at 0x707B90 to server
// 0x8000059A (0x3249D8; retried after a busy-wait of 0x100000 loops while it fails, printing 0x6AD5D0 at debug
// level > 0, or gives no server; then 0x67E810 = 0). The command goes to 0x707BD0 (written back, 0x3242E0) and
// sceSifCallRpc (0x324BB8, function 0) gets a 4-byte answer at 0x67F9C0: a failed call releases the lock and returns
// -1 for command 8, else 6; otherwise prints 0x6AD5F0 at debug level > 0, releases the lock and returns the answer
// (read uncached).
#include "ps2x_decomp.h"
namespace fn_002968c0 {
PS2X_DECOMP(0x2968C0, GsRpcCommand2968C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    static const int kSave[8] = {16, 17, 18, 19, 20, 21, 22, 23};
    static const uint32_t kAt[8] = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80};
    for (int i = 0; i < 8; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x90), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 8; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x90)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t sp = frame.at(0);
    const uint32_t kDebug = 0x67E7D0u, kLockSema = 0x67E7ECu, kBound = 0x67E810u;
    const uint32_t kClient = 0x707B90u, kSend = 0x707BD0u, kAnswer = 0x67F9C0u;
    const uint64_t command = reg64(ctx, 4);
    setReg64(ctx, 18, command);
    setReg64(ctx, 22, sext(0x680000u));
    auto debugOn = [&] { return static_cast<int32_t>(g.ld32(kDebug)) > 0; };
    if (debugOn())
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD5B8u});
    call(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn = reg64(ctx, 2);
    g.st32(0x67E800u, 1);
    setReg64(ctx, 4, sext(0x680000u));
    setReg64(ctx, 3, 1);
    if (wasOn != 0)
        call(rdram, ctx, runtime, 0x326EE0u);
    setReg64(ctx, 19, sext(0x680000u));
    call(rdram, ctx, runtime, 0x295CA0u);
    call(rdram, ctx, runtime, 0x321370u, {g.ld32(kLockSema)});
    if (sext(g.ld32(kLockSema)) != reg64(ctx, 2))
        return finish(6);
    auto failed = [&]() {
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLockSema)});
        return finish((command ^ 8u) == 0 ? 0xFFFFFFFFFFFFFFFFull : 6u);
    };
    call(rdram, ctx, runtime, 0x296410u, {1u});
    if (reg64(ctx, 2) != 0)
        return failed();
    setReg64(ctx, 17, sext(0x680000u));
    call(rdram, ctx, runtime, 0x324390u, {0u});
    setReg64(ctx, 21, sext(0x700000u));
    setReg64(ctx, 20, sext(0x700000u));
    setReg64(ctx, 23, sext(0x680000u));
    if (static_cast<int32_t>(g.ld32(kBound)) < 0)
    {
        setReg64(ctx, 16, sext(kClient));
        for (;;)
        {
            call(rdram, ctx, runtime, 0x3249D8u, {kClient, 0x8000059Au, 0u});
            if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
            {
                if (g.ld32(kClient + 0x24u) != 0)
                    break;
            }
            else if (debugOn())
                call(rdram, ctx, runtime, 0x323AF0u, {0x6AD5D0u});
            setReg64(ctx, 2, 0xFFFFFFFFFFFFFFFFull); // the busy-wait's count, down to -1
            setReg64(ctx, 3, 0xFFFFFFFFFFFFFFFFull);
        }
        g.st32(kBound, 0);
    }
    setReg64(ctx, 16, sext(kSend));
    g.st32(kSend, static_cast<uint32_t>(command));
    call(rdram, ctx, runtime, 0x3242E0u, {kSend, 4u});
    setReg64(ctx, 17, sext(kAnswer));
    g.st32(sp, 0);
    setReg64(ctx, 10, 4u);
    setReg64(ctx, 11, 0);
    call(rdram, ctx, runtime, 0x324BB8u, {kClient, 0u, 0u, kSend, 4u, kAnswer});
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
        return failed();
    if (debugOn())
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD5F0u});
    const uint32_t answer = g.ld32(kAnswer | 0x20000000u);
    setReg64(ctx, 16, sext(answer));
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLockSema)});
    return finish(sext(answer));
}
} // namespace fn_002968c0

// ===== 0x296AD8 GsRpcCommandRetry296AD8 (was 00296ad8_GsRpcCommandRetry296AD8.cpp) =====
// 0x296AD8 GsRpcCommandRetry296AD8(command): 0x2968C0's command send through a second lock (0x67E7F0) and server
// 0x8000059C, with a bounded bind. Prints 0x6AD608 at debug level (0x67E7D0) > 0; makes the semaphores (0x295CA0)
// and polls the lock (0x321370): not given -> -1 for command 8, else 6. sceSifInitRpc (0x324390); unless bound
// (0x67E810 >= 0) binds the client at 0x707B90 (0x3249D8; a failed bind prints 0x6AD5D0 at debug level > 0 and
// retries after a busy-wait of 0x100000 loops; a bind with no server (+0x24) retries the same way up to 17 times,
// then the lock is released (0x321340) and the command goes through 0x2968C0 instead, whose result is returned);
// then 0x67E810 = 0. Clears 0x67E800 with interrupts off (0x326E90 / 0x326EE0). The command goes to 0x707BD0
// (written back, 0x3242E0) and sceSifCallRpc (0x324BB8, function 0) gets a 4-byte answer at 0x680240: a failed
// call releases the lock and returns -1 for command 8, else 6; otherwise prints 0x6AD5F0 at debug level > 0,
// releases the lock and returns the answer (read uncached).
#include "ps2x_decomp.h"
namespace fn_00296ad8 {
PS2X_DECOMP(0x296AD8, GsRpcCommandRetry296AD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    static const int kSave[7] = {16, 17, 18, 19, 20, 21, 22};
    static const uint32_t kAt[7] = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70};
    for (int i = 0; i < 7; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x80), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 7; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x80)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t sp = frame.at(0);
    const uint32_t kDebug = 0x67E7D0u, kLockSema = 0x67E7F0u, kBound = 0x67E810u;
    const uint32_t kClient = 0x707B90u, kSend = 0x707BD0u, kAnswer = 0x680240u;
    const uint64_t command = reg64(ctx, 4);
    const uint64_t failResult = (command ^ 8u) == 0 ? 0xFFFFFFFFFFFFFFFFull : 6u;
    setReg64(ctx, 18, command);
    setReg64(ctx, 22, sext(0x680000u));
    auto debugOn = [&] { return static_cast<int32_t>(g.ld32(kDebug)) > 0; };
    if (debugOn())
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD608u});
    setReg64(ctx, 20, sext(0x680000u));
    call(rdram, ctx, runtime, 0x295CA0u);
    call(rdram, ctx, runtime, 0x321370u, {g.ld32(kLockSema)});
    if (sext(g.ld32(kLockSema)) != reg64(ctx, 2))
        return finish(failResult);
    setReg64(ctx, 19, sext(0x680000u));
    call(rdram, ctx, runtime, 0x324390u, {0u});
    setReg64(ctx, 17, 0);
    setReg64(ctx, 21, sext(0x700000u));
    if (static_cast<int32_t>(g.ld32(kBound)) < 0)
    {
        int32_t emptyTries = 0;
        setReg64(ctx, 16, sext(kClient));
        for (;;)
        {
            call(rdram, ctx, runtime, 0x3249D8u, {kClient, 0x8000059Cu, 0u});
            if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
            {
                if (g.ld32(kClient + 0x24u) != 0)
                    break;
                if (emptyTries >= 0x11)
                {
                    call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLockSema)});
                    call(rdram, ctx, runtime, 0x2968C0u, {static_cast<uint32_t>(command)});
                    return finish(reg64(ctx, 2));
                }
                emptyTries++;
                setReg64(ctx, 17, static_cast<uint32_t>(emptyTries));
                setReg64(ctx, 2, static_cast<uint32_t>(emptyTries));
                setReg64(ctx, 3, 0xFFFFFFFFFFFFFFFFull); // the busy-wait's count, down to -1
                setReg64(ctx, 4, 0xFFFFFFFFFFFFFFFFull);
            }
            else
            {
                if (debugOn())
                    call(rdram, ctx, runtime, 0x323AF0u, {0x6AD5D0u});
                setReg64(ctx, 2, 0xFFFFFFFFFFFFFFFFull);
                setReg64(ctx, 3, 0xFFFFFFFFFFFFFFFFull);
            }
        }
        g.st32(kBound, 0);
    }
    setReg64(ctx, 21, sext(0x700000u));
    call(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn = reg64(ctx, 2);
    g.st32(0x67E800u, 0);
    setReg64(ctx, 3, sext(0x680000u));
    if (wasOn != 0)
        call(rdram, ctx, runtime, 0x326EE0u);
    setReg64(ctx, 16, sext(kSend));
    g.st32(kSend, static_cast<uint32_t>(command));
    call(rdram, ctx, runtime, 0x3242E0u, {kSend, 4u});
    setReg64(ctx, 17, sext(kAnswer));
    g.st32(sp, 0);
    setReg64(ctx, 10, 4u);
    setReg64(ctx, 11, 0);
    call(rdram, ctx, runtime, 0x324BB8u, {kClient, 0u, 0u, kSend, 4u, kAnswer});
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLockSema)});
        return finish(failResult);
    }
    if (debugOn())
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD5F0u});
    const uint32_t answer = g.ld32(kAnswer | 0x20000000u);
    setReg64(ctx, 16, sext(answer));
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLockSema)});
    return finish(sext(answer));
}
} // namespace fn_00296ad8

// ===== 0x296CF8 SoundRpcGetStatus (was 00296cf8_SoundRpcGetStatus.cpp) =====
// 0x296CF8 SoundRpcGetStatus(): after 0x296480(2) (0 means not ready: -1), calls sound RPC function 0xC (client
// 0x680340, 4-byte reply into 0x67F9C0); -1 when the call fails; else returns the reply (read uncached), after
// signalling the RPC semaphore (0x321340(*0x67E7EC)) either way and printing "status called" (0x323AF0) when the
// debug level (0x67E7D0) is 2 or more.
#include "ps2x_decomp.h"
namespace fn_00296cf8 {
PS2X_DECOMP(0x296CF8, SoundRpcGetStatus, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: the RPC's end-callback argument is at its +0
    constexpr uint32_t kReply = 0x67F9C0u;
    if (call(rdram, ctx, runtime, 0x296480u, {2}) == 0)
        return ret(ctx, 0xFFFFFFFFu);
    g.st32(stackFrame.at(0), 0);
    const uint32_t result = call(rdram, ctx, runtime, 0x324BB8u, {0x680340u, 0xCu, 0, 0, 0, kReply, 4, 0});
    if (static_cast<int32_t>(result) < 0)
    {
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(0x67E7ECu)});
        return ret(ctx, 0xFFFFFFFFu);
    }
    const uint32_t status = g.ld32(kReply | 0x20000000u);
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(0x67E7ECu)});
    if (static_cast<int32_t>(g.ld32(0x67E7D0u)) >= 2)
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD620u});
    return ret(ctx, status);
}
} // namespace fn_00296cf8

// ===== 0x296DB0 SoundRpcSendValue (was 00296db0_SoundRpcSendValue.cpp) =====
// 0x296DB0 SoundRpcSendValue(value): after 0x296480(0x22) (0 means not ready: 0), puts the value in the send buffer
// 0x67FE00, writes it back (0x3242E0, 4 bytes) and calls the sound RPC (client 0x680340; function, send size and
// reply size from 0x680368 / 0x68036C / 0x680370, reply into 0x67F9C0); signals the RPC semaphore (0x321340(*0x67E7EC))
// and returns the reply (read uncached), or 0 when the call fails.
#include "ps2x_decomp.h"
namespace fn_00296db0 {
PS2X_DECOMP(0x296DB0, SoundRpcSendValue, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: the RPC's end-callback argument is at its +0
    constexpr uint32_t kSend = 0x67FE00u, kReply = 0x67F9C0u;
    const uint32_t value = arg(ctx, 0);
    if (call(rdram, ctx, runtime, 0x296480u, {0x22u}) == 0)
        return ret(ctx, 0);
    g.st32(kSend, value);
    call(rdram, ctx, runtime, 0x3242E0u, {kSend, 4});
    g.st32(stackFrame.at(0), 0);
    const uint32_t result = call(rdram, ctx, runtime, 0x324BB8u,
                                 {0x680340u, g.ld32(0x680368u), 0, kSend, g.ld32(0x68036Cu), kReply, g.ld32(0x680370u), 0});
    if (static_cast<int32_t>(result) < 0)
    {
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(0x67E7ECu)});
        return ret(ctx, 0);
    }
    const uint32_t reply = g.ld32(kReply | 0x20000000u);
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(0x67E7ECu)});
    return ret(ctx, reply);
}
} // namespace fn_00296db0

// ===== 0x296E88 SifRpcRequest5 (was 00296e88_SifRpcRequest5.cpp) =====
// 0x296E88 SifRpcRequest5(a, b, c): clears the "wait for the answer" flag at 0x680374 and sends RPC request 5
// through 0x2970F0(a, b, c, 5, 0x707BD8). Returns what that returns.
#include "ps2x_decomp.h"
namespace fn_00296e88 {
PS2X_DECOMP(0x296E88, SifRpcRequest5, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    g.st32(0x680374u, 0);
    setReg(ctx, 2, 0x680000u);
    setReg(ctx, 7, 5);
    setReg(ctx, 8, 0x707BD8u);
    call(rdram, ctx, runtime, 0x2970F0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00296e88

// ===== 0x296EB8 SifRpcRequest1 (was 00296eb8_SifRpcRequest1.cpp) =====
// 0x296EB8 SifRpcRequest1(a, buffer): sets the "wait for the answer" flag at 0x680374 and sends RPC request 1
// through 0x2970F0(a, 0, 0, 1, buffer). Returns what that returns.
#include "ps2x_decomp.h"
namespace fn_00296eb8 {
PS2X_DECOMP(0x296EB8, SifRpcRequest1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t buffer = reg64(ctx, 5);
    g.st32(0x680374u, 1);
    setReg(ctx, 3, 0x680000u);
    setReg(ctx, 2, 1);
    setReg64(ctx, 8, buffer);
    setReg64(ctx, 5, 0);
    setReg64(ctx, 6, 0);
    setReg(ctx, 7, 1);
    call(rdram, ctx, runtime, 0x2970F0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00296eb8

// ===== 0x296EF0 SifRpcRequest9 (was 00296ef0_SifRpcRequest9.cpp) =====
// 0x296EF0 SifRpcRequest9(client): sends RPC function 9 to the IOP with no send or receive data (0x2970F0(client, 0,
// 0, 9, 0x707BD8)) and returns what that returns.
#include "ps2x_decomp.h"
namespace fn_00296ef0 {
PS2X_DECOMP(0x296EF0, SifRpcRequest9, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg64(ctx, 5, 0);
    setReg64(ctx, 6, 0);
    setReg(ctx, 7, 9);
    setReg(ctx, 8, 0x707BD8u);
    call(rdram, ctx, runtime, 0x2970F0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00296ef0

// ===== 0x296F28 SifRpcRequest3 (was 00296f28_SifRpcRequest3.cpp) =====
// 0x296F28 SifRpcRequest3(): clears the "wait for the answer" flag at 0x680374 and sends RPC request 3 with no
// data through 0x2970F0(0, 0, 0, 3, 0x707BD8). Returns what that returns.
#include "ps2x_decomp.h"
namespace fn_00296f28 {
PS2X_DECOMP(0x296F28, SifRpcRequest3, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    g.st32(0x680374u, 0);
    setReg(ctx, 2, 0x680000u);
    setReg(ctx, 8, 0x707BD8u);
    call(rdram, ctx, runtime, 0x2970F0u, {0, 0, 0, 3});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00296f28

// ===== 0x296F60 IopTransfer296F60 (was 00296f60_IopTransfer296F60.cpp) =====
// 0x296F60 IopTransfer296F60(sectors, buffer, wait, statusOut): moves sectors * 2048 bytes between buffer and the
// IOP through the RPC at 0x2970F0 (request 2, the answer block 0x707BD8); each answer is (status << 16 | sectors
// done). Prints 0x6AD658 (sectors) at debug level (0x67E7D0) > 0. Without the service up (0x680374 == 0) returns 0.
// The buffer is written back first (0x3242E0). wait == 0: one request; *statusOut = its status; returns its count.
// Otherwise repeats for the rest until all are done: a request that moved nothing and gave no status sleeps 600 us
// (0x322160); a status is kept (printed with 0x6AD688 at debug level > 0), and a status with nothing moved ends it;
// prints 0x6AD6D0 at debug level > 0; *statusOut = the last status; returns the sectors done.
#include "ps2x_decomp.h"
namespace fn_00296f60 {
PS2X_DECOMP(0x296F60, IopTransfer296F60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    static const int kSave[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    static const uint32_t kAt[9] = {0x00, 0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80};
    for (int i = 0; i < 9; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x90), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 9; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x90)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t kDebug = 0x67E7D0u, kAnswer = 0x707BD8u;
    const uint64_t sectors64 = reg64(ctx, 4), buffer64 = reg64(ctx, 5), wait64 = reg64(ctx, 6), out64 = reg64(ctx, 7);
    const uint32_t sectors = static_cast<uint32_t>(sectors64), buffer = static_cast<uint32_t>(buffer64);
    const uint32_t statusOut = static_cast<uint32_t>(out64);
    setReg64(ctx, 30, out64);
    setReg64(ctx, 20, buffer64);
    setReg64(ctx, 18, sectors64);
    setReg64(ctx, 16, wait64);
    setReg64(ctx, 22, sext(0x680000u));
    auto debugOn = [&] { return static_cast<int32_t>(g.ld32(kDebug)) > 0; };
    if (debugOn())
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD658u, sectors});
    setReg64(ctx, 23, 0);
    if (g.ld32(0x680374u) == 0)
        return finish(0);
    setReg64(ctx, 19, 0);
    call(rdram, ctx, runtime, 0x3242E0u, {buffer, sectors << 11});
    setReg64(ctx, 21, sext(0x700000u));
    if (wait64 == 0)
    {
        call(rdram, ctx, runtime, 0x2970F0u, {0u, sectors, buffer, 2u, kAnswer});
        const uint32_t answer = reg(ctx, 2);
        g.st32(statusOut, answer >> 16);
        return finish(answer & 0xFFFFu);
    }
    uint32_t done = 0, lastStatus = 0;
    for (;;)
    {
        call(rdram, ctx, runtime, 0x2970F0u, {0u, sectors - done, buffer + (done << 11), 2u, kAnswer});
        const uint32_t answer = reg(ctx, 2);
        const uint32_t moved = answer & 0xFFFFu, status = answer >> 16;
        done += moved;
        setReg64(ctx, 17, moved);
        setReg64(ctx, 16, status);
        setReg64(ctx, 19, sext(done));
        if (status != 0)
        {
            lastStatus = status;
            setReg64(ctx, 23, status);
            if (debugOn())
                call(rdram, ctx, runtime, 0x323AF0u, {0x6AD688u, done, moved, sectors, status});
        }
        else if (moved == 0)
            call(rdram, ctx, runtime, 0x322160u, {0x258u});
        if (done == sectors || (status != 0 && moved == 0))
            break;
    }
    if (debugOn())
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD6D0u});
    g.st32(statusOut, lastStatus);
    return finish(sext(done));
}
} // namespace fn_00296f60

// ===== 0x2970F0 GsRpcRequest2970F0 (was 002970f0_GsRpcRequest2970F0.cpp) =====
// 0x2970F0 GsRpcRequest2970F0(request, arg1, arg2, arg3, bytes3): one request to the GS library's IOP module
// (function 9 on the client at 0x67F990). Starts the RPC with 0x296218(0xF) (0 = busy: returns 0). The 0x14-byte
// send block at 0x67E8C0 is {request, arg1, arg2, arg3, 3 bytes copied from bytes3 when it is not 0}; it is written
// back (0x3242E0) and sent with sceSifCallRpc (0x324BB8), the 4-byte answer going to 0x67E840. Prints 0x6AD738 /
// 0x6AD750 / 0x6AD768 at debug level (0x67E7D0) > 0. A failed call releases the lock (0x321340 on *0x67E7E8) and
// returns 0; otherwise the answer is read uncached, the lock released, and the answer returned.
#include "ps2x_decomp.h"
namespace fn_002970f0 {
PS2X_DECOMP(0x2970F0, GsRpcRequest2970F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the game's stack frame: the RPC's end-callback argument is at its +0
    constexpr uint32_t kDebugLevel = 0x67E7D0u, kLock = 0x67E7E8u, kSend = 0x67E8C0u, kAnswer = 0x67E840u;
    constexpr uint32_t kClient = 0x67F990u;
    const uint32_t request = arg(ctx, 0), arg1 = arg(ctx, 1), arg2 = arg(ctx, 2), arg3 = arg(ctx, 3);
    const uint32_t bytes3 = arg(ctx, 4); // t0
    if (call(rdram, ctx, runtime, 0x296218u, {0xFu}) == 0)
        return ret(ctx, 0);
    if (static_cast<int32_t>(g.ld32(kDebugLevel)) > 0)
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD738u});
    g.st32(kSend, request);
    g.st32(kSend + 4u, arg1);
    g.st32(kSend + 8u, arg2);
    g.st32(kSend + 0xCu, arg3);
    if (bytes3 != 0)
        for (uint32_t i = 0; i < 3; ++i)
            g.st8(kSend + 0x10u + i, g.ld8(bytes3 + i));
    if (static_cast<int32_t>(g.ld32(kDebugLevel)) > 0)
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD750u});
    call(rdram, ctx, runtime, 0x3242E0u, {kSend, 0x14u});
    g.st32(stackFrame.at(0), 0);
    call(rdram, ctx, runtime, 0x324BB8u, {kClient, 9u, 0u, kSend, 0x14u, kAnswer, 4u, 0u});
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLock)});
        return ret(ctx, 0);
    }
    if (static_cast<int32_t>(g.ld32(kDebugLevel)) > 0)
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD768u});
    const uint32_t answer = g.ld32(kAnswer | 0x20000000u);
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(kLock)});
    return ret(ctx, answer);
}
} // namespace fn_002970f0

// ===== 0x297258 DmaChannelStop297258 (was 00297258_DmaChannelStop297258.cpp) =====
// 0x297258 DmaChannelStop297258(chcr): waits for the channel's STR bit (0x100 in *chcr) to clear: 0x1000000 reads,
// then each further try prints the timeout message at 0x6AD778 (0x323AF0) and stops the channel by force
// (0x297748). Returns 0 (the STR bit it last read).
#include "ps2x_decomp.h"
namespace fn_00297258 {
PS2X_DECOMP(0x297258, DmaChannelStop297258, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const int kSave[3] = {16, 17, 18};
    static const uint32_t kAt[3] = {0x00, 0x10, 0x20};
    for (int i = 0; i < 3; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    const uint32_t chcr = arg(ctx, 0);
    setReg64(ctx, 16, reg64(ctx, 4));
    setReg64(ctx, 18, sext(0x6B0000u)); // the game keeps the message's page in s2
    int32_t tries = 0x1000000;
    uint32_t str = g.ld32(chcr) & 0x100u;
    if (str != 0)
    {
        tries--;
        do
        {
            setReg64(ctx, 17, sext(static_cast<uint32_t>(tries)));
            if (tries < 0) // the first 0x1000000 tries only read the bit again
            {
                call(rdram, ctx, runtime, 0x323AF0u, {0x6AD778u});
                call(rdram, ctx, runtime, 0x297748u, {chcr});
            }
            str = g.ld32(chcr) & 0x100u;
            tries--;
        } while (str != 0);
    }
    setReg64(ctx, 2, str);
    for (int i = 0; i < 3; ++i)
        setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x30)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00297258

// ===== 0x2972D0 ToKseg0 (was 002972d0_ToKseg0.cpp) =====
// 0x2972D0 ToKseg0(addr): an address 0x7xxxxxxx becomes 0x8xxxxxxx (same low 28 bits); others come back unchanged
// (the whole register).
#include "ps2x_decomp.h"
namespace fn_002972d0 {
PS2X_DECOMP(0x2972D0, ToKseg0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t addr = arg(ctx, 0);
    if ((addr >> 28) != 7)
    {
        setReg64(ctx, 2, reg64(ctx, 4));
        return retVoid(ctx);
    }
    ret(ctx, (addr & 0x0FFFFFFFu) | 0x80000000u);
}
} // namespace fn_002972d0

// ===== 0x2972F8 ZeroBytes (was 002972f8_ZeroBytes.cpp) =====
// 0x2972F8 ZeroBytes(p, n): clears n bytes at p one at a time (bzero); returns -1.
#include "ps2x_decomp.h"
namespace fn_002972f8 {
PS2X_DECOMP(0x2972F8, ZeroBytes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 0);
    int32_t left = static_cast<int32_t>(reg(ctx, 5)) - 1;
    if (reg64(ctx, 5) != 0)
    {
        setReg(ctx, 3, 0xFFFFFFFFu);
        do
        {
            g.st8(p, 0);
            left--;
            p++;
        } while (left != -1);
        setReg(ctx, 4, p);
    }
    return ret(ctx, static_cast<uint32_t>(left));
}
} // namespace fn_002972f8

// ===== 0x297330 GetTable680388 (was 00297330_GetTable680388.cpp) =====
// 0x297330 GetTable680388(i): word i of the 10-word table at 0x680388, 0 for i >= 10.
#include "ps2x_decomp.h"
namespace fn_00297330 {
PS2X_DECOMP(0x297330, GetTable680388, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0);
    ret(ctx, reg64(ctx, 4) < 10 ? g.ld32(0x680388u + i * 4) : 0u);
}
} // namespace fn_00297330

// ===== 0x297358 DmaReset297358 (was 00297358_DmaReset297358.cpp) =====
// 0x297358 DmaReset297358(enable): sceDmaReset. Returns the old D_CTRL DMAE bit. For each of the 10 channels whose
// "in use" word at 0x6AD790 is set, clears its CHCR / MADR / TADR / ASR0 / ASR1 / SADR (+0 / +0x10 / +0x30 / +0x40
// / +0x50 / +0x80 of its registers, from the table at 0x680388). D_STAT = 0xFF1F, then D_STAT &= 0xFF1F0000, then
// a zeroed environment (0x2972F8) goes to 0x297438 (sceDmaPutEnv); enable == 1 sets DMAE in D_CTRL again.
#include "ps2x_decomp.h"
namespace fn_00297358 {
PS2X_DECOMP(0x297358, DmaReset297358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t sp = frame.at(0);
    const uint64_t enable = reg64(ctx, 4);
    setReg64(ctx, 16, enable);
    const uint32_t oldOn = g.ld32(0x1000E000u) & 1u;
    setReg64(ctx, 17, oldOn);
    for (uint32_t ch = 0; ch < 10u; ++ch)
    {
        if (g.ld32(0x6AD790u + 4u * ch) == 0)
            continue;
        const uint32_t regs = g.ld32(0x680388u + 4u * ch);
        static const uint32_t kOffsets[6] = {0x80u, 0u, 0x30u, 0x10u, 0x50u, 0x40u};
        for (uint32_t o : kOffsets)
            g.st32(regs + o, 0);
    }
    g.st32(0x1000E010u, 0xFF1Fu);
    g.st32(0x1000E010u, g.ld32(0x1000E010u) & 0xFF1F0000u);
    setReg64(ctx, 6, sext(0xFF1F0000u)); // what the game has in a2 for the clear
    call(rdram, ctx, runtime, 0x2972F8u, {sp, 0x14u});
    call(rdram, ctx, runtime, 0x297438u, {sp});
    if (enable == 1)
        g.st32(0x1000E000u, g.ld32(0x1000E000u) | 1u);
    setReg64(ctx, 2, oldOn);
    setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0x20)));
    setReg64(ctx, 17, ld<uint64_t>(rdram, frame.at(0x30)));
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x40)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00297358

// ===== 0x297438 DmaPutEnv297438 (was 00297438_DmaPutEnv297438.cpp) =====
// 0x297438 DmaPutEnv297438(env): sceDmaPutEnv. env: +0 the stall source, +1 the stall drain, +2 the MFIFO drain
// (each < 10, else returns -1 / -2 / -3), +3 the release cycle (< 7, else -4; 0 = cycle stealing off), +4 / +6 PCR
// halves, +8 / +0xA SQWC halves, +0xC RBSR, +0x10 RBOR. Builds D_CTRL from the old one with the fields from the
// tables at 0x6AD7B8 / 0x6AD7C8 / 0x6AD7D8, writes D_CTRL, D_PCR, D_SQWC, D_RBSR, D_RBOR, and keeps a copy of the
// 0x14 bytes at 0x707BE0. Returns 0.
#include "ps2x_decomp.h"
namespace fn_00297438 {
PS2X_DECOMP(0x297438, DmaPutEnv297438, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t env = arg(ctx, 0);
    uint32_t ctrl = g.ld32(0x1000E000u);
    g.ld32(0x1000E020u); // the game reads the other registers too (unused)
    g.ld32(0x1000E030u);
    g.ld32(0x1000E050u);
    g.ld32(0x1000E040u);
    const uint8_t sts = g.ld8(env), std = g.ld8(env + 1u), mfd = g.ld8(env + 2u), rcyc = g.ld8(env + 3u);
    if (sts >= 10u)
        return ret(ctx, 0xFFFFFFFFu);
    if (std >= 10u)
        return ret(ctx, 0xFFFFFFFEu);
    if (mfd >= 10u)
        return ret(ctx, 0xFFFFFFFDu);
    if (rcyc >= 7u)
        return ret(ctx, 0xFFFFFFFCu);
    ctrl = (ctrl & 0xFFFFFFCFu) | static_cast<uint32_t>(g.ld8(0x6AD7B8u + sts)) << 4;
    ctrl = (ctrl & 0xFFFFFF3Fu) | static_cast<uint32_t>(g.ld8(0x6AD7C8u + std)) << 6;
    ctrl = (ctrl & 0xFFFFFFF3u) | static_cast<uint32_t>(g.ld8(0x6AD7D8u + mfd)) << 2;
    if (rcyc != 0)
        ctrl = ((ctrl | 2u) & 0xFFFFFCFFu) | static_cast<uint32_t>(rcyc - 1u) << 8;
    else
        ctrl &= 0xFFFFFFFDu;
    g.st32(0x1000E000u, ctrl);
    g.st32(0x1000E020u, static_cast<uint32_t>(g.ld16(env + 4u)) << 16 | g.ld16(env + 6u));
    g.st32(0x1000E030u, static_cast<uint32_t>(g.ld16(env + 0xAu)) << 16 | g.ld16(env + 8u));
    g.st32(0x1000E050u, g.ld32(env + 0xCu));
    g.st32(0x1000E040u, g.ld32(env + 0x10u));
    for (uint32_t o = 0; o < 0x14u; ++o)
        g.st8(0x707BE0u + o, g.ld8(env + o));
    return ret(ctx, 0);
}
} // namespace fn_00297438

// ===== 0x297618 StreamAttachFile (was 00297618_StreamAttachFile.cpp) =====
// 0x297618 StreamAttachFile(stream, name) (game file stream): opens the file (0x2972D0(name) gives its handle),
// waits until the stream is idle (0x297258), stores the handle at +0x30 unless that word is -1, clears
// +0x20 and sets the flags (+0) to (flags & ~0xC) | 0x105; returns the new flags.
#include "ps2x_decomp.h"
namespace fn_00297618 {
PS2X_DECOMP(0x297618, StreamAttachFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint32_t handle = call(rdram, ctx, runtime, 0x2972D0u, {arg(ctx, 1)});
    call(rdram, ctx, runtime, 0x297258u, {stream});
    if (g.ld32(stream + 0x30u) != 0xFFFFFFFFu)
        g.st32(stream + 0x30u, handle);
    g.st32(stream + 0x20u, 0);
    const uint32_t flags = (g.ld32(stream) & ~0xCu) | 0x105u;
    g.st32(stream, flags);
    return ret(ctx, flags);
}
} // namespace fn_00297618

// ===== 0x297680 SetChannelBuffer (was 00297680_SetChannelBuffer.cpp) =====
// 0x297680 SetChannelBuffer(ch, size, buffer): n = 0x2972D0(size); waits for the channel to be idle (0x297258); then
// ch+0x10 = n unless it is -1, ch+0x20 = buffer, and the flags at +0 lose bits 4 / 8 and get 0x101.
#include "ps2x_decomp.h"
namespace fn_00297680 {
PS2X_DECOMP(0x297680, SetChannelBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t ch = arg(ctx, 0), buffer = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x2972D0u, {arg(ctx, 1)});
    const uint32_t n = reg(ctx, 2);
    call(rdram, ctx, runtime, 0x297258u, {ch});
    if (g.ld32(ch + 0x10u) != 0xFFFFFFFFu)
        g.st32(ch + 0x10u, n);
    g.st32(ch + 0x20u, buffer);
    const uint32_t flags = (g.ld32(ch) & ~0xCu) | 0x101u;
    g.st32(ch, flags);
    setReg(ctx, 3, 0xFFFFFFF3u);
    return ret(ctx, flags);
}
} // namespace fn_00297680

// ===== 0x297708 QueryFlagOrCall297258 (was 00297708_QueryFlagOrCall297258.cpp) =====
// 0x297708 QueryFlagOrCall297258(obj, what): for what 1, bit 8 of the word at obj; anything else goes to
// 0x297258(obj, what) and returns 0.
#include "ps2x_decomp.h"
namespace fn_00297708 {
PS2X_DECOMP(0x297708, QueryFlagOrCall297258, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    if (reg64(ctx, 5) == 1)
        return ret(ctx, (g.ld32(arg(ctx, 0)) >> 8) & 1u);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x297258u);
    return ret(ctx, 0);
}
} // namespace fn_00297708

// ===== 0x297748 DmaChannelClearStr297748 (was 00297748_DmaChannelClearStr297748.cpp) =====
// 0x297748 DmaChannelClearStr297748(chcr): with interrupts off (0x326E90; 0x326EE0 turns them back on if they were
// on), suspends DMA (D_ENABLEW = D_ENABLER | 0x10000 unless already suspended), clears the STR bit (0x100) of *chcr,
// then writes the old D_ENABLER back. Reads D_CTRL on the way (unused). Returns the old *chcr.
#include "ps2x_decomp.h"
namespace fn_00297748 {
PS2X_DECOMP(0x297748, DmaChannelClearStr297748, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t chcr = arg(ctx, 0);
    setReg64(ctx, 17, reg64(ctx, 4));
    call(rdram, ctx, runtime, 0x326E90u, {});
    const uint64_t wasOn = reg64(ctx, 2);
    const uint32_t enabler = g.ld32(0x1000F520u);
    if ((enabler & 0x10000u) == 0)
        g.st32(0x1000F590u, enabler | 0x10000u);
    const uint32_t ctrl = g.ld32(0x1000E000u);
    const uint32_t old = g.ld32(chcr);
    setReg64(ctx, 16, sext(old));
    g.st32(chcr, old & 0xFFFFFEFFu);
    g.st32(0x1000F590u, enabler);
    if (wasOn != 0)
    {
        // what the game has in a0-a3 here
        setReg64(ctx, 4, sext(old & 0xFFFFFEFFu));
        setReg64(ctx, 5, sext(ctrl));
        setReg64(ctx, 6, sext(enabler));
        setReg64(ctx, 7, wasOn);
        call(rdram, ctx, runtime, 0x326EE0u);
    }
    setReg64(ctx, 2, sext(old));
    setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 17, ld<uint64_t>(rdram, frame.at(0x10)));
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00297748

// ===== 0x2977F0 Vu0MulMatrixVectors (was 002977f0_Vu0MulMatrixVectors.cpp) =====
// 0x2977F0 Vu0MulMatrixVectors(out, matrix, in) (VU0): out[i] = matrix * in[i] for 4 vectors (a 4x4 product,
// sceVu0MulMatrix style). The matrix columns go to vf4-vf7 and each vector to vf8 (lqc2, the address's low 4 bits
// dropped). Each result is col0 * x + col1 * y + col2 * z + col3 * w through ACC (vmulax / vmadday / vmaddaz /
// vmaddw, all four lanes) into vf9, then stored (sqc2). a0 / a2 end 0x40 further on, a3 at 0.
// PS2RECOMP-QUIRK: the VU0 products go through PS2Recomp's PS2_VMUL / PS2_VADD (host rounding), as the recompiled
// code does; the real VU0 rounds toward zero.
#include "upper_fpu.h"
#include <cstring>
namespace fn_002977f0 {
PS2X_DECOMP(0x2977F0, Vu0MulMatrixVectors, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    __m128 *const vf = ctx->vu0_vf;
    auto lq = [&](int r, uint32_t at) {
        at &= ~0xFu;
        vf[r] = _mm_castsi128_ps(_mm_set_epi32(static_cast<int>(g.ld32(at + 12u)), static_cast<int>(g.ld32(at + 8u)),
                                               static_cast<int>(g.ld32(at + 4u)), static_cast<int>(g.ld32(at))));
    };
    auto splat = [&](int r, int lane) {
        switch (lane)
        {
        case 0: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(0, 0, 0, 0));
        case 1: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(1, 1, 1, 1));
        case 2: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(2, 2, 2, 2));
        default: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(3, 3, 3, 3));
        }
    };
    uint32_t out = reg(ctx, 4), in = reg(ctx, 6);
    const uint32_t matrix = reg(ctx, 5);
    for (int i = 0; i < 4; ++i)
        lq(4 + i, matrix + 0x10u * i);
    for (int left = 4; left != 0; --left)
    {
        lq(8, in);
        ctx->vu0_acc = PS2_VMUL(vf[4], splat(8, 0));
        PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xFu);
        ctx->vu0_acc = PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[5], splat(8, 1)));
        PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xFu);
        ctx->vu0_acc = PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[6], splat(8, 2)));
        PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xFu);
        vf[9] = PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[7], splat(8, 3)));
        PS2_VU0_SET_MAC(ctx, vf[9], 0xFu);
        uint32_t lanes[4];
        std::memcpy(lanes, &vf[9], 16);
        const uint32_t to = out & ~0xFu;
        for (int k = 0; k < 4; ++k)
            g.st32(to + 4u * k, lanes[k]);
        in += 0x10u;
        out += 0x10u;
    }
    setReg64(ctx, 7, 0);
    setReg64(ctx, 6, sext(in));
    setReg64(ctx, 4, sext(out));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002977f0

// ===== 0x2978D8 IstreamConstruct (was 002978d8_IstreamConstruct.cpp) =====
// 0x2978D8 IstreamConstruct(is, inCharge, sb, tie) (C++ library: an istream-style constructor with ios as a virtual
// base). With inCharge set, the ios part is built right after the object (+8): +0 = is + 8, ios +0x28 = 0x6ADA40
// (its vtable), state +0x1A = 4 (badbit, no streambuf yet), +0x1B = 0, flags +0x10 = 0x11, precision +0x18 = 0x20,
// +0x1C = 6, and +0x20, +4, +8 and is+8 cleared. Then the ios gets this class's vtable: 0x6AD868 when in charge,
// else a copy of that 16-byte entry on the stack whose offset (+8) is moved by where the ios really is (the game
// leaves that stack address in the object). Then ios: streambuf +0 = sb (state 0, or badbit without one), tie
// +4, +0x1B = 0, +0x1C = 6, +8 = 0, flags 0x11, precision 0x20, +0x20 = 0; is+4 = 0. Returns is.
#include "ps2x_decomp.h"
namespace fn_002978d8 {
PS2X_DECOMP(0x2978D8, IstreamConstruct, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    const uint64_t is64 = reg64(ctx, 4), inCharge = reg64(ctx, 5), sb64 = reg64(ctx, 6);
    const uint32_t is = static_cast<uint32_t>(is64), sb = static_cast<uint32_t>(sb64);
    const uint32_t tie = reg(ctx, 7);
    const uint32_t kIosVtable = 0x6ADA40u, kVtable = 0x6AD868u;
    if (inCharge != 0)
    {
        const uint32_t ios = is + 8u;
        g.st32(is, ios);
        g.st8(ios + 0x1Au, 4);
        g.st8(ios + 0x1Bu, 0);
        g.st32(ios + 0x28u, kIosVtable);
        g.st16(ios + 0x18u, 0x20);
        g.st64(ios + 0x10u, 0x11);
        g.st32(ios + 0x1Cu, 6);
        g.st32(ios + 0x20u, 0);
        g.st32(is + 8u, 0);
        g.st32(ios + 4u, 0);
        g.st32(ios + 8u, 0);
    }
    const uint32_t ios = g.ld32(is);
    g.st32(ios + 0x28u, kVtable);
    if (inCharge == 0)
    {
        const uint64_t first = g.ld64(kVtable);
        const uint16_t offset = g.ld16(kVtable + 8u);
        const uint64_t second = g.ld64(kVtable + 8u);
        const uint32_t copy = frame.at(0);
        g.st64(copy, first);
        g.st64(copy + 8u, second);
        g.st16(copy + 8u, static_cast<uint16_t>(offset + (is - (ios - 8u))));
        g.st32(ios + 0x28u, copy);
        setReg64(ctx, 5, first);
    }
    g.st8(ios + 0x1Au, sb64 != 0 ? 0 : 4);
    g.st8(ios + 0x1Bu, 0);
    g.st32(ios + 0x1Cu, 6);
    g.st32(ios + 8u, 0);
    g.st32(ios, sb);
    g.st32(ios + 4u, tie);
    g.st16(ios + 0x18u, 0x20);
    g.st64(ios + 0x10u, 0x11);
    g.st32(ios + 0x20u, 0);
    g.st32(is + 4u, 0);
    setReg64(ctx, 8, is64);
    setReg64(ctx, 9, inCharge);
    setReg64(ctx, 10, sb64);
    setReg64(ctx, 2, is64);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002978d8

// ===== 0x2979C0 StreambufSkipWhitespace (was 002979c0_StreambufSkipWhitespace.cpp) =====
// 0x2979C0 StreambufSkipWhitespace(sb) (C++ library): takes characters (0x29EEF8 sbumpc) until one that isn't white
// space (newlib's ctype table 0x6B11D0, bit 8) or EOF; returns it.
#include "ps2x_decomp.h"
namespace fn_002979c0 {
PS2X_DECOMP(0x2979C0, StreambufSkipWhitespace, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    // the game's prologue saves s0-s2 and ra (sd) into its frame; the callee can see them
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x20, 18}, {0x10, 17}, {0x0, 16}, {0x30, 31}};
    for (const auto &r : kSaved)
        g.st64(stackFrame.at(r.offset), reg64(ctx, r.n));
    constexpr uint32_t kCtype = 0x6B11D1u; // _ctype_ + 1, indexed by the character
    const uint32_t sb = arg(ctx, 0);
    setReg(ctx, 18, kCtype);
    setReg(ctx, 17, 0xFFFFFFFFu);
    setReg(ctx, 16, sb);
    for (;;)
    {
        call(rdram, ctx, runtime, 0x29EEF8u, {sb});
        const uint64_t c = reg64(ctx, 2);
        setReg64(ctx, 4, c);
        if (c == sext(0xFFFFFFFFu))
            break;
        if ((g.ld8(static_cast<uint32_t>(c) + kCtype) & 8u) == 0)
            break;
    }
    setReg64(ctx, 2, reg64(ctx, 4));
    for (const auto &r : kSaved)
        setReg64(ctx, r.n, g.ld64(stackFrame.at(r.offset)));
    return retVoid(ctx);
}
} // namespace fn_002979c0
