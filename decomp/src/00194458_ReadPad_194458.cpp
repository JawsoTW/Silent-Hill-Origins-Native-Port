// 0x194458 ReadPad_194458(pad): when func_192738 (0x192738)(0, 0) says the port is there and ReadPortSlotData
// (0x293E18)(0, 0, pad + 0x48) reads something, the buttons +0x44 = ~(byte +0x4A << 8 | byte +0x4B) & 0xFFFF;
// otherwise the buttons are 0 and the four sticks +0x4C..+0x4F are centred (0x80). With Get33EAEC (0x1F37C0)() set,
// the buttons 0x20 and 0x40 are swapped.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x194458, ReadPad_194458, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pad = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    call(rdram, ctx, runtime, 0x192738u, {0, 0});
    bool read = false;
    if (reg64(ctx, 2) != 0)
    {
        call(rdram, ctx, runtime, 0x293E18u, {0, 0, pad + 0x48});
        read = static_cast<int32_t>(reg(ctx, 2)) > 0;
    }
    if (read)
    {
        g.st32(pad + 0x44, ((static_cast<uint32_t>(g.ld8(pad + 0x4A)) << 8) | g.ld8(pad + 0x4B)) ^ 0xFFFFu);
    }
    else
    {
        g.st32(pad + 0x44, 0);
        for (const uint32_t stick : {0x4Fu, 0x4Cu, 0x4Du, 0x4Eu})
            g.st8(pad + stick, 0x80);
    }
    call(rdram, ctx, runtime, 0x1F37C0u);
    if (reg64(ctx, 2) == 0)
        return retVoid(ctx);
    const uint32_t buttons = g.ld32(pad + 0x44);
    if ((buttons & 0x60) == 0)
        return ret(ctx, 0u);
    uint32_t swapped = buttons & 0xFFFFFF9Fu;
    g.st32(pad + 0x44, swapped);
    if (buttons & 0x20)
        g.st32(pad + 0x44, swapped | 0x40);
    if ((buttons & 0x40) == 0)
        return ret(ctx, 0u);
    swapped = g.ld32(pad + 0x44) | 0x20;
    g.st32(pad + 0x44, swapped);
    ret(ctx, swapped);
}
