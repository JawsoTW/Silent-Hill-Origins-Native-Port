// 0x2F71A8 CloseAll7214C8 (): 0x321330(the id at 0x7214C0) when it is not negative, then for both 0x24-byte slots at 0x7214C8 that are
// in use, 0x2F8488(slot->+4) and marks them free; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2F71A8, CloseAll7214C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = g.ld32(0x7214C0u);
    if (static_cast<int32_t>(id) >= 0)
        jal(rdram, ctx, runtime, 0x321330u, {id});
    for (uint32_t slot = 0x7214C8u; slot < 0x7214C8u + 0x48; slot += 0x24)
    {
        if (g.ld32(slot) == 0)
            continue;
        jal(rdram, ctx, runtime, 0x2F8488u, {g.ld32(slot + 4)});
        g.st32(slot, 0);
    }
    ret(ctx, 1);
}
