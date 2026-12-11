// 0x1B9DD0 SelectSlot(menu, slot, f12 value): picks a slot of a menu. When the slot is one of the two current ones
// (Global339230 0x1B3888, Global339234 0x1B3898) and the menu isn't open yet (+0x274), it opens it: +0x274 = 1,
// +0x278 / +0x27C cleared, the owner +0x264 told through its vtable (+0x258: halfword +0xF8, method +0xFC, with 0),
// and the handle [0x6B43B8], unless it is [0x701A70] or empty, released (NotifyAndRelease 0x1FF460 on {handle, 0}).
// Otherwise the slot is used (UseSlot_1AE9B0 with menu, slot, f12). Returns what the last call returned, the empty
// handle's 0, or [0x701A70].
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B9DD0, SelectSlot, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), slot = arg(ctx, 1);
    const float value = ctx->f[12];
    const Frame frame(ctx, 0x50);
    const uint32_t sp = frame.at(0);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[17], 16);
    g.stf(frame.at(0x40u), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x30u)), 16);
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x20u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
        ctx->f[20] = g.ldf(frame.at(0x40u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    ctx->f[20] = value;

    const bool current = slot == callAt(0x1B3888u) || slot == callAt(0x1B3898u); // Global339230 / Global339234
    if (!current || g.ld32(menu + 0x274u) != 0)
    {
        setReg(ctx, 4, menu);
        setReg(ctx, 5, slot);
        ctx->f[12] = value;
        return finish(callAt(0x1AE9B0u)); // UseSlot_1AE9B0
    }
    g.st32(menu + 0x278u, 0u);
    g.st32(menu + 0x274u, 1u);
    g.st32(menu + 0x27Cu, 0u);
    const uint32_t owner = g.ld32(menu + 0x264u);
    const uint32_t vtable = g.ld32(owner + 0x258u);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, owner);
    setReg(ctx, 4, owner + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0xF8u)))));
    callAt(g.ld32(vtable + 0xFCu));
    const uint32_t handle = g.ld32(0x6B43B8u), none = g.ld32(0x701A70u);
    if (handle == none)
        return finish(none);
    if (g.ld32(handle) == 0)
        return finish(0u);
    g.st32(sp, handle);
    g.st32(sp + 4u, 0u);
    setReg(ctx, 4, sp);
    return finish(callAt(0x1FF460u)); // NotifyAndRelease
}
