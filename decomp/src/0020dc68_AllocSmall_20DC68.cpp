// 0x20DC68 AllocSmall(cinfo, poolId, size): libjpeg jmemmgr alloc_small. Sizes over 999,999,984 are out of memory
// (error 0x36, 1); a pool id over 1 is error 0xE (JERR_BAD_POOL_ID). The size is rounded up to 8. The first block
// of the pool's small list (memory manager +0x40) with room is used; otherwise a new one of the size plus slop
// (first_pool_slop 0x6A5588 for a pool's first block, extra_pool_slop 0x6A5590 after, capped at 1e9 in all) from
// jpeg_get_small, the slop halved while that fails (under 50 is out of memory, 2), counted in
// total_space_allocated (+0x58) and linked at the end. Returns the space after the block's 16-byte header.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20DC68, AllocSmall, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), pool = arg(ctx, 1);
    uint32_t size = arg(ctx, 2);
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {20, 0x50},
                             {21, 0x40}, {22, 0x30}, {30, 0x10}, {23, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t m = g.ld32(cinfo + 4u);
    const auto error = [&](uint32_t code, uint32_t parm) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        g.st32(g.ld32(cinfo) + 0x18u, parm);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo, err}); // error_exit
    };
    if (size > 999999984u)
    {
        setReg(ctx, 6, 1u);
        error(0x36u, 1u); // out_of_memory(cinfo, 1)
    }
    if (size & 7u)
        size += 8u - (size & 7u);
    if (pool >= 2u)
        error(0xEu, pool); // JERR_BAD_POOL_ID

    const uint32_t listAt = m + 0x40u + pool * 4u;
    uint32_t prev = 0, hdr = g.ld32(listAt);
    while (hdr != 0 && g.ld32(hdr + 8u) < size) // bytes_left
    {
        prev = hdr;
        hdr = g.ld32(hdr);
    }
    if (hdr == 0)
    {
        const uint32_t minRequest = size + 16u;
        uint32_t slop = g.ld32((prev == 0 ? 0x6A5588u : 0x6A5590u) + pool * 4u);
        if (1000000000u - minRequest < slop)
            slop = 1000000000u - minRequest;
        setReg(ctx, 7, 0u); // a3: the search's empty end
        for (;;)
        {
            hdr = call(rdram, ctx, runtime, 0x20F3E8u, {cinfo, minRequest + slop}); // jpeg_get_small
            if (hdr != 0)
                break;
            setReg(ctx, 7, 0u); // the failed block, kept in a3
            slop >>= 1;
            if (slop < 50u)
            {
                setReg(ctx, 6, 2u);
                error(0x36u, 2u); // out_of_memory(cinfo, 2)
            }
        }
        g.st64(m + 0x58u, g.ld64(m + 0x58u) + static_cast<uint64_t>(minRequest) + static_cast<uint64_t>(slop));
        g.st32(hdr + 8u, size + slop);
        g.st32(hdr, 0u);
        g.st32(hdr + 4u, 0u);
        if (prev == 0)
            g.st32(listAt, hdr);
        else
            g.st32(prev, hdr);
    }
    const uint32_t used = g.ld32(hdr + 4u);
    const uint32_t left = g.ld32(hdr + 8u);
    g.st32(hdr + 4u, used + size);
    g.st32(hdr + 8u, left - size);
    ret(ctx, hdr + 0x10u + used);
}
