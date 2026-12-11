// 0x20F1E0 JpegRequestVirtSarray(cinfo, pool_id, pre_zero, samplesperrow, numrows, maxaccess): libjpeg's request_virt_sarray (jmemmgr.c): only
// JPOOL_IMAGE (1) is allowed, else ERREXIT(JERR_BAD_POOL_ID = 0xE) with the pool id (err+0x14 msg_code, +0x18 the
// parameter, error_exit at err+0). The 0x80-byte control block comes from alloc_small (0x20DC68): +0 mem_buffer = 0,
// +4 rows_in_array = numrows, +8 samplesperrow, +0xC maxaccess, +0x20 pre_zero, +0x28 b_s_open = 0, and it is
// pushed on the memory manager's (cinfo+4) virt_sarray_list at +0x50 through +0x2C. Returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20F1E0, JpegRequestVirtSarray, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    // cinfo and pool_id go on as whole 64-bit registers (daddu), and the pool test compares all of pool_id
    const uint64_t cinfo = reg64(ctx, 4), poolId = reg64(ctx, 5);
    const uint32_t preZero = arg(ctx, 2), perRow = arg(ctx, 3), numRows = arg(ctx, 4), maxAccess = arg(ctx, 5);
    const uint32_t mem = g.ld32(static_cast<uint32_t>(cinfo) + 0x4u);
    if (poolId != 1)
    {
        const uint32_t err = g.ld32(static_cast<uint32_t>(cinfo));
        g.st32(err + 0x14u, 0xEu);
        g.st32(g.ld32(static_cast<uint32_t>(cinfo)) + 0x18u, static_cast<uint32_t>(poolId));
        setReg(ctx, 5, err); // a1 still holds the error manager, a0 cinfo
        call(rdram, ctx, runtime, g.ld32(g.ld32(static_cast<uint32_t>(cinfo))), {});
    }
    setReg64(ctx, 4, cinfo);
    setReg64(ctx, 5, poolId);
    setReg(ctx, 6, 0x80u);
    const uint32_t control = call(rdram, ctx, runtime, 0x20DC68u, {});
    g.st32(control + 0x4u, numRows);
    g.st32(control + 0x8u, perRow);
    g.st32(control + 0xCu, maxAccess);
    g.st32(control + 0x20u, preZero);
    g.st32(control + 0x0u, 0);
    g.st32(control + 0x28u, 0);
    g.st32(control + 0x2Cu, g.ld32(mem + 0x50u));
    g.st32(mem + 0x50u, control);
    setReg(ctx, 3, control);
    ret(ctx, control);
}
