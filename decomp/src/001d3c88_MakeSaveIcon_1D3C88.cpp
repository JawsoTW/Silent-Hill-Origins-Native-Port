// 0x1D3C88 MakeSaveIcon_1D3C88(save, info): opens the save directory (0x2053E8 with the name at 0x6A1078 and
// save +0x18, result to +0x14) and builds the 0x3C4-byte icon header (0x2023C0, at +0x10, cleared by 0x3124F4):
// the magic word from 0x6A1088, the title formatted from 0x1D2DB8's value and info +0xC (format 0x6A1090) with its
// first line break turned into a space and its position (in 2-byte characters, 0x20 without one) at +0x6, the
// title converted to +0xC0 (0x2F0950), +0xC = 0, the background colours / light directions / light colours copied
// from 0x339BC0 (0x40 bytes), 0x339C00 and 0x339C30 (0x30 bytes each) to +0x10, the ambient colour (0.5, 0.5, 0.5, 0)
// to +0xB0, and the icon file name at *0x339B84 copied to +0x104, +0x144 and +0x184.
// The function list runs this entry on into the next functions; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D3C88, MakeSaveIcon_1D3C88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t save = arg(ctx, 0), info = arg(ctx, 1);
    Frame f(ctx, 0x190);
    {
        uint64_t q[14];
        std::memcpy(q, &ctx->r[16], 112);
        const uint32_t slots[7] = {0x180u, 0x170u, 0x160u, 0x150u, 0x140u, 0x130u, 0x120u}; // s0 .. s6
        for (uint32_t k = 0; k < 7; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x110u), reg64(ctx, 31));
    }
    g.st32(save + 0x14u, call(rdram, ctx, runtime, 0x2053E8u, {0x6A1078u, save + 0x18u, 0}));
    const uint32_t made = call(rdram, ctx, runtime, 0x2023C0u, {0x3C4u, 2});
    g.st32(save + 0x10u, made);
    call(rdram, ctx, runtime, 0x3124F4u, {made, 0, 0x3C4u});
    g.st32(g.ld32(save + 0x10u), g.ld32(0x6A1088u));
    const uint32_t value = call(rdram, ctx, runtime, 0x1D2DB8u, {g.ld32(save + 0x10u)});
    const uint32_t title = f.at(0);
    call(rdram, ctx, runtime, 0x313F10u, {title, 0x6A1090u, value, info + 0xCu});
    g.st16(g.ld32(save + 0x10u) + 6u, 0x20u);
    for (uint32_t i = 0;; ++i)
    {
        const uint8_t c = g.ld8(title + i);
        if (c == 0)
            break;
        if (c == '\n')
        {
            g.st8(title + i, ' ');
            g.st16(g.ld32(save + 0x10u) + 6u, i * 2u); // the line break, in 2-byte characters
            break;
        }
    }
    call(rdram, ctx, runtime, 0x2F0950u, {g.ld32(save + 0x10u) + 0xC0u, title});
    g.st32(g.ld32(save + 0x10u) + 0xCu, 0);
    {
        const uint32_t icon = g.ld32(save + 0x10u);
        for (uint32_t k = 0; k < 0x40u; k += 8)
            g.st64(icon + 0x10u + k, g.ld64(0x339BC0u + k));
    }
    {
        const uint32_t icon = g.ld32(save + 0x10u);
        for (uint32_t k = 0; k < 0x30u; k += 8)
            g.st64(icon + 0x50u + k, g.ld64(0x339C00u + k));
    }
    {
        const uint32_t icon = g.ld32(save + 0x10u);
        for (uint32_t k = 0; k < 0x30u; k += 8)
            g.st64(icon + 0x80u + k, g.ld64(0x339C30u + k));
    }
    {
        const uint32_t icon = g.ld32(save + 0x10u);
        const uint32_t ambient = f.at(0x100u);
        g.stf(ambient + 8u, 0.5f);
        g.stf(ambient + 0u, 0.5f);
        g.stf(ambient + 4u, 0.5f);
        g.st32(ambient + 0xCu, 0);
        g.st64(icon + 0xB0u, g.ld64(ambient));
        g.st64(icon + 0xB8u, g.ld64(ambient + 8u));
    }
    setReg(ctx, 6, 0x339C30u); // a2 keeps the last copy's source
    for (const uint32_t at : {0x104u, 0x144u, 0x184u})
        call(rdram, ctx, runtime, 0x3129C8u, {g.ld32(save + 0x10u) + at, g.ld32(0x339B84u)});
    retVoid(ctx); // v0 is what the last call left
}
