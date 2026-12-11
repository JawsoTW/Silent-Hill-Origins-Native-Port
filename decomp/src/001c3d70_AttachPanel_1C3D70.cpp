// 0x1C3D70 AttachPanel(panel, parent): attaches a panel. When its block +0x44 has nothing at +0x21C and the panel has
// +0x270, it only starts the block (Start_1B2920 with the panel's vtable +0x70 / +0x74 answer and parent). Otherwise
// the parent's +0x40 object, when there is one, is told through its vtable (+0x258: +0x30 / +0x34), the panel is
// attached (Attach_1AF120), the block gets +0x158 = the panel's +0x70 / +0x74 answer and +0x154 = +0x260 (when set),
// and the panel's own +0x38 / +0x3C method runs. Returns what the last call returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C3D70, AttachPanel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0), parent = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const int saves[3][2] = {{16, 0x20}, {17, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    // obj's method at vtable (+0x258) slot: this adjusted by the halfword, the function at slot + 4
    const auto method = [&](uint32_t obj, uint32_t slot) {
        const uint32_t vtable = g.ld32(obj + 0x258u);
        setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + slot)))));
        return callAt(g.ld32(vtable + slot + 4u));
    };

    if (g.ld32(g.ld32(panel + 0x44u) + 0x21Cu) == 0 && g.ld32(panel + 0x270u) != 0)
    {
        const uint32_t value = method(panel, 0x70u);
        setReg(ctx, 4, g.ld32(panel + 0x44u));
        setReg(ctx, 5, value);
        setReg(ctx, 6, parent);
        return finish(callAt(0x1B2920u)); // Start_1B2920
    }
    if (parent != 0)
    {
        const uint32_t other = g.ld32(parent + 0x40u);
        setReg(ctx, 5, other);
        if (other != 0)
            method(other, 0x30u);
    }
    setReg(ctx, 4, panel);
    setReg(ctx, 5, parent);
    callAt(0x1AF120u); // Attach_1AF120
    if (g.ld32(panel + 0x44u) != 0)
    {
        const uint32_t value = method(panel, 0x70u);
        g.st32(g.ld32(panel + 0x44u) + 0x158u, value);
        const uint32_t extra = g.ld32(panel + 0x260u);
        if (extra != 0)
            g.st32(g.ld32(panel + 0x44u) + 0x154u, extra);
    }
    return finish(method(panel, 0x38u));
}
