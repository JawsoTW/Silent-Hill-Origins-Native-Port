// 0x1C5480 ResetSwitchPanel(panel): resets a switch panel. Clears +0x20 and syncs the switches (SyncSwitches_1C5728).
// With a sub-object +0x3CC it calls the sub-object's method at vtable +0x40 / +0x44 when +0x3C0 is set, else the one
// at +0x48 / +0x4C (this adjusted by the vtable's halfword). Then the switch block +0x44 gets the words +0x1E0..+0x1EC,
// +0xF4 and +0x2C set to 1, and either its 0x40 bytes at +0xF8 filled with 1 (memset 0x3124F4, when +0x3C0 is set) or
// its +0x1D0 set to 1. Returns what memset returned, or the block.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C5480, ResetSwitchPanel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    g.st32(panel + 0x20u, 0u);
    callAt(0x1C5728u); // SyncSwitches_1C5728 (panel)
    const uint32_t sub = g.ld32(panel + 0x3CCu);
    if (sub != 0)
    {
        const uint32_t vtable = g.ld32(sub + 0x34u);
        const uint32_t slot = g.ld32(panel + 0x3C0u) != 0 ? 0x40u : 0x48u;
        const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + slot));
        setReg(ctx, 5, sub);
        setReg(ctx, 4, sub + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
        callAt(g.ld32(vtable + slot + 4u));
    }
    setReg(ctx, 6, 1u);
    for (uint32_t i = 4; i < 8u; ++i)
        g.st32(g.ld32(panel + 0x44u) + 4u * i + 0x1D0u, 1u);
    g.st32(g.ld32(panel + 0x44u) + 0xF4u, 1u);
    g.st32(g.ld32(panel + 0x44u) + 0x2Cu, 1u);
    if (g.ld32(panel + 0x3C0u) != 0)
    {
        setReg(ctx, 5, 1u);
        setReg(ctx, 6, 0x40u);
        setReg(ctx, 4, g.ld32(panel + 0x44u) + 0xF8u);
        return finish(callAt(0x3124F4u)); // memset
    }
    const uint32_t block = g.ld32(panel + 0x44u);
    g.st32(block + 0x1D0u, 1u);
    return finish(block);
}
