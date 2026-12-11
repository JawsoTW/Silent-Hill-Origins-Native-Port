// 0x1CA3C8 SwingDoor_1CA3C8(door, f12 = dt): while +0x41C is set, moves the swing +0x420 and a stack copy of it
// toward the two end words (0x69F980 / 0x69F988 and 0x69F990 / 0x69F998, swapped by the direction +0x418) with
// 0x1B4198(value, from, to, state +0x428 / +0x42C, f12 = dt, f13 = 0.9, f14 = +0x424). When the first reports
// done (0), clears +0x420 and flips the direction (returns the new one). Returns 0 when +0x41C is not set. The
// function list runs this entry on into the next functions; only this first function is written here.
// one step: from / to are words picked by the direction, passed zero-extended
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CA3C8, SwingDoor_1CA3C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t door = arg(ctx, 0);
    const float dt = ctx->f[12];
    Frame f(ctx, 0x80);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x60u), q[0]);
        g.st64(f.at(0x68u), q[1]);
        g.st64(f.at(0x50u), q[2]);
        g.st64(f.at(0x58u), q[3]);
        g.st64(f.at(0x40u), reg64(ctx, 31));
        g.stf(f.at(0x70u), ctx->f[20]);
    }
    if (g.ld32(door + 0x41Cu) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(f.at(0x30u), g.ld32(door + 0x420u));
    auto step = [&](uint32_t value, uint32_t wordA, uint32_t wordB, uint32_t toOff, uint32_t state, bool setT0)
    {
        const bool forward = g.ld32(door + 0x418u) != 0;
        const uint32_t from = g.ld32(forward ? wordA : wordB);
        g.st32(f.at(0), from);
        const uint32_t to = g.ld32(g.ld32(door + 0x418u) != 0 ? wordB : wordA);
        g.st32(f.at(toOff), to);
        ctx->f[12] = dt;
        ctx->f[13] = asFloat(0x3F666666u);
        ctx->f[14] = g.ldf(door + 0x424u);
        setReg64(ctx, 5, static_cast<uint64_t>(g.ld32(f.at(0))));
        setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(f.at(toOff))));
        setReg(ctx, 7, state);
        if (setT0)
            setReg(ctx, 8, to); // the second word is left in t0
        return call(rdram, ctx, runtime, 0x1B4198u, {value});
    };
    const bool moving = step(door + 0x420u, 0x69F980u, 0x69F988u, 0x10u, door + 0x428u, false) != 0;
    step(f.at(0x30u), 0x69F990u, 0x69F998u, 0x20u, door + 0x42Cu, true);
    if (moving)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t direction = g.ld32(door + 0x418u) ^ 1u;
    g.st32(door + 0x420u, 0);
    g.st32(door + 0x418u, direction);
    ret(ctx, direction);
}
