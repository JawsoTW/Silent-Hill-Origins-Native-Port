// 0x11A0E8 BuildSplineTangents_11A0E8(obj): gathers the path's nodes (the first through the handle +0xA0, each next
// through its handle +0x54, NotifyAndRelease_1FF460 (0x1FF460) into the 2nd word of a {handle, 0} pair; at most 50)
// on
// the stack, then gives each node i two tangents from its neighbours' frames (+0x40; the previous and next node, held
// at the ends): the position (+0x40) difference made unit length (Vec3Normalize_24EA20 (0x24EA20)) into +0x68 and
// +0x74, and the +0x30 difference into +0x80 and +0x8C. Last, for each pair of nodes i, i + 1 the outgoing tangents
// of
// i (+0x74, +0x8C) and the incoming ones of i + 1 (+0x68, +0x80) are scaled by the distances between them
// (Vec3Length_24EAA0 (0x24EAA0)).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11A0E8, BuildSplineTangents_11A0E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x180);
    const uint32_t list = frame.at(0), firstPair = frame.at(0xD0), pair = frame.at(0xE0), dir = frame.at(0xF0);
    const uint32_t kNone = 0x701A70u; // the empty handle
    // the node the handle names, through the pair at `at`
    auto follow = [&](uint32_t at, uint32_t handle) {
        g.st32(at + 0, handle);
        g.st32(at + 4, 0);
        if (handle != g.ld32(kNone) && g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {at});
        return g.ld32(at + 4);
    };
    int32_t count = 0;
    uint32_t node = follow(firstPair, g.ld32(obj + 0xA0));
    bool roomLeft = true;
    if (node != 0)
    {
        g.st32(list, node);
        for (;;)
        {
            ++count;
            node = follow(pair, g.ld32(node + 0x54));
            if (node == 0)
                break;
            roomLeft = count < 50;
            if (!roomLeft)
                break;
            g.st32(list + 4 * count, node);
        }
    }
    const int32_t last = count - 1;
    auto at = [&](int32_t i) { return g.ld32(list + 4 * i); };
    // to - from of a frame vector, into v
    auto diff = [&](uint32_t v, uint32_t to, uint32_t from, uint32_t offset) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_SUB_S(g.ldf(g.ld32(to + 0x40) + offset + o), g.ldf(g.ld32(from + 0x40) + offset + o)));
    };
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    for (int32_t i = 0; i < count; ++i)
    {
        const int32_t next = i + 1 < count ? i + 1 : last;
        const int32_t prev = i - 1 > -1 ? i - 1 : 0;
        diff(dir, at(next), at(prev), 0x40);
        call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
        copy3(at(i) + 0x68, dir);
        copy3(at(i) + 0x74, dir);
        setReg64(ctx, 7, g.ld64(dir)); // a3: left by the copy
        diff(dir, at(next), at(prev), 0x30);
        call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
        copy3(at(i) + 0x80, dir);
        copy3(at(i) + 0x8C, dir);
        setReg64(ctx, 6, g.ld64(dir)); // a2 / a3: left by the copy
        setReg(ctx, 7, g.ld32(dir + 8));
    }
    if (last <= 0)
    {
        ret(ctx, count == 0 ? 1u : at(0)); // v0: left (the room check, or the node)
        return;
    }
    // scales v (12 bytes) by k
    auto scale = [&](uint32_t v, float k) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), k));
    };
    for (int32_t i = 0; i < last; ++i)
    {
        const int32_t next = i + 1;
        diff(pair, at(next), at(i), 0x40);
        setReg(ctx, 5, g.ld32(at(i) + 0x40)); // a1: left
        call(rdram, ctx, runtime, 0x24EAA0u, {pair});
        const float span = ctx->f[0];
        scale(at(i) + 0x74, span);
        scale(at(next) + 0x68, span);
        diff(pair, at(next), at(i), 0x30);
        setReg(ctx, 5, g.ld32(at(i) + 0x40));
        call(rdram, ctx, runtime, 0x24EAA0u, {pair});
        const float span2 = ctx->f[0];
        scale(at(i) + 0x8C, span2);
        scale(at(next) + 0x80, span2);
    }
    ret(ctx, 0);
}
