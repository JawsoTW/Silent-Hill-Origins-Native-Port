// 0x307218 AttachOrStore307218 (obj, out): with obj->+4 set: returns 0x24B670(*out, obj->+4, (word at 0x730FC8) + 0x20);
// else *out = that address and returns 0x730000 (what the game's v0 holds then)
#include "decomp_d.h"

PS2X_DECOMP(0x307218, AttachOrStore307218, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t n = g.ld32(obj + 4), where = g.ld32(0x730FC8u) + 0x20;
    if (n != 0)
    {
        jal(rdram, ctx, runtime, 0x24B670u, {g.ld32(out), n, where});
        retVoid(ctx);
        return;
    }
    g.st32(out, where);
    ret(ctx, 0x730000u);
}
