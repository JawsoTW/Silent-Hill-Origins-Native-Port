// 0x22C858 ColorTreeAdd22C858(node, rgba, depth): with a node and depth > 0, the node's sums are cleared
// (0x22B6B8) and each of its 16 children (+0x1C) is visited with the colour moved by one step per bit of the
// child's index (bit 3 to red, 2 green, 1 blue, 0 alpha; the step is 1 << (depth - (global gp-0x7C08 - 7)),
// bytes wrap) and depth - 1; each child that gives a node back is merged into this one (0x22B9B8). At depth 0
// or below the colour is added to the node (0x22B868). Gives the node (0 when there is none).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x22C858, ColorTreeAdd22C858, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    // the game's s0-s6 are kept in the registers too (the callees save them where later reads can see them);
    // the caller's values come back from the frame on return
    struct Restore
    {
        uint8_t *rdram;
        R5900Context *ctx;
        uint32_t base;
        ~Restore()
        {
            static const uint32_t kAt[7] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20};
            for (int i = 0; i < 7; ++i)
                std::memcpy(&ctx->r[16 + i], ps2x_decomp::mem(rdram, base + kAt[i]), 16);
        }
    } restoreSaved{rdram, ctx, frame.at(0)};
    auto keep = [&](int s, uint32_t v) { setReg(ctx, 16 + s, v); };
    const uint32_t node = arg(ctx, 0), rgba = arg(ctx, 1);
    const int32_t depth = static_cast<int32_t>(arg(ctx, 2));
    keep(0, rgba);
    keep(3, node);
    keep(4, static_cast<uint32_t>(depth));
    keep(5, 0);
    if (node == 0)
        return ret(ctx, 0);
    keep(5, node);
    if (depth <= 0)
    {
        call(rdram, ctx, runtime, 0x22B868u, {node, rgba});
        return ret(ctx, node);
    }

    keep(1, 0);
    call(rdram, ctx, runtime, 0x22B6B8u, {node});
    keep(6, static_cast<uint32_t>(depth - 1));
    const uint32_t shifted = frame.at(0);
    for (uint32_t i = 0; i < 16u; ++i)
    {
        keep(1, i);
        keep(2, node + 0x1Cu + 4u * i);
        const uint32_t shift = (static_cast<uint32_t>(depth) - (g.ld32(reg(ctx, 28) - 0x7C08u) - 7u)) & 31u;
        const uint32_t r = g.ld8(rgba) + (((i >> 3) & 1u) << shift);
        const uint32_t gr = g.ld8(rgba + 1u) + (((i >> 2) & 1u) << shift);
        const uint32_t b = g.ld8(rgba + 2u) + (((i >> 1) & 1u) << shift);
        const uint32_t a = g.ld8(rgba + 3u) + ((i & 1u) << shift);
        g.st8(shifted, static_cast<uint8_t>(r));
        g.st8(shifted + 1u, static_cast<uint8_t>(gr));
        g.st8(shifted + 2u, static_cast<uint8_t>(b));
        g.st8(shifted + 3u, static_cast<uint8_t>(a));
        // a3 / t0-t2 hold the moved bytes (a callee's fake sees them)
        const uint32_t child = call(rdram, ctx, runtime, 0x22C858u,
                                    {g.ld32(node + 0x1Cu + 4u * i), shifted, static_cast<uint32_t>(depth - 1), r, a, gr, b});
        if (child != 0)
            call(rdram, ctx, runtime, 0x22B9B8u, {node, node, child});
    }
    return ret(ctx, node);
}
