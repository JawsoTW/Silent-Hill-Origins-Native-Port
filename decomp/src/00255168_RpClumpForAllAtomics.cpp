// 0x255168 RpClumpForAllAtomics(clump, callBack, data) (RenderWare): calls callBack(atomic, data) for each atomic
// on the clump's list (head at clump+8; an atomic's link is at atomic+0x40, next read before each call), stopping
// when it returns NULL. Returns clump.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x255168, RpClumpForAllAtomics, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t clump = reg64(ctx, 4), callBack = reg64(ctx, 5), data = reg64(ctx, 6);
    const uint32_t head = static_cast<uint32_t>(clump) + 8u;
    uint32_t link = g.ld32(head);
    while (link != head)
    {
        const uint32_t next = g.ld32(link);
        setReg(ctx, 4, link - 0x40u);
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, static_cast<uint32_t>(callBack));
        if (reg64(ctx, 2) == 0)
            break;
        link = next;
    }
    setReg64(ctx, 2, clump);
    ctx->pc = reg(ctx, 31);
}
