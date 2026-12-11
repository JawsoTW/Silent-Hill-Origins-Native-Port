// 0x2465B8 ResetRasterQueue2465B8(): resets the queue at 0x5C1180 (+0 in use, +4 head, +8 tail, +0xC entry count,
// +0x10 ring size, +0x14 12-byte entries). When it was in use, every raster still queued from tail to head (index
// wrapping at the ring size) and every entry from the ring size up to the count loses its back-link (raster ext
// +0x58, ext at raster + gp-0x6F04; the latter also clears ext+0x17), and the entries are RwFreed. Then: in use,
// empty, -1 at +0x18 / +0x1C / +0x34, 0 at +0x20 / +0x24 / +0x38. Always 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

namespace
{
uint32_t multLo(R5900Context* ctx, uint32_t a, uint32_t b) // mult: rd, lo and hi
{
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    return static_cast<uint32_t>(product);
}
} // namespace

PS2X_DECOMP(0x2465B8, ResetRasterQueue2465B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    const uint32_t queue = 0x5C1180u, gp = reg(ctx, 28);
    if (g.ld32(queue) != 0)
    {
        uint32_t index = g.ld32(queue + 8u);
        setReg(ctx, 6, 0); // a2 / a3 as the game leaves them for the free call
        if (index != g.ld32(queue + 4u))
        {
            setReg(ctx, 7, 12);
            uint32_t offset = multLo(ctx, index, 12u);
            for (;;)
            {
                const uint32_t raster = g.ld32(offset + g.ld32(queue + 0x14u));
                if (raster != 0)
                    g.st32(raster + g.ld32(gp - 0x6F04u) + 0x58u, 0);
                const uint32_t ring = g.ld32(queue + 0x10u);
                const uint32_t next = index + 1u;
                ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(next / ring))); // divu
                ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(next % ring)));
                index = next % ring;
                offset = multLo(ctx, index, 12u);
                if (index == g.ld32(queue + 4u))
                    break;
            }
        }
        uint32_t i = g.ld32(queue + 0x10u);
        if (i < g.ld32(queue + 0xCu))
        {
            setReg(ctx, 6, queue);
            for (uint32_t offset = multLo(ctx, i, 12u); i < g.ld32(queue + 0xCu); ++i, offset += 12u)
            {
                const uint32_t raster = g.ld32(offset + g.ld32(queue + 0x14u));
                if (raster != 0)
                {
                    const uint32_t ext = raster + g.ld32(gp - 0x6F04u);
                    g.st32(ext + 0x58u, 0);
                    g.st8(ext + 0x17u, 0);
                }
            }
        }
        const uint32_t freeFn = g.ld32(rw_engine::kFree);
        call(rdram, ctx, runtime, freeFn, {g.ld32(queue + 0x14u), freeFn});
    }
    g.st32(queue + 0x1Cu, 0xFFFFFFFFu);
    g.st32(queue, 1);
    g.st32(queue + 0x38u, 0);
    for (const uint32_t field : {4u, 8u, 0xCu, 0x10u, 0x14u})
        g.st32(queue + field, 0);
    g.st32(queue + 0x18u, 0xFFFFFFFFu);
    g.st32(queue + 0x34u, 0xFFFFFFFFu);
    g.st32(queue + 0x20u, 0);
    g.st32(queue + 0x24u, 0);
    return ret(ctx, 1);
}
