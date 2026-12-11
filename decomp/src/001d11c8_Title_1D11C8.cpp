// 0x1D11C8 Title_1D11C8(i): *0x339B48 = 1; for entry i (300 bytes at *0x339B18, its text at +0x40): mode 1
// (*0x339B30) draws a set text with 0x1D2F30(text, 0x1D2018, 0); mode 2 first fills an empty text from
// 0x313F10(text, 0x6A0CC0, 0x1F3750(table), i + 1) and draws it with 0x1D2F80(text, *0x339B40, *0x339B44, 0x1D2018, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D11C8, Title_1D11C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0);
    const uint32_t off = i * 300u;
    const uint32_t entry = g.ld32(0x339B18u) + off, text = entry + 0x40u;
    const uint32_t mode = g.ld32(0x339B30u);
    g.st32(0x339B48u, 1);
    setReg(ctx, 4, entry);
    setReg(ctx, 5, mode);
    setReg(ctx, 2, mode == 1 ? 1u : 2u);
    if (mode == 1)
    {
        setReg(ctx, 2, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(text)))));
        setReg(ctx, 5, 0x1D0000u);
        if (g.ld8(text) != 0)
            call(rdram, ctx, runtime, 0x1D2F30u, {text, 0x1D2018u, 0});
    }
    else if (mode == 2)
    {
        setReg(ctx, 2, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(text)))));
        setReg(ctx, 4, g.ld32(0x339B18u));
        if (g.ld8(text) == 0)
        {
            const uint32_t name = call(rdram, ctx, runtime, 0x1F3750u, {g.ld32(0x339B18u)});
            call(rdram, ctx, runtime, 0x313F10u, {text, 0x6A0CC0u, name, i + 1u});
        }
        call(rdram, ctx, runtime, 0x1D2F80u,
             {g.ld32(0x339B18u) + off + 0x40u, g.ld32(0x339B40u), g.ld32(0x339B44u), 0x1D2018u, 0});
    }
    retVoid(ctx);
}
