// 0x11F570 CallOnOwner_11F570(unused, member): func_11F658 (0x11F658)(member - 0x40, or 0 when member is
// 0, 1): from a pointer to the part at +0x40 back to its owner; returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11F570, CallOnOwner_11F570, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t member = reg64(ctx, 5);
    setReg(ctx, 4, member != 0 ? static_cast<uint32_t>(member) - 0x40u : 0u);
    setReg(ctx, 5, 1);
    call(rdram, ctx, runtime, 0x11F658u);
    retVoid(ctx);
}
