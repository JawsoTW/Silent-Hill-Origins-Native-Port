// 0x184038 HandleTurnMessage_184038(obj, msg): a message handler. A message other than [0x6BF948] goes first to
// Default_120F98. Message [0x6CBCF0]: unless obj +0x14C0, SetMode_13BBC0(obj, obj +0xC4, 1) and, with obj +0xEAC,
// Show_1672B8(+0xEAC, 1). Message [0x6CBCF8]: without obj +0x14C8, SetMode_13BBC0(obj, +0xC4, 0), Show_1672B8(+0xEAC,
// 0) when set and Finish_1019F0(obj); with it, the virtual call at vtable (+0x34) +0xB4 (this adjusted by the halfword
// +0xB0) with +0x14CC, and, when +0x14D0 is set, turns to a key: the record (FindKey_101A20(obj, 0), -1 for none) of
// the table at +0x198 (+0x24 the record size, records from +0x4C) holds a quaternion at +8..+0x14, made a rotation
// matrix; its third row (normalised through Dot_1190B0, with y set to 0) and that row crossed with up (0, 1, 0)
// become rows 2, 1 and 0 at [obj +0x40] +0x10 / +0x20 / +0x30 (up as row 1), then Update_24B650([obj +0x40] +0x10).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x184038, HandleTurnMessage_184038, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    float *const f = ctx->f;
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xC0);
    const auto sp = [&](uint32_t off) { return frame.at(off); };
    const auto ld = [&](uint32_t at) { return g.ldf(at); };
    const auto st = [&](uint32_t at, float v) { g.stf(at, v); };
    const auto copy12 = [&](uint32_t dst, uint32_t src, int lo64, int hi32) { // ldl/ldr + lw, sdl/sdr + sw
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8u);
        setReg64(ctx, lo64, xy);
        setReg(ctx, hi32, z);
        g.stu64(dst, xy);
        g.st32(dst + 8u, z);
    };

    if (g.ld32(msg) != g.ld32(0x6BF948u))
        call(rdram, ctx, runtime, 0x120F98u, {});
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id);
    if (id == g.ld32(0x6CBCF0u))
    {
        if (g.ld32(obj + 0x14C0u) != 0u)
            return ret(ctx, g.ld32(obj + 0x14C0u));
        call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4u), 1u});
        const uint32_t shown = g.ld32(obj + 0xEACu);
        setReg(ctx, 4, shown);
        if (shown == 0u)
            return ret(ctx, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x1672B8u, {shown, 1u});
        return ret(ctx, reg(ctx, 2));
    }
    setReg(ctx, 3, g.ld32(0x6CBCF8u));
    if (id != g.ld32(0x6CBCF8u))
        return ret(ctx, 0x6D0000u);
    if (g.ld32(obj + 0x14C8u) == 0u)
    {
        call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4u), 0u});
        const uint32_t shown = g.ld32(obj + 0xEACu);
        setReg(ctx, 4, shown);
        if (shown != 0u)
            call(rdram, ctx, runtime, 0x1672B8u, {shown, 0u});
        call(rdram, ctx, runtime, 0x1019F0u, {obj});
        return ret(ctx, reg(ctx, 2));
    }
    {
        const uint32_t vtable = g.ld32(obj + 0x34u);
        const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0xB0u));
        call(rdram, ctx, runtime, g.ld32(vtable + 0xB4u), {obj + static_cast<uint32_t>(adjust), g.ld32(obj + 0x14CCu)});
    }
    if (g.ld32(obj + 0x14D0u) == 0u)
        return ret(ctx, reg(ctx, 2));
    uint32_t key = 0;
    setReg(ctx, 4, obj);
    if (g.ld32(obj + 0x198u) != 0u)
    {
        const uint32_t index = call(rdram, ctx, runtime, 0x101A20u, {obj, 0u});
        setReg(ctx, 4, index);
        if (index != 0xFFFFFFFFu)
        {
            const uint32_t table = g.ld32(obj + 0x198u);
            const int64_t p = static_cast<int64_t>(static_cast<int32_t>(index)) * static_cast<int32_t>(g.ld32(table + 0x24u));
            ctx->lo = sext(static_cast<uint32_t>(p));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
            key = table + static_cast<uint32_t>(p) + 0x4Cu;
        }
    }
    if (key == 0u)
        return ret(ctx, 3u);

    // the quaternion (x, y, z, w) at key +8 as a rotation matrix: s = 2 / |q|^2
    // PS2RECOMP-QUIRK: float math (add.s, sub.s, mul.s, div.s, sqrt.s, c.lt.s) goes through the PS2 float helpers,
    // a div.s by 0 included
    const float one = 1.0f; // f20
    f[9] = ld(key + 8u);
    f[3] = ld(key + 0xCu);
    f[2] = mul_s(f[9], f[9]);
    f[1] = ld(key + 0x10u);
    f[3] = mul_s(f[3], f[3]);
    f[0] = ld(key + 0x14u);
    f[1] = mul_s(f[1], f[1]);
    f[4] = 2.0f;
    f[0] = mul_s(f[0], f[0]);
    f[2] = add_s(f[2], f[3]);
    f[2] = add_s(f[2], f[1]);
    f[0] = add_s(f[0], f[2]);
    f[4] = div_s(f[4], f[0]);
    f[9] = mul_s(f[9], f[4]);
    st(sp(0x40u), f[9]);
    f[8] = mul_s(ld(key + 0xCu), f[4]);
    st(sp(0x44u), f[8]);
    f[3] = mul_s(ld(key + 0x10u), f[4]);
    st(sp(0x48u), f[3]);
    f[5] = mul_s(f[9], ld(key + 0x14u));
    st(sp(0x50u), f[5]);
    f[6] = mul_s(f[8], ld(key + 0x14u));
    st(sp(0x54u), f[6]);
    f[7] = mul_s(f[3], ld(key + 0x14u));
    st(sp(0x58u), f[7]);
    f[4] = mul_s(ld(key + 8u), f[9]);
    st(sp(0x60u), f[4]);
    f[2] = mul_s(ld(key + 0xCu), f[8]);
    st(sp(0x64u), f[2]);
    f[10] = add_s(f[4], f[2]);
    f[10] = sub_s(one, f[10]);
    f[0] = mul_s(ld(key + 0x10u), f[3]);
    st(sp(0x68u), f[0]);
    f[4] = add_s(f[0], f[4]);
    f[2] = add_s(f[2], f[0]);
    f[4] = sub_s(one, f[4]);
    f[1] = mul_s(ld(key + 0xCu), f[3]);
    f[2] = sub_s(one, f[2]);
    st(sp(0x70u), f[1]);
    f[11] = sub_s(f[1], f[5]);
    f[1] = add_s(f[1], f[5]);
    f[0] = mul_s(ld(key + 0x10u), f[9]);
    st(sp(0x74u), f[0]);
    f[5] = add_s(f[0], f[6]);
    f[0] = sub_s(f[0], f[6]);
    f[3] = ld(key + 8u);
    st(sp(0u), f[2]);
    f[3] = mul_s(f[3], f[8]);
    st(sp(8u), f[0]);
    st(sp(0x14u), f[4]);
    st(sp(0x18u), f[1]);
    f[0] = sub_s(f[3], f[7]);
    st(sp(0x20u), f[5]);
    f[7] = add_s(f[3], f[7]);
    st(sp(0x24u), f[11]);
    st(sp(0x28u), f[10]);
    st(sp(0x10u), f[0]);
    st(sp(4u), f[7]);
    g.st32(sp(0xCu), 3u);
    st(sp(0x78u), f[3]);
    g.st32(sp(0x30u), 0u);
    g.st32(sp(0x34u), 0u);
    g.st32(sp(0x38u), 0u);

    // the third row, flattened (y = 0) and normalised
    copy12(sp(0x40u), sp(0x20u), 2, 3);
    g.st32(sp(0x44u), 0u);
    call(rdram, ctx, runtime, 0x1190B0u, {sp(0x40u), sp(0x40u)}); // Dot_1190B0: f0
    f[2] = sqrt_s(f[0]);
    f[0] = 0.0f;
    f[4] = f[2];
    const bool positive = lt_s(f[0], f[2]);
    if (positive)
        f[4] = div_s(one, f[2]);
    f[2] = ld(sp(0x40u));
    f[1] = ld(sp(0x44u));
    f[3] = ld(sp(0x48u));
    f[2] = mul_s(f[2], f[4]);
    f[1] = mul_s(f[1], f[4]);
    f[3] = mul_s(f[3], f[4]);
    st(sp(0x40u), f[2]);
    st(sp(0x44u), f[1]);
    st(sp(0x48u), f[3]);
    // up (0, 1, 0) and up x row
    g.st32(sp(0x58u), 0u);
    f[4] = 1.0f;
    g.st32(sp(0x50u), 0u);
    st(sp(0x54u), f[4]);
    f[0] = ld(sp(0x58u));
    f[4] = mul_s(f[3], f[0]);
    f[1] = mul_s(f[1], f[0]);
    f[0] = mul_s(f[2], f[0]);
    f[2] = sub_s(f[1], f[2]);
    f[0] = sub_s(f[0], f[4]);
    f[3] = sub_s(f[3], f[1]);
    st(sp(0x68u), f[2]);
    st(sp(0x64u), f[0]);
    st(sp(0x60u), f[3]);
    const uint32_t matrix = g.ld32(obj + 0x40u);
    copy12(matrix + 0x10u, sp(0x60u), 6, 7);
    copy12(matrix + 0x20u, sp(0x50u), 5, 6);
    copy12(matrix + 0x30u, sp(0x40u), 5, 6);
    call(rdram, ctx, runtime, 0x24B650u, {matrix + 0x10u});
    ret(ctx, reg(ctx, 2));
}
