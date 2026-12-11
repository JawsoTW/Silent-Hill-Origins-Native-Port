// 0x277978 WorldForAllAtomicsInSphere(world, sphere, object, callback, data): calls callback(object, sector, atomic,
// data) with f12 = sqrt(distance squared / (r + atomic r) squared) once for every atomic whose bounding sphere
// (0x254CF0) touches the sphere {centre +0, radius +0xC}, in the world sectors whose box {high +0x48, low +0x54} the
// sphere reaches. When object is an atomic (object[0x18] == 5), object[0] (the atomic itself) is skipped. The sphere's
// box (max +0, min +0xC, copied to +0x20) is pushed down the sector tree from world[0x1C] with a stack of sectors (+0x38
// on, top pointer kept in memory at +0x13C) as in 0x2776B8; a sector's atomics are a ring of links {next +0, atomic +8}
// from sector + 0x38 (current / head kept at +0x140 / +0x144); an atomic is skipped when it is 0, the object's atomic,
// already marked with this search's number (counter at RwEngineInstance(gp-0x7834) + 0x730FC8, bumped on entry; mark
// at the plugin offset gp-0x7830), or its collision flag (byte +2 bit 0) is clear. A callback returning 0 stops.
// Returns 0.
// PS2RECOMP-QUIRK: add.s / sub.s / mul.s / div.s / sqrt.s / c.lt.s / c.le.s as in the game (f0-f6, f12).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x277978, WorldForAllAtomicsInSphere, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x200);
    const uint32_t world = arg(ctx, 0), sphere = arg(ctx, 1), object = arg(ctx, 2), callback = arg(ctx, 3);
    const uint32_t data = arg(ctx, 4);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x1B0, 20}, {0x1E0, 17}, {0x1A0, 21}, {0x190, 22},
                                                             {0x1F0, 16}, {0x1D0, 18}, {0x1C0, 19}, {0x180, 23},
                                                             {0x170, 30}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x160, 31, false);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x160, 31, false);
        return ret(ctx, 0);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6];
    setReg(ctx, 20, object);
    setReg(ctx, 17, sphere);
    setReg(ctx, 22, callback);
    setReg(ctx, 21, data);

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
    const uint32_t skip = g.ld32(object + 0x18u) == 5u ? g.ld32(object) : 0u;
    setReg(ctx, 23, skip);
    // this search's number
    const uint32_t counter = g.ld32(reg(ctx, 28) - 0x7834u) + 0x730FC8u;
    const uint32_t search = g.ld32(counter) + 1u;
    setReg(ctx, 19, search);
    g.st32(counter, search);
    for (uint32_t b = 0; b < 0x18u; ++b)
        g.st8(max + b, g.ld8(box + b));

    const uint32_t bottom = stackFrame.at(0x38), topAt = stackFrame.at(0x13C);
    const uint32_t currentAt = stackFrame.at(0x140), headAt = stackFrame.at(0x144), offset = stackFrame.at(0x150);
    g.st32(topAt, bottom + 4u);
    setReg(ctx, 30, bottom);
    g.st32(bottom, g.ld32(world + 0x1Cu));
    while (bottom < g.ld32(topAt))
    {
        g.st32(topAt, g.ld32(topAt) - 4u); // pop
        while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0)
        {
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
                g.st32(topAt, slot + 4u);
                g.st32(slot + 4u, g.ld32(node + 8u));
            }
        }
        const uint32_t sector = g.ld32(g.ld32(topAt));
        setReg(ctx, 18, sector);
        // the centre's distance to the sector's box, squared
        f2 = ldf(sphere);
        f0 = ldf(sector + 0x54u);
        if (lt_s(f2, f0))
            f0 = sub_s(f0, f2);
        else
        {
            f1 = ldf(sector + 0x48u);
            f0 = 0.0f;
            if (lt_s(f1, f2))
                f0 = sub_s(f2, f1);
        }
        f4 = mul_s(f0, f0);
        f3 = ldf(sphere + 4u);
        f0 = ldf(sector + 0x58u);
        if (lt_s(f3, f0))
            f0 = sub_s(f0, f3);
        else
        {
            f2 = ldf(sector + 0x4Cu);
            f0 = 0.0f;
            if (lt_s(f2, f3))
                f0 = sub_s(f3, f2);
        }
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
        if (!le_s(f1, f0))
            continue;
        g.st32(headAt, sector + 0x38u);
        g.st32(currentAt, g.ld32(sector + 0x38u));
        if (g.ld32(currentAt) == g.ld32(headAt))
            continue;
        do
        {
            const uint32_t link = g.ld32(currentAt);
            const uint32_t atomic = g.ld32(link + 8u);
            g.st32(currentAt, g.ld32(link));
            setReg(ctx, 16, atomic);
            if (atomic == 0 || atomic == skip)
                continue;
            const uint32_t mark = atomic + g.ld32(reg(ctx, 28) - 0x7830u);
            if (g.ld32(mark) == search || (g.ld8(atomic + 2u) & 1u) == 0)
                continue;
            g.st32(mark, search);
            const uint32_t bound = call(rdram, ctx, runtime, 0x254CF0u, {atomic});
            f1 = sub_s(ldf(sphere), ldf(bound));
            f2 = ldf(sphere + 4u);
            f3 = ldf(sphere + 8u);
            stf(offset, f1);
            f2 = sub_s(f2, ldf(bound + 4u));
            stf(offset + 4u, f2);
            f3 = sub_s(f3, ldf(bound + 8u));
            stf(offset + 8u, f3);
            f1 = mul_s(f1, f1);
            f2 = mul_s(f2, f2);
            f4 = ldf(bound + 0xCu);
            f0 = ldf(sphere + 0xCu);
            f3 = mul_s(f3, f3);
            f1 = add_s(f1, f2);
            f0 = add_s(f0, f4);
            f1 = add_s(f1, f3);
            f0 = mul_s(f0, f0);
            if (!le_s(f1, f0))
                continue;
            ctx->f[12] = sqrt_s(div_s(f1, f0));
            if (call(rdram, ctx, runtime, callback, {object, sector, atomic, data}) == 0)
                return finish();
        } while (g.ld32(currentAt) != g.ld32(headAt));
    }
    return finish();
}
