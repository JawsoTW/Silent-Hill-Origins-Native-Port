// 0x15D980 UpdatePickups_15D980(mgr, dt in f12): reads the player from the ref 0x6B45E0 (NotifyAndRelease into a
// {ref, answer} pair on the stack) and its position (GetPart40Vec40 0x13C308) raised by 1. Then for each of mgr's 20
// 0x60-byte slots (from mgr+0x60) that is in use (+0x50): state 1 counts its timer +0x34 down by dt times the rate
// 0x33863C, switching to state 3 at the floor +0x40; still in state 1 and within 1.6 of the player (the position
// +0x30) it tells the player (vtable +0xD0/+0xD4 of player+0x34: (0, &pos, &{0, 0x10 | flag}), f12 = mgr+0x7F0),
// removes its two entries +0x48 / +0x44 from the manager 0x338668 (Remove_164248), sets +0x48 = 1 and makes a new
// entry (func_15E520 (0x15E520)(mgr, mgr+0x54, slot, 0)) in +0x44, state 4; in state 3 it removes the two entries
// and makes one from mgr+0x50 instead, state 4. Returns 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x15D980, UpdatePickups_15D980, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mgr = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x100);
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };

    // the player, from the ref 0x6B45E0
    const uint32_t pair = frame.at(0);
    const uint32_t ref = g.ld32(0x6B45E0u);
    g.st32(pair, ref);
    g.st32(pair + 4, 0);
    if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {pair, ref});
    const uint32_t player = g.ld32(pair + 4);
    const uint32_t playerPos = frame.at(0x10);
    call(rdram, ctx, runtime, 0x13C308u, {player, playerPos});
    // PS2RECOMP-QUIRK: add.s / sub.s / mul.s / sqrt.s go through the recompiler's FPU helpers.
    ctx->f[1] = fbits(0x3F800000u);
    ctx->f[0] = add_s(g.ldf(playerPos + 4), ctx->f[1]);
    g.stf(playerPos + 4, ctx->f[0]);

    // takes a slot's two entries out of the manager (+0x48 = 1 between) and makes a new one from the source, state 4
    const auto renew = [&](uint32_t slot, uint32_t source) {
        const uint32_t entries = g.ld32(0x338668u);
        call(rdram, ctx, runtime, 0x164248u, {entries, g.ld32(slot + 0x48)});
        const uint32_t second = g.ld32(slot + 0x44);
        g.st32(slot + 0x48, 1);
        call(rdram, ctx, runtime, 0x164248u, {entries, second});
        g.st32(slot + 0x44, call(rdram, ctx, runtime, 0x15E520u, {mgr, g.ld32(source), slot, 0}));
        g.st32(slot + 0x4C, 4);
    };

    for (uint32_t i = 0; i < 20; ++i)
    {
        const uint32_t slot = mgr + 0x60 + i * 0x60;
        if (g.ld32(slot + 0x50) == 0)
            continue;
        if (g.ld32(slot + 0x4C) == 1)
        {
            ctx->f[1] = g.ldf(slot + 0x34);
            ctx->f[0] = mul_s(g.ldf(0x33863Cu), dt);
            ctx->f[2] = g.ldf(slot + 0x40);
            ctx->f[1] = sub_s(ctx->f[1], ctx->f[0]);
            g.stf(slot + 0x34, ctx->f[1]);
            if (lt_s(ctx->f[1], ctx->f[2]))
            {
                g.stf(slot + 0x34, ctx->f[2]);
                g.st32(slot + 0x4C, 3);
            }
        }
        mult(i, 0x60);
        if (g.ld32(slot + 0x4C) == 1)
        {
            // the distance to the player
            const uint32_t delta = frame.at(0x20);
            g.st64(delta, g.ldu64(slot + 0x30));
            g.st32(delta + 8, g.ld32(slot + 0x38));
            const float dx = sub_s(g.ldf(delta), g.ldf(playerPos));
            const float dy = sub_s(g.ldf(delta + 4), g.ldf(playerPos + 4));
            const float dz = sub_s(g.ldf(delta + 8), g.ldf(playerPos + 8));
            g.stf(delta, dx);
            g.stf(delta + 4, dy);
            g.stf(delta + 8, dz);
            ctx->f[2] = mul_s(dz, dz);
            ctx->f[0] = sqrt_s(add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), ctx->f[2]));
            ctx->f[1] = fbits(0x3FCCCCCDu); // 1.6
            setReg(ctx, 8, 0);
            if (lt_s(ctx->f[0], ctx->f[1]))
            {
                const uint32_t pos = frame.at(0x30), info = frame.at(0x40);
                g.st64(pos, g.ldu64(slot + 0x30));
                g.st32(pos + 8, g.ld32(slot + 0x38));
                g.st32(info, 0);
                g.st32(info + 4, 0x10);
                g.st32(info + 4, g.ld32(info + 4) | 0x10);
                ctx->f[12] = g.ldf(mgr + 0x7F0);
                const uint32_t vtable = g.ld32(player + 0x34);
                const int16_t adjust = int16_t(g.ld16(vtable + 0xD0));
                call(rdram, ctx, runtime, g.ld32(vtable + 0xD4), {player + uint32_t(int32_t(adjust)), 0, pos, info, 0});
                renew(slot, mgr + 0x54);
            }
        }
        mult(i, 0x60);
        if (g.ld32(slot + 0x4C) == 3)
        {
            const uint32_t entries = g.ld32(0x338668u);
            call(rdram, ctx, runtime, 0x164248u, {entries, g.ld32(slot + 0x48)});
            mult(i, 0x60);
            call(rdram, ctx, runtime, 0x164248u, {entries, g.ld32(slot + 0x44)});
            mult(i, 0x60);
            g.st32(slot + 0x44, call(rdram, ctx, runtime, 0x15E520u, {mgr, g.ld32(mgr + 0x50), slot, 0}));
            g.st32(slot + 0x4C, 4);
        }
    }
    ret(ctx, 0);
}
