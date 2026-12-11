// 0x293F10 PadSetReqState(port, slot, state) (pad library): 0 when the port/slot entry (0x707690 + port * 0x70 +
// slot * 0x1C) is not open (+0x10); else, with interrupts off (0x326E90, back on with 0x326EE0 when they were on),
// stores the requested state at +0x71 of the pad's data block (0x293CC0(port, slot, 0)) and writes the block back
// (0x321B90, 0x80 bytes); returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x293F10, PadSetReqState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t port = arg(ctx, 0), slot = arg(ctx, 1), state = arg(ctx, 2);
    const uint32_t entry = 0x707690u + slot * 0x1Cu + port * 0x70u;
    if (g.ld32(entry + 0x10u) == 0)
        return ret(ctx, 0);
    setReg(ctx, 4, slot * 0x1Cu + port * 0x70u); // the game's leftover a0
    const uint32_t wasOn = call(rdram, ctx, runtime, 0x326E90u);
    const uint32_t data = call(rdram, ctx, runtime, 0x293CC0u, {port, slot, 0});
    g.st8(data + 0x71u, static_cast<uint8_t>(state));
    call(rdram, ctx, runtime, 0x321B90u, {data, data + 0x7Fu});
    if (wasOn == 1)
        call(rdram, ctx, runtime, 0x326EE0u);
    return ret(ctx, 1);
}
