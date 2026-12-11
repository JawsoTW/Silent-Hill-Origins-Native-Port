// 0x1B8D00 HandleDialMessage_1B8D00(obj, msg): messages 6 / 7 turn the setting +0x264 down / up (within 1 ..
// +0x260, only while +0x2A0 is set) and refresh it through the object's table +0x258 (methods at +0x118, +0x110,
// +0x120, then +0x128 with 2 / 3), then release the entry *0x6B43A0 / *0x6B43A8 (0x1FF460) unless it is the one
// at *0x701A70 or not in use. Message 4 takes the value at the tail of the history list +0x318 (count, head +4, tail
// +8; nodes: value, next, prev) back: +0x314 = old +0x26C, +0x26C = that value, +0x32C -= 11, unlinks and frees
// (0x2022E0) the first node holding it, then calls +0x128 with 0. Message 5 (while +0x314 is set) pushes +0x26C on
// the tail (a 0xC-byte node from 0x202160), puts +0x314 back into +0x26C, +0x32C += 11 and calls +0x128 with 1.
// Anything else, or a message that does not apply, goes to the base handler 0x1AE9B0.
// The function list runs this entry on into the next functions; only this first function is written here.
// a method of the object's table: this-adjustment (halfword) at slot, function at slot + 4
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B8D00, HandleDialMessage_1B8D00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    Frame f(ctx, 0x60);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x50u), q[0]);
        g.st64(f.at(0x58u), q[1]);
        g.st64(f.at(0x40u), q[2]);
        g.st64(f.at(0x48u), q[3]);
        g.st64(f.at(0x30u), q[4]);
        g.st64(f.at(0x38u), q[5]);
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    auto method = [&](uint32_t slot, bool setA1, uint32_t a1)
    {
        const uint32_t table = g.ld32(obj + 0x258u);
        const int16_t adjust = static_cast<int16_t>(g.ld16(table + slot));
        const uint32_t fn = g.ld32(table + slot + 4u);
        if (setA1)
            setReg(ctx, 5, a1);
        call(rdram, ctx, runtime, fn, {obj + static_cast<uint32_t>(static_cast<int32_t>(adjust))});
    };
    auto refresh = [&](uint32_t step, uint32_t entryAt)
    {
        const uint32_t table = g.ld32(obj + 0x258u);
        method(0x118u, true, g.ld32(table + 0x11Cu)); // a1 keeps the function's address
        method(0x110u, false, 0);
        method(0x120u, false, 0);
        method(0x128u, true, step);
        const uint32_t entry = g.ld32(entryAt);
        const uint32_t current = g.ld32(0x701A70u);
        if (entry == current)
        {
            setReg(ctx, 2, current);
            return;
        }
        if (g.ld32(entry) == 0)
        {
            setReg(ctx, 2, 0);
            return;
        }
        g.st32(f.at(0x0u), entry);
        g.st32(f.at(0x4u), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0x0u)});
    };
    const uint32_t history = obj + 0x318u;
    if (msg == 6 && g.ld32(obj + 0x2A0u) != 0 && !(static_cast<int32_t>(g.ld32(obj + 0x264u)) < 2))
    {
        g.st32(obj + 0x264u, g.ld32(obj + 0x264u) - 1u);
        refresh(2, 0x6B43A0u);
    }
    else if (msg == 7 && g.ld32(obj + 0x2A0u) != 0 &&
             static_cast<int32_t>(g.ld32(obj + 0x264u)) < static_cast<int32_t>(g.ld32(obj + 0x260u)))
    {
        g.st32(obj + 0x264u, g.ld32(obj + 0x264u) + 1u);
        refresh(3, 0x6B43A8u);
    }
    else if (msg == 4 && g.ld32(history + 0x0u) != 0 && g.ld32(g.ld32(history + 0x8u)) != 0)
    {
        const uint32_t value = g.ld32(g.ld32(history + 0x8u));
        g.st32(f.at(0x10u), value);
        const uint32_t adjust = g.ld32(obj + 0x32Cu) - 0xBu, previous = g.ld32(obj + 0x26Cu);
        g.st32(obj + 0x26Cu, value);
        g.st32(obj + 0x314u, previous);
        g.st32(obj + 0x32Cu, adjust);
        uint32_t node = g.ld32(history + 0x4u);
        while (node != 0 && g.ld32(node) != value)
            node = g.ld32(node + 0x4u);
        if (node != 0)
        {
            const uint32_t prev = g.ld32(node + 0x8u), next = g.ld32(node + 0x4u);
            if (prev == 0)
                g.st32(history + 0x4u, next);
            else
                g.st32(prev + 0x4u, next);
            const uint32_t after = g.ld32(node + 0x4u), before = g.ld32(node + 0x8u);
            if (after == 0)
                g.st32(history + 0x8u, before);
            else
                g.st32(after + 0x8u, before);
            setReg(ctx, 6, value); // a2 keeps the value
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            g.st32(history + 0x0u, g.ld32(history + 0x0u) - 1u);
        }
        else
            setReg(ctx, 6, value);
        method(0x128u, true, 0);
    }
    else if (msg == 5 && g.ld32(obj + 0x314u) != 0)
    {
        const uint32_t value = g.ld32(obj + 0x26Cu);
        const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xCu});
        g.st32(node + 0x0u, value);
        const uint32_t tail = g.ld32(history + 0x8u);
        g.st32(node + 0x4u, 0);
        g.st32(node + 0x8u, tail);
        if (const uint32_t t = g.ld32(history + 0x8u); t != 0)
            g.st32(t + 0x4u, node);
        if (g.ld32(history + 0x4u) == 0)
            g.st32(history + 0x4u, node);
        g.st32(history + 0x8u, node);
        const uint32_t count = g.ld32(history + 0x0u), adjust = g.ld32(obj + 0x32Cu), saved = g.ld32(obj + 0x314u);
        g.st32(history + 0x0u, count + 1u);
        g.st32(obj + 0x26Cu, saved);
        g.st32(obj + 0x32Cu, adjust + 0xBu);
        method(0x128u, true, 1);
    }
    else
    {
        if (msg == 4 && g.ld32(history + 0x0u) != 0)
        {
            const uint32_t value = g.ld32(g.ld32(history + 0x8u)); // 0 here
            g.st32(f.at(0x10u), value);
            setReg(ctx, 6, value);
        }
        call(rdram, ctx, runtime, 0x1AE9B0u, {obj});
    }
    retVoid(ctx); // v0 is what the last call or check left
}
