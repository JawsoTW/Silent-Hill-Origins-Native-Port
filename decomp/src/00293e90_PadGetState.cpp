// 0x293E90 PadGetState(port, slot) (pad library): 0x63 when the port / slot has no buffer open (0x707690 + port *
// 0x70 + slot * 0x1C, word +0x10); else reads its state record into a stack buffer (0x293CC0) and returns its state
// byte (+0x70), with state 6 and sub-state 2 (+0x71) reported as 5.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x293E90, PadGetState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the game's stack frame: the record is read into its first 0x80 bytes
    const uint32_t port = arg(ctx, 0), slot = arg(ctx, 1);
    const uint32_t entry = 0x707690u + slot * 0x1Cu + port * 0x70u;
    if (g.ld32(entry + 0x10u) == 0)
        return ret(ctx, 0x63);
    call(rdram, ctx, runtime, 0x293CC0u, {port, slot, stackFrame.at(0)});
    const uint32_t state = g.ld8(stackFrame.at(0x70));
    if (state == 6u && g.ld8(stackFrame.at(0x71)) == 2u)
        return ret(ctx, 5);
    return ret(ctx, state);
}
