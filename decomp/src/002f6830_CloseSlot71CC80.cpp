// 0x2F6830 CloseSlot71CC80 (i): slot i (0x2010 bytes each) of the table at 0x71CC80: 1 when its handle (+0) is -1; else
// 0x2F67F0(i, slot + 0x10, handle, slot->+0xC), then handle = -1 and +0xC = 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F6830, CloseSlot71CC80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slot = 0x71CC80u + arg(ctx, 0) * 0x2010u;
    const uint32_t handle = g.ld32(slot);
    if (handle == 0xFFFFFFFFu)
    {
        ret(ctx, 1);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F67F0u, {arg(ctx, 0), slot + 0x10, handle, g.ld32(slot + 0xC)});
    g.st32(slot, 0xFFFFFFFFu);
    g.st32(slot + 0xC, 0);
    retVoid(ctx);
}
