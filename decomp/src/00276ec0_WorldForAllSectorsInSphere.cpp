// 0x276EC0 WorldForAllSectorsInSphere(world, sphere, context, callback, data): calls callback(context, sector,
// data) for every world sector whose box comes within the sphere {centre +0, radius +0xC}. The sphere's box (max
// = centre + r at +0x20, min = centre - r at +0x2C on the stack) is pushed down the sector tree from world[0x1C]
// with a stack of up to 64 sectors (+0x38 on, top pointer kept in memory at +0x13C): a plane node {type +0 (0 /
// 4 / 8: the axis offset, negative for a leaf sector), left +8, right +0xC, right value +0x10, left value +0x14}
// goes left when the box max lies below the left value, right when the box min lies above the right value, else
// both (left pushed on top). A leaf's distance from the centre to its box (+0x54 low corner, +0x48 high corner) is
// compared, squared, with r squared; a callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: box and distance in add.s / sub.s / mul.s / c.lt.s / c.le.s (f0-f6 as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x276EC0, WorldForAllSectorsInSphere, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x1A0);
    const uint32_t world = arg(ctx, 0), sphere = arg(ctx, 1), context = arg(ctx, 2), callback = arg(ctx, 3);
    const uint32_t data = arg(ctx, 4);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x190, 16}, {0x180, 17}, {0x170, 18}, {0x160, 19}, {0x150, 20}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x140, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x140, 31, false);
        return ret(ctx, value);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6];
    setReg(ctx, 16, sphere);
    setReg(ctx, 17, data);
    setReg(ctx, 18, callback);
    setReg(ctx, 19, context);

    // the sphere's box
    const uint32_t box = stackFrame.at(0), max = stackFrame.at(0x20), min = stackFrame.at(0x2C);
    for (uint32_t b = 0; b < 0xCu; ++b)
        g.st8(box + b, g.ld8(sphere + b));
    for (uint32_t b = 0; b < 0xCu; ++b)
        g.st8(box + 0xCu + b, g.ld8(box + b));
    f0 = ldf(sphere + 0xCu);
    f3 = sub_s(ldf(box + 0xCu), f0);
    f5 = sub_s(ldf(box + 0x10u), f0);
    f6 = sub_s(ldf(box + 0x14u), f0);
    f4 = add_s(ldf(box), f0);
    f2 = add_s(ldf(box + 4u), f0);
    f1 = add_s(ldf(box + 8u), f0);
    stf(box + 0xCu, f3);
    stf(box + 0x10u, f5);
    stf(box + 0x14u, f6);
    stf(box, f4);
    stf(box + 4u, f2);
    stf(box + 8u, f1);
    for (uint32_t b = 0; b < 0x18u; ++b)
        g.st8(max + b, g.ld8(box + b));

    const uint32_t bottom = stackFrame.at(0x38), topAt = stackFrame.at(0x13C);
    setReg(ctx, 20, bottom);
    g.st32(topAt, bottom + 4u);
    g.st32(bottom, g.ld32(world + 0x1Cu));
    bool planeSeen = false; // a3 holds the box max once a plane node has been looked at
    uint32_t top = bottom + 4u;
    for (;;)
    {
        top -= 4u; // pop
        g.st32(topAt, top);
        while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0)
        {
            planeSeen = true;
            const uint32_t slot = g.ld32(topAt), node = g.ld32(slot), axis = g.ld32(node);
            f1 = ldf(node + 0x14u);
            f0 = ldf(max + axis);
            if (lt_s(f0, f1))
            {
                g.st32(slot, g.ld32(node + 8u));
                continue;
            }
            f1 = ldf(node + 0x10u);
            f0 = ldf(min + axis);
            g.st32(slot, g.ld32(node + 0xCu));
            if (le_s(f0, f1))
            {
                const uint32_t left = g.ld32(node + 8u);
                g.st32(topAt, slot + 4u);
                g.st32(slot + 4u, left);
            }
        }
        const uint32_t sector = g.ld32(g.ld32(topAt));
        // the centre's distance to the sector's box, squared
        auto axisDistance = [&](uint32_t c, uint32_t low, uint32_t high, float &scratch) {
            const float centre = ldf(sphere + c);
            f0 = ldf(sector + low);
            if (lt_s(centre, f0))
                return sub_s(f0, centre);
            scratch = ldf(sector + high);
            f0 = 0.0f;
            if (lt_s(scratch, centre))
                f0 = sub_s(centre, scratch);
            return f0;
        };
        f2 = ldf(sphere);
        f0 = axisDistance(0, 0x54u, 0x48u, f1);
        f4 = mul_s(f0, f0);
        f3 = ldf(sphere + 4u);
        f0 = axisDistance(4, 0x58u, 0x4Cu, f2);
        f2 = ldf(sphere + 8u);
        f0 = mul_s(f0, f0);
        f1 = ldf(sector + 0x5Cu);
        f3 = add_s(f4, f0);
        if (lt_s(f2, f1))
            f0 = sub_s(f1, f2);
        else
        {
            f1 = ldf(sector + 0x50u);
            f0 = 0.0f;
            if (lt_s(f1, f2))
                f0 = sub_s(f2, f1);
        }
        f1 = mul_s(f0, f0);
        f0 = ldf(sphere + 0xCu);
        f1 = add_s(f3, f1);
        f0 = mul_s(f0, f0);
        if (le_s(f1, f0))
        {
            if (planeSeen)
                setReg(ctx, 7, max);
            if (call(rdram, ctx, runtime, callback, {context, sector, data}) == 0)
                return finish(0);
        }
        top = g.ld32(topAt);
        if (!(bottom < top))
            return finish(0);
    }
}
