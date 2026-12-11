// 0x1D9448 RemoveFromList6F89E0(item): if item is set: 0x1D9810(item), 0x2DC608(), 0x1D91A0(); then every one of the
// 32 words at 0x6F89E0 equal to item (whole register compare) is released with 0x2DD010(it) and cleared; then
// 0x1D9038().
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9448, RemoveFromList6F89E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t item = reg64(ctx, 4);
    if (item == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1D9810u);
    call(rdram, ctx, runtime, 0x2DC608u);
    call(rdram, ctx, runtime, 0x1D91A0u);
    for (uint32_t i = 0; i < 32; ++i)
    {
        const uint32_t slot = 0x6F89E0u + i * 4u;
        const uint32_t entry = g.ld32(slot);
        setReg(ctx, 4, entry);
        if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(entry))) == item)
        {
            call(rdram, ctx, runtime, 0x2DD010u);
            g.st32(slot, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1D9038u);
    retVoid(ctx);
}
