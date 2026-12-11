// 0x2806F0 SetTextureFilterMode(texture, mode): the texture's sampling record (its plugin slot at the offset in
// gp-0x77E8) is made when missing (free list at *0x67E698, RwEngineInstance +0x118, hint
// 0x30120; cleared, 0x90 bytes; a failure gives 0). A different mode than the record's +0x80 (or mode 0) first
// releases the old setup (0x27F558). Then +0x80 = mode and (jump table 0x6ACCC0) 1: +0x20 = 1; 2: +0x20 = 2;
// 3: +0x20 = 1, +0x60 = 2; 4: +0x20 = 4 and 0x281078(texture, 5, 6); 5: +0x20 = 5; 6: +0x20 = 5, +0x60 = 4 and
// 0x281078(texture, 5, 6). Last the texture's sampling bits are rebuilt (0x281730). Returns the texture.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2806F0, SetTextureFilterMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t texture = arg(ctx, 0), mode = arg(ctx, 1);
    const uint32_t gp = reg(ctx, 28);
    uint32_t record = g.ld32(texture + g.ld32(gp - 0x77E8u));
    if (record == 0)
    {
        setReg(ctx, 3, 0x730000u);
        setReg(ctx, 6, 0x680000u); // the game's lui base for the free list stays in a2
        record = call(rdram, ctx, runtime, g.ld32(kEngine + 0x118u), {g.ld32(0x67E698u), 0x30120u});
        if (record == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x3124F4u, {record, 0, 0x90u});
        g.st32(texture + g.ld32(gp - 0x77E8u), record);
    }
    if (mode == 0 || (g.ld32(record + 0x80u) != 0 && g.ld32(record + 0x80u) != mode))
        call(rdram, ctx, runtime, 0x27F558u, {record});
    g.st32(record + 0x80u, mode);
    switch (mode)
    {
    case 1: g.st32(record + 0x20u, 1); break;
    case 2: g.st32(record + 0x20u, 2); break;
    case 3:
        g.st32(record + 0x60u, 2);
        g.st32(record + 0x20u, 1);
        break;
    case 4:
        g.st32(record + 0x20u, 4);
        call(rdram, ctx, runtime, 0x281078u, {texture, 5, 6});
        break;
    case 5: g.st32(record + 0x20u, 5); break;
    case 6:
        g.st32(record + 0x60u, 4);
        g.st32(record + 0x20u, 5);
        call(rdram, ctx, runtime, 0x281078u, {texture, 5, 6});
        break;
    default: break;
    }
    call(rdram, ctx, runtime, 0x281730u, {texture});
    return ret(ctx, texture);
}
