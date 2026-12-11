// 0x1555B8 RefillStatusSlot(row, forward): after ShiftStatusSlots (0x155420) moves the status row along, fills the
// slot that came free at the end: forward, the item two after the current one (FindCurrentInList48 0x155240; nodes
// {item, next +4, prev +8}) goes to slot 4, else the one two before it to slot 0. Its icon is looked up by name
// ("%s" 0x692938 into a 0x80-byte buffer, FindResource 0x1B44D0) and kept in the first free entry of the five
// {icon +0x4C, used +0x50} pairs (entry -1, the words at +0x44 / +0x48, when none is free, as the game does). Unless
// +0x44 is set, the slot's gauge (+0x88 + 4 slot) becomes 100 for kind (+0x54) 10, else +0x58 / +0x60 * 100.
// Returns the entry used, or 0 when there is no such item.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1555B8, RefillStatusSlot, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t row = arg(ctx, 0);
    const bool forward = reg64(ctx, 5) != 0;
    const Frame frame(ctx, 0x110);
    const uint32_t name = frame.at(0);
    const int saves[8][2] = {{17, 0xE0}, {18, 0xD0}, {16, 0xF0}, {19, 0xC0}, {20, 0xB0}, {21, 0xA0}, {22, 0x90}, {31, 0x80}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x100), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0x100));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { return call(rdram, ctx, runtime, fn, {}); };

    // the item of a node into a slot; returns the entry used
    const auto fill = [&](uint32_t node, uint32_t slot) {
        const uint32_t item = g.ld32(node);
        int32_t entry = -1;
        if (g.ld32(row + 0x50u) == 0)
            entry = 0;
        else
            for (int32_t k = 1; k < 5; ++k)
                if (g.ld32(row + 0x50u + static_cast<uint32_t>(k) * 8u) == 0)
                {
                    entry = k;
                    break;
                }
        setReg(ctx, 4, name);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x80u);
        callAt(0x3124F4u); // memset
        setReg(ctx, 5, 0x692938u);
        setReg(ctx, 4, name);
        setReg(ctx, 6, item);
        callAt(0x313F10u); // sprintf
        setReg(ctx, 4, name);
        const uint32_t icon = callAt(0x1B44D0u); // FindResource_1B44D0
        const uint32_t at = static_cast<uint32_t>(entry) * 8u;
        g.st32(row + 0x4Cu + at, icon);
        g.st32(row + 0x50u + at, 1u);
        if (g.ld32(row + 0x44u) != 0)
            return static_cast<uint32_t>(entry);
        const uint32_t gauge = row + 0x88u + slot * 4u;
        if (g.ld32(item + 0x54u) == 10u)
            g.stf(gauge, 100.0f);
        else
        {
            // PS2RECOMP-QUIRK: cvt.s.w / div.s / mul.s with host float rules
            ctx->f[1] = cvtsw(static_cast<int32_t>(g.ld32(item + 0x60u)));
            ctx->f[0] = mul_s(div_s(cvtsw(static_cast<int32_t>(g.ld32(item + 0x58u))), ctx->f[1]), 100.0f);
            g.stf(gauge, ctx->f[0]);
        }
        return static_cast<uint32_t>(entry);
    };

    if (forward) // the item two after the current one, into slot 4
    {
        const uint32_t current = callAt(0x155240u); // FindCurrentInList48
        uint32_t node = g.ld32(current + 4u);
        if (node == 0)
            return finish(0u);
        ctx->f[20] = 100.0f;
        node = g.ld32(node + 4u);
        if (node == 0)
            return finish(0u);
        return finish(fill(node, 4u));
    }
    setReg(ctx, 4, row);
    const uint32_t current = callAt(0x155240u);
    if (current == 0)
        return finish(0u);
    ctx->f[20] = 100.0f;
    uint32_t node = g.ld32(current + 8u);
    if (node == 0)
        return finish(0u);
    node = g.ld32(node + 8u);
    if (node == 0)
        return finish(0u);
    finish(fill(node, 0u));
}
