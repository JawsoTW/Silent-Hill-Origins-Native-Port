// 0x20F0A0 AllocLarge(cinfo, pool, size): libjpeg jmemmgr alloc_large. A size above 0x3B9AC9F0 is error 0x36 (out
// of memory, 3); the size is rounded up to 8; a pool id of 2 or more is error 0xE (bad pool id). The block (size +
// 0x10 header) comes from 0x20F428 (jpeg_get_large), else error 0x36 (4). The memory manager (+4) counts it at +0x58
// (64-bit, header included), and the header {+0 next, +4 size, +8 bytes left 0} goes at the front of the pool's
// large list (+0x48 + pool * 4). Returns the block past its header.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20F0A0, AllocLarge, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), pool = arg(ctx, 1);
    uint32_t size = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[20], 16);
    const uint32_t memmgr = g.ld32(cinfo + 4u);

    // error(code, param, a2): err->msg_code / msg_parm, then err->error_exit(cinfo)
    const auto error = [&](uint32_t code, uint32_t param, bool setA2) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        g.st32(g.ld32(cinfo) + 0x18u, param);
        const uint32_t e = g.ld32(cinfo);
        setReg(ctx, 3, e);
        setReg(ctx, 5, err);
        if (setA2)
            setReg(ctx, 6, param);
        call(rdram, ctx, runtime, g.ld32(e), {cinfo});
    };

    if (size > 0x3B9AC9F0u)
        error(0x36u, 3u, true);
    if ((size & 7u) != 0)
        size = size + 8u - (size & 7u);
    if (pool >= 2u)
        error(0xEu, pool, false);
    const uint32_t block = call(rdram, ctx, runtime, 0x20F428u, {cinfo, size + 0x10u}); // jpeg_get_large
    if (block == 0)
        error(0x36u, 4u, true);

    g.st64(memmgr + 0x58u, g.ld64(memmgr + 0x58u) + 0x10u + size);
    const uint32_t head = memmgr + 0x48u + pool * 4u;
    g.st32(block + 4u, size);
    g.st32(block, g.ld32(head));
    g.st32(block + 8u, 0u);
    g.st32(head, block);
    ret(ctx, block + 0x10u);
}
