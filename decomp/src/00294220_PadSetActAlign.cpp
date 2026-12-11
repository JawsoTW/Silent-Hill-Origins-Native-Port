// 0x294220 PadSetActAlign(port, slot, align) (pad library): 0 unless the pad's state (0x293CC0 copies its data block
// to the stack; byte +0x72) is 1; else copies the 6 actuator bytes to +0xC of the slot's command block (+4 of the
// entry 0x707690 + port * 0x70 + slot * 0x1C), sets its +4 = 1 and +8 = 6, and sends it (0x2939C0); returns 1 when
// that gives 1, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x294220, PadSetActAlign, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xC0); // the game's stack frame: the data block copy is at its +0
    const uint32_t port = arg(ctx, 0), slot = arg(ctx, 1), align = arg(ctx, 2);
    const uint32_t copy = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x293CC0u, {port, slot, copy});
    if (g.ld8(copy + 0x72u) != 1)
        return ret(ctx, 0);
    const uint32_t block = g.ld32(0x707690u + slot * 0x1Cu + port * 0x70u + 4u);
    for (uint32_t i = 0; i < 6; ++i)
        g.st8(block + 0xCu + i, g.ld8(align + i));
    g.st32(block + 4u, 1);
    g.st32(block + 8u, 6);
    setReg(ctx, 6, block);
    setReg(ctx, 7, block + 0xCu);
    const uint32_t sent = call(rdram, ctx, runtime, 0x2939C0u, {port, slot});
    return ret(ctx, sent == 1 ? 1u : 0u);
}
