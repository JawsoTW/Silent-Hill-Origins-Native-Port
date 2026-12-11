// 0x1CE120 HoldIconResources(menu, hold): holds (hold != 0) or releases (hold == 0) everything an icon menu uses.
// It runs ForEachChild6C_1AF2B8(menu, hold), holds the range +0x260 (Hold_1B6D90), and then looks up each named
// resource (FindResource_1B44D0): +0x290 into +0x294, +0x298 into +0x29C, +0x2F8 into +0x2FC, the five names
// +0x2A0..+0x2B0 into +0x2B4..+0x2C4 and the four names +0x2C8..+0x2D4 into +0x2D8..+0x2E4. Each found resource's
// use count +0x54 goes up by one when holding and down by one when releasing.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CE120, HoldIconResources, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), hold = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    static const struct { int reg; uint32_t at; } saves[] = {{18, 0x40}, {20, 0x20}, {16, 0x60}, {17, 0x50}, {19, 0x30}, {21, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 18, menu);
    setReg(ctx, 20, hold);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    // looks up the name in a0 and stores the resource at slot, counting its use up or down
    const auto take = [&](uint32_t slot) {
        const uint32_t res = callAt(0x1B44D0u); // FindResource_1B44D0
        setReg(ctx, 3, res);
        g.st32(slot, res);
        if (res == 0)
            return;
        uint32_t uses = g.ld32(res + 0x54u);
        uses = hold != 0 ? uses + 1u : uses - 1u;
        setReg(ctx, 2, uses);
        g.st32(res + 0x54u, uses);
    };

    callAt(0x1AF2B8u); // ForEachChild6C_1AF2B8(menu, hold)
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    if (range != 0)
    {
        setReg(ctx, 5, hold);
        callAt(0x1B6D90u); // Hold_1B6D90(range, hold)
    }
    static const uint32_t named[][2] = {{0x290u, 0x294u}, {0x298u, 0x29Cu}, {0x2F8u, 0x2FCu}};
    for (const auto &n : named)
    {
        const uint32_t name = g.ld32(menu + n[0]);
        setReg(ctx, 4, name);
        if (name != 0)
            take(menu + n[1]);
    }
    setReg(ctx, 21, menu + 0x2C8u);
    setReg(ctx, 19, 0xFFFFFFFFu); // five names, counted 4 down to -1
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t name = g.ld32(menu + 0x2A0u + 4u * i);
        setReg(ctx, 2, name);
        setReg(ctx, 4, name);
        if (name != 0)
            take(menu + 0x2B4u + 4u * i);
    }
    setReg(ctx, 16, menu + 0x2C8u + 16u);
    setReg(ctx, 17, menu + 0x2D8u + 16u);
    setReg(ctx, 18, 0xFFFFFFFFu);
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t name = g.ld32(menu + 0x2C8u + 4u * i);
        setReg(ctx, 2, name);
        setReg(ctx, 4, name);
        if (name != 0)
            take(menu + 0x2D8u + 4u * i);
    }

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    ret(ctx, static_cast<uint32_t>(reg64(ctx, 2)));
}
