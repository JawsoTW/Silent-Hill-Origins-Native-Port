// 0x21C068 JpegAbort(cinfo): libjpeg's jpeg_abort: when there is a memory manager (cinfo+4), its free_pool (+0x24)
// frees pool 1 (cinfo, 1); then global_state (cinfo+0x14) = 200 for a decompressor (is_decompressor, cinfo+0x10;
// marker_list cinfo+0x130 is cleared too) or 100. Returns the new state.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21C068, JpegAbort, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t cinfo = arg(ctx, 0);
    if (g.ld32(cinfo + 4u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    for (int32_t pool = 1; pool > 0; --pool)
    {
        const uint32_t mem = g.ld32(cinfo + 4u);
        const uint32_t freePool = g.ld32(mem + 0x24u);
        setReg(ctx, 3, mem);
        setReg(ctx, 2, freePool);
        call(rdram, ctx, runtime, freePool, {cinfo, static_cast<uint32_t>(pool)});
    }
    uint32_t state = 100;
    if (g.ld32(cinfo + 0x10u) != 0)
    {
        g.st32(cinfo + 0x130u, 0);
        state = 200;
    }
    g.st32(cinfo + 0x14u, state);
    ret(ctx, state);
}
