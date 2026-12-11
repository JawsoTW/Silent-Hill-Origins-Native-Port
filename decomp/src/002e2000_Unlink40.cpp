// 0x2E2000 Unlink40 (obj): 0x2E01F0(obj + 0x40, 1); then, when obj->+0x40 (next) is set, takes obj out of its list:
// prev->next = next and next->prev = prev (prev = obj->+0x44); v0 = next
#include "decomp_d.h"

PS2X_DECOMP(0x2E2000, Unlink40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2E01F0u, {obj + 0x40, 1u});
    const uint32_t next = g.ld32(obj + 0x40);
    if (next == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(g.ld32(obj + 0x44), next);
    const uint32_t prev = g.ld32(obj + 0x44);
    const uint32_t again = g.ld32(obj + 0x40);
    g.st32(again + 4, prev);
    ret(ctx, again);
}
