// 0x133BB0 Reset_133BB0(obj): resets the player-like obj for a new start. Reset_125690 (0x125690) and obj's method
// +0x78 come first; then messages go out through NotifyAndRelease_1FF460 (0x1FF460) to the live handles at 0x6B44C8
// (with the method's answer), 0x6B46A0 (obj), 0x6B4768 and 0x6B4778 (obj's +0xC4), 0x6B4720 or 0x6B4728 (by +0x1524)
// and
// 0x6CBD90 (0), with Flicker_133238 (0x133238) set to (0, 0) after the first. The two arrays at 0x338378 / 0x33837C
// are
// freed (OperatorDeleteArray_202350 (0x202350)) and the four words at 0x338370 cleared, the model's atomics walked
// (RpClumpForAllAtomics_255168 (0x255168) with 0x12C100). The block at +0x16C0 is flushed and set up again
// (Flush_14D308 (0x14D308), PrepareAndApply_14D2C0 (0x14D2C0); with 0x3384D8 = 1 first SelectItem_18F520 (0x18F520)
// of
// the menu at 0x338B2C and no item, else the menu's +0x6C), then obj's method +0xC8. The element arrays +0x1AA0 /
// +0x1AA4
// are made when missing (CreateElementArray_276380 (0x276380) from +0xF0), +0xEAC gets CallOnField24_167198
// (0x167198), and the three named slots +0x15D8, +0x15D0, +0x15E8 are added to +0x320 (GetOrAddNamedSlot1_19FF28
// (0x19FF28)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x133BB0, Reset_133BB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t first = frame.at(0), msg = frame.at(0x10);
    const uint32_t kNone = 0x701A70u; // the empty handle
    call(rdram, ctx, runtime, 0x125690u, {obj});
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x78));
    const uint32_t method = g.ld32(vtable + 0x7C);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    const uint32_t answer = reg(ctx, 2);
    const uint32_t h1 = g.ld32(0x6B44C8u);
    setReg(ctx, 5, h1);
    g.st32(first + 4, answer);
    g.st32(first, h1);
    if (h1 != g.ld32(kNone) && g.ld32(h1) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {first});
    ctx->f[12] = 0.0f;
    ctx->f[13] = 0.0f;
    call(rdram, ctx, runtime, 0x133238u, {obj});
    const uint32_t h2 = g.ld32(0x6B46A0u);
    if (h2 != g.ld32(kNone) && g.ld32(h2) != 0)
    {
        g.st32(msg, h2);
        g.st32(msg + 4, obj);
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    }
    const uint32_t h3 = g.ld32(0x6B4768u);
    setReg(ctx, 5, g.ld32(obj + 0xC4));
    if (h3 != g.ld32(kNone) && g.ld32(h3) != 0)
    {
        g.st32(msg, h3);
        g.st32(msg + 4, g.ld32(obj + 0xC4));
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    }
    const uint32_t h4 = g.ld32(0x6B4778u);
    setReg(ctx, 5, g.ld32(obj + 0xC4));
    if (h4 != g.ld32(kNone) && g.ld32(h4) != 0)
    {
        g.st32(msg, h4);
        g.st32(msg + 4, g.ld32(obj + 0xC4));
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    }
    const uint32_t model = g.ld32(obj + 0xC4);
    if (g.ld32(0x338378u) != 0)
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(0x338378u)});
    if (g.ld32(0x33837Cu) != 0)
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(0x33837Cu)});
    g.st32(0x338370u, 0);
    g.st32(0x338378u, 0);
    g.st32(0x33837Cu, 0);
    g.st32(0x338374u, 0);
    call(rdram, ctx, runtime, 0x255168u, {model, 0x12C100u, 0});
    const uint32_t h5 = g.ld32(g.ld32(obj + 0x1524) != 0 ? 0x6B4720u : 0x6B4728u);
    if (h5 != g.ld32(kNone) && g.ld32(h5) != 0)
    {
        g.st32(msg, h5);
        g.st32(msg + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    }
    const uint32_t h6 = g.ld32(0x6CBD90u);
    setReg(ctx, 5, h6);
    if (h6 != g.ld32(kNone) && g.ld32(h6) != 0)
    {
        g.st32(msg, h6);
        g.st32(msg + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    }
    const uint32_t block = obj + 0x16C0;
    if (g.ld32(0x3384D8u) != 1)
    {
        const uint32_t item = g.ld32(g.ld32(0x338B2Cu) + 0x6C);
        call(rdram, ctx, runtime, 0x14D308u, {block});
        call(rdram, ctx, runtime, 0x14D2C0u, {block, obj, item});
    }
    else
    {
        call(rdram, ctx, runtime, 0x18F520u, {g.ld32(0x338B2Cu), 0});
        call(rdram, ctx, runtime, 0x14D308u, {block});
        call(rdram, ctx, runtime, 0x14D2C0u, {block, obj, 0});
    }
    const uint32_t vtable2 = g.ld32(obj + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0xC8));
    const uint32_t method2 = g.ld32(vtable2 + 0xCC);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {obj + delta2});
    for (uint32_t at : {0x1AA0u, 0x1AA4u})
    {
        if (g.ld32(obj + at) != 0)
            continue;
        const uint32_t source = g.ld32(obj + 0xF0);
        if (source == 0)
            continue;
        const uint32_t count = g.ld32(g.ld32(source + 0x20) + 0x20);
        g.st32(obj + at, call(rdram, ctx, runtime, 0x276380u, {g.ld32(source + 4), count}));
    }
    if (g.ld32(obj + 0xEAC) != 0)
        call(rdram, ctx, runtime, 0x167198u, {g.ld32(obj + 0xEAC)});
    for (uint32_t name : {0x15D8u, 0x15D0u, 0x15E8u})
        call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + name, 0});
    retVoid(ctx);
}
