// 0x1F4258 ForwardIfKind_6F8918(a, ref): when ref+0 holds the kind kept at 0x6F8918 and ref+4 points somewhere,
// 0x1F4298(a, word (ref+4)+0xC) (tail); otherwise returns ref+0 (or 0 when ref+4 is empty).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4258, ForwardIfKind_6F8918, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t ref = arg(ctx, 1);
    const uint32_t kind = ld32(rdram, 0x6F8918u);
    const uint32_t refKind = ld32(rdram, ref);
    setReg(ctx, 3, kind);
    if (refKind != kind)
    {
        ret(ctx, refKind);
        return;
    }
    const uint32_t target = ld32(rdram, ref + 4u);
    if (target == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 2, target);
    call(rdram, ctx, runtime, 0x1F4298u, {arg(ctx, 0), ld32(rdram, target + 0xCu)});
    retVoid(ctx);
}
