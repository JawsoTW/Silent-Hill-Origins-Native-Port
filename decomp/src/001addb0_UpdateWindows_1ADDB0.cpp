// 0x1ADDB0 UpdateWindows_1ADDB0(f12 dt): steps each window in the list at 0x6F8610 (+0 count, +4 first, +8 last;
// links +0 next, +4 back) with 0x1AD328(window, f12 = dt); one that returns 0 is closed: 0x1AE268(w, w + 0x30),
// 0x1AE2A0(w), unlinked, the count goes down (an empty list clears *0x3390D8) and 0x2022E0(w) frees it. Then reads
// the buttons (0x1FF460(&{*0x6CBDA8, 0}) unless that is the null source *0x701A70 or empty), keeps them in *0x3390DC
// and for the newly pressed ones acts on the first window: 1 / 2 move its choice +0xC0 back / on by one, wrapping in
// its count +0xBC (when there are 2 or more), and clear +0xC; 0x20 = 0x1AD480(w), 0x10 = 0x1AD510(w). Finally
// 0x1D1890(0, f12 = dt) (the new buttons instead of 0 when the list is empty).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ADDB0, UpdateWindows_1ADDB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float dt = ctx->f[12];
    Frame f(ctx, 0xA0);
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t offs[7] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
        g.stf(f.at(0x90u), ctx->f[20]);
    }
    const uint32_t list = 0x6F8610u;
    for (uint32_t w = g.ld32(list + 4u), next; w != 0; w = next)
    {
        next = g.ld32(w);
        ctx->f[12] = dt;
        if (call(rdram, ctx, runtime, 0x1AD328u, {w}) != 0)
            continue;
        call(rdram, ctx, runtime, 0x1AE268u, {w, w + 0x30u});
        call(rdram, ctx, runtime, 0x1AE2A0u, {w});
        const uint32_t back = g.ld32(w + 4u);
        if (back == 0)
            g.st32(list + 4u, g.ld32(w));
        else
            g.st32(back, g.ld32(w));
        const uint32_t after = g.ld32(w);
        if (after == 0)
            g.st32(list + 8u, g.ld32(w + 4u));
        else
            g.st32(after + 4u, g.ld32(w + 4u));
        g.st32(list, g.ld32(list) - 1u);
        if (g.ld32(list + 4u) == 0)
            g.st32(0x3390D8u, 0);
        call(rdram, ctx, runtime, 0x2022E0u, {w});
    }
    const uint32_t pad = f.at(0), source = g.ld32(0x6CBDA8u);
    g.st32(pad, source);
    g.st32(pad + 4u, 0);
    if (source != g.ld32(0x701A70u) && g.ld32(source) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {pad});
    const uint32_t held = g.ld32(pad + 4u);
    const uint32_t pressed = held & ~g.ld32(0x3390DCu);
    g.st32(0x3390DCu, held);
    const uint32_t first = g.ld32(list + 4u);
    if (first != 0)
    {
        auto step = [&](uint32_t delta)
        {
            const uint32_t count = g.ld32(first + 0xBCu);
            if (static_cast<int32_t>(count) < 2)
                return;
            const uint32_t moved = g.ld32(first + 0xC0u) + delta;
            g.st32(first + 0xC0u, moved);
            g.st32(first + 0xCu, 0);
            g.st32(first + 0xC0u, moved % count);
        };
        if (pressed & 1u)
            step(0xFFFFFFFFu);
        if (pressed & 2u)
            step(1u);
        if (pressed & 0x20u)
            call(rdram, ctx, runtime, 0x1AD480u, {first});
        if (pressed & 0x10u)
            call(rdram, ctx, runtime, 0x1AD510u, {first});
    }
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x1D1890u, {first != 0 ? 0u : pressed}); // with no window the game passes the buttons
    retVoid(ctx);
}
