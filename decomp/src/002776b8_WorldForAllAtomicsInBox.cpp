// 0x2776B8 WorldForAllAtomicsInBox(world, box, callback, data): calls callback(box, sector, atomic, data) (f12 = 0)
// once for every atomic, in the world sectors the box {max +0, min +0xC} reaches, whose bounding sphere
// (0x254CF0, {centre +0, radius +0xC}) comes within the box. The box is copied to the stack and pushed down the
// sector tree from world[0x1C] with a stack of sectors (+0x18 on, top pointer kept in memory at +0x11C): a plane
// node {axis offset +0 (negative for a leaf sector), left +8, right +0xC, right value +0x10, left value +0x14} goes
// left when the box max lies below the left value, right when the box min lies above the right value, else both.
// A sector's atomics are a ring of links {next +0, atomic +8} from sector + 0x38 (current / head kept at +0x120 /
// +0x124); an atomic is skipped when it is 0, its collision flag (byte +2 bit 0) is clear, or its mark (at the
// plugin offset gp-0x7830) already holds this search's number (a counter at RwEngineInstance(gp-0x7834) + 0x730FC8,
// bumped on entry). A callback returning 0 stops. Returns 0.
// PS2RECOMP-QUIRK: the box distance in sub.s / mul.s / add.s / c.lt.s / c.le.s (f0-f4 as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x2776B8, WorldForAllAtomicsInBox, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x1B0);
    const uint32_t world = arg(ctx, 0), box = arg(ctx, 1), callback = arg(ctx, 2), data = arg(ctx, 3);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x190, 17}, {0x170, 19}, {0x160, 20}, {0x150, 21},
                                                             {0x1A0, 16}, {0x180, 18}, {0x140, 22}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x130, 31, false);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x130, 31, false);
        return ret(ctx, 0);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4];

    // this search's number
    const uint32_t counter = g.ld32(reg(ctx, 28) - 0x7834u) + 0x730FC8u;
    const uint32_t search = g.ld32(counter) + 1u;
    g.st32(counter, search);
    setReg(ctx, 17, box);
    setReg(ctx, 19, search);
    setReg(ctx, 20, data);
    setReg(ctx, 21, callback);

    const uint32_t copy = stackFrame.at(0), bottom = stackFrame.at(0x18), topAt = stackFrame.at(0x11C);
    const uint32_t currentAt = stackFrame.at(0x120), headAt = stackFrame.at(0x124);
    for (uint32_t b = 0; b < 0x18u; ++b)
        g.st8(copy + b, g.ld8(box + b));
    g.st32(topAt, bottom + 4u);
    setReg(ctx, 22, bottom);
    g.st32(bottom, g.ld32(world + 0x1Cu));
    while (bottom < g.ld32(topAt))
    {
        g.st32(topAt, g.ld32(topAt) - 4u); // pop
        while (static_cast<int32_t>(g.ld32(g.ld32(g.ld32(topAt)))) >= 0)
        {
            const uint32_t slot = g.ld32(topAt), node = g.ld32(slot), axis = g.ld32(node);
            f1 = ldf(node + 0x14u);
            f0 = ldf(copy + axis);
            if (lt_s(f0, f1))
            {
                g.st32(slot, g.ld32(node + 8u));
                continue;
            }
            f0 = ldf(copy + axis + 0xCu);
            f1 = ldf(node + 0x10u);
            g.st32(slot, g.ld32(node + 0xCu));
            if (le_s(f0, f1))
            {
                g.st32(topAt, slot + 4u);
                g.st32(slot + 4u, g.ld32(node + 8u));
            }
        }
        const uint32_t sector = g.ld32(g.ld32(topAt));
        setReg(ctx, 18, sector);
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
            if (atomic == 0)
                continue;
            const uint32_t mark = atomic + g.ld32(reg(ctx, 28) - 0x7830u);
            if (g.ld32(mark) == search || (g.ld8(atomic + 2u) & 1u) == 0)
                continue;
            g.st32(mark, search);
            const uint32_t sphere = call(rdram, ctx, runtime, 0x254CF0u, {atomic});
            // the centre's distance to the box, squared
            f1 = ldf(sphere);
            f0 = ldf(box + 0xCu);
            if (lt_s(f1, f0))
                f0 = sub_s(f0, f1);
            else
            {
                f2 = ldf(box);
                f0 = 0.0f;
                if (lt_s(f2, f1))
                    f0 = sub_s(f1, f2);
            }
            f4 = mul_s(f0, f0);
            f2 = ldf(sphere + 4u);
            f0 = ldf(box + 0x10u);
            if (lt_s(f2, f0))
                f0 = sub_s(f0, f2);
            else
            {
                f3 = ldf(box + 4u);
                f0 = 0.0f;
                if (lt_s(f3, f2))
                    f0 = sub_s(f2, f3);
            }
            f2 = ldf(sphere + 8u);
            f0 = mul_s(f0, f0);
            f1 = ldf(box + 0x14u);
            f3 = add_s(f4, f0);
            if (lt_s(f2, f1))
                f0 = sub_s(f1, f2);
            else
            {
                f1 = ldf(box + 8u);
                f0 = 0.0f;
                if (lt_s(f1, f2))
                    f0 = sub_s(f2, f1);
            }
            f1 = mul_s(f0, f0);
            f0 = ldf(sphere + 0xCu);
            f0 = mul_s(f0, f0);
            f1 = add_s(f3, f1);
            if (!le_s(f1, f0))
                continue;
            ctx->f[12] = 0.0f;
            if (call(rdram, ctx, runtime, callback, {box, sector, atomic, data}) == 0)
                return finish();
        } while (g.ld32(currentAt) != g.ld32(headAt));
    }
    return finish();
}
