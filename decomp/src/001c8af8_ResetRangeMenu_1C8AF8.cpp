// 0x1C8AF8 ResetRangeMenu(menu): resets a range menu. After UpdateFlag14From17E428 (0x1AEF80) its range +0x264, when
// set, goes to the middle (SetRange256Mid 0x1B6DF0). The block +0x44 has +0x1E0..+0x1EC, +0xF4, +0x2C, +0x1D0,
// +0x1F8, +0x1FC, +0x1D8 and +0x1DC cleared, and the eight texts +0x280..+0x28C / +0x3E0..+0x3EC are sent to it
// (SendTo_1B25F0) with the answers kept in +0x290..+0x29C / +0x3F0, +0x3F8, +0x3FC, +0x3F4. Then Reset_1C8C20 and
// SetPartsState_1C9A28 (with +0x274), whose answer it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C8AF8, ResetRangeMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    callAt(0x1AEF80u); // UpdateFlag14From17E428 (menu)
    const uint32_t range = g.ld32(menu + 0x264u);
    setReg(ctx, 4, range);
    setReg(ctx, 5, 4u);
    if (range != 0)
        callAt(0x1B6DF0u); // SetRange256Mid
    for (uint32_t i = 4; i < 8u; ++i)
        g.st32(g.ld32(menu + 0x44u) + 4u * i + 0x1D0u, 0u);
    for (uint32_t off : {0xF4u, 0x2Cu, 0x1D0u, 0x1F8u, 0x1FCu, 0x1D8u, 0x1DCu})
        g.st32(g.ld32(menu + 0x44u) + off, 0u);
    const uint32_t texts[8][2] = {{0x280u, 0x290u}, {0x284u, 0x294u}, {0x288u, 0x298u}, {0x28Cu, 0x29Cu},
                                  {0x3E0u, 0x3F0u}, {0x3E4u, 0x3F8u}, {0x3E8u, 0x3FCu}, {0x3ECu, 0x3F4u}};
    for (const auto &t : texts)
    {
        setReg(ctx, 4, g.ld32(menu + 0x44u));
        setReg(ctx, 5, g.ld32(menu + t[0]));
        g.st32(menu + t[1], callAt(0x1B25F0u)); // SendTo_1B25F0
    }
    setReg(ctx, 4, menu);
    callAt(0x1C8C20u); // Reset_1C8C20
    setReg(ctx, 4, menu);
    setReg(ctx, 5, g.ld32(menu + 0x274u));
    return finish(callAt(0x1C9A28u)); // SetPartsState_1C9A28
}
