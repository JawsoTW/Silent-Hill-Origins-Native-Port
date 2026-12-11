// 0x1069B8 StopEntry_1069B8(obj): stops the running entry +0x4BC (when not -1 and +0x4B8 is set): its
// player p = entry->+0x6C (entry i at obj + 4 + i * 0x78) gets func_27F1C0 (0x27F1C0)(p, 0, 0), func_27EBF0
// (0x27EBF0)(p, 0), p->+0x48 = the word +8 of p's plugin block (offset *0x6B386C) which is cleared; when p->+0x18 is
// set: the func_27E428 (0x27E428)(it) words at func_27F108 (0x27F108)(p) cleared, and its +0x58 released
// (func_24CD58 (0x24CD58)) and cleared; func_105B48 (0x105B48)(p); +0x4B8 = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1069B8, StopEntry_1069B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t index = g.ld32(obj + 0x4BC);
    setReg(ctx, 2, 0xFFFFFFFFu);
    if (index == 0xFFFFFFFFu)
    {
        g.st32(obj + 0x4B8, 0);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x78);
    if (g.ld32(obj + 0x4B8) == 0)
    {
        g.st32(obj + 0x4B8, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t entry = obj + index * 0x78 + 4;
    const uint32_t p = g.ld32(entry + 0x6C);
    setReg(ctx, 2, entry);
    if (p == 0)
    {
        g.st32(obj + 0x4B8, 0);
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x27F1C0u, {p, 0, 0});
    call(rdram, ctx, runtime, 0x27EBF0u, {p, 0});
    const uint32_t block = p + g.ld32(0x6B386Cu);
    g.st32(p + 0x48, g.ld32(block + 8));
    g.st32(block + 8, 0);
    const uint32_t s = g.ld32(p + 0x18);
    if (s != 0)
    {
        const uint32_t count = call(rdram, ctx, runtime, 0x27E428u, {s});
        const uint32_t words = call(rdram, ctx, runtime, 0x27F108u, {p});
        for (uint32_t i = 0; i < count; ++i)
            g.st32(words + i * 4, 0);
        if (g.ld32(s + 0x58) != 0)
        {
            call(rdram, ctx, runtime, 0x24CD58u, {g.ld32(s + 0x58)});
            g.st32(s + 0x58, 0);
        }
    }
    call(rdram, ctx, runtime, 0x105B48u, {p});
    g.st32(obj + 0x4B8, 0);
    retVoid(ctx);
}
