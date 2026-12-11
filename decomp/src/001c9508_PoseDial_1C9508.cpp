// 0x1C9508 PoseDial_1C9508(dial): resets the frame matrices of the node *(+0x2B4) and of the part *(*(+0x2C4) +4)
// to identity (rotation rows +0x10 / +0x20 / +0x30... with flags +0x1C |= 0x20003), updating the node with
// 0x2264B8; turns the part by -(+0x390) * 45 and +0x394 * 45 degrees, then by +0x39C, +0x3A0 and +0x3A4 about the
// axes 0x69F960 / 0x69F950 / 0x69F950 / 0x69F960 / 0x69F970 (0x24B8C8(m, axis, 1, f12 = angle)), moves it by the
// vector at 0x69F818 (0x24BCD0(m, &v, 2)), updates it, copies its 0x40-byte matrix to *(+0x2C8) and clears +0x390 /
// +0x394. Returns the matrix's last 8 bytes, as the copy leaves v0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C9508, PoseDial_1C9508, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dial = arg(ctx, 0);
    Frame f(ctx, 0x80);
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        const uint32_t offs[5] = {0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s4
        for (uint32_t k = 0; k < 5; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
        g.stf(f.at(0x70u), ctx->f[20]);
        g.stf(f.at(0x78u), ctx->f[21]);
    }
    auto reset = [&](uint32_t node)
    {
        const uint32_t m = node + 0x10u;
        g.stf(m + 0x28u, 1.0f);
        g.stf(m + 0x14u, 1.0f);
        g.stf(m, 1.0f);
        g.stf(m + 0x10u, 0.0f);
        g.stf(m + 8u, 0.0f);
        g.stf(m + 4u, 0.0f);
        g.st32(m + 0xCu, g.ld32(m + 0xCu) | 0x20003u);
        for (uint32_t at : {0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
            g.stf(m + at, 0.0f);
    };
    reset(g.ld32(dial + 0x2B4u));
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(dial + 0x2B4u)});
    const uint32_t part = g.ld32(g.ld32(dial + 0x2C4u) + 4u), m = part + 0x10u;
    reset(part);
    const float k45 = 45.0f;
    auto turn = [&](float angle, uint32_t axis)
    {
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x24B8C8u, {m, axis, 1});
    };
    turn(FPU_MUL_S(FPU_NEG_S(g.ldf(dial + 0x390u)), k45), 0x69F960u);
    turn(FPU_MUL_S(g.ldf(dial + 0x394u), k45), 0x69F950u);
    turn(g.ldf(dial + 0x39Cu), 0x69F950u);
    turn(g.ldf(dial + 0x3A0u), 0x69F960u);
    turn(g.ldf(dial + 0x3A4u), 0x69F970u);
    {
        const uint32_t move = 0x69F818u, v = f.at(0);
        const uint32_t z = g.ld32(move + 8u);
        g.st64(v, g.ld64(move));
        g.st32(v + 8u, z);
        setReg(ctx, 7, z);
        setReg(ctx, 9, move);
        call(rdram, ctx, runtime, 0x24BCD0u, {m, v, 2});
    }
    call(rdram, ctx, runtime, 0x2264B8u, {part});
    const uint32_t to = g.ld32(dial + 0x2C8u);
    uint64_t last = 0;
    for (uint32_t half = 0; half < 2; ++half)
    {
        uint64_t r[4];
        for (uint32_t k = 0; k < 4; ++k)
            r[k] = g.ld64(m + half * 0x20u + k * 8u);
        for (uint32_t k = 0; k < 4; ++k)
            g.st64(to + half * 0x20u + k * 8u, r[k]);
        last = r[0];
    }
    g.stf(dial + 0x390u, 0.0f);
    g.stf(dial + 0x394u, 0.0f);
    setReg64(ctx, 2, last);
    retVoid(ctx);
}
