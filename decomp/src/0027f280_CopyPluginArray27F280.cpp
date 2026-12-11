// 0x27F280 CopyPluginArray27F280(dst, src) (plugin copy callback; the extension sits at the plugin offset
// gp-0x7804): only when src has an owner (+0x18) with a non-zero count (0x27E428). dst's extension gets a new zeroed
// block of 4 * (dst owner's count) bytes (RwMalloc, hint 0x30122; NULL = error 0x80000013 with the size, 0x122 in
// the error record, return NULL), then src's words copied in (0x1D7F70 memcpy, 4 * src count bytes) or, without
// src words, that many bytes cleared (0x3124F4 memset); +4 = 0 and +8 = src's +8. Returns dst.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x27F280, CopyPluginArray27F280, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint64_t dst64 = reg64(ctx, 4);
    const uint32_t dst = static_cast<uint32_t>(dst64), src = arg(ctx, 1);
    if (g.ld32(src + 0x18u) == 0)
        return ret(ctx, dst);
    const uint32_t count = call(rdram, ctx, runtime, 0x27E428u, {g.ld32(src + 0x18u)});
    if (count == 0)
        return ret(ctx, dst);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x7804u);
    const uint32_t to = dst + offset, from = src + offset;
    const uint32_t bytes = call(rdram, ctx, runtime, 0x27E428u, {g.ld32(dst + 0x18u)}) << 2;
    setReg(ctx, 3, 0x730000);
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x30122u});
    g.st32(to, block);
    if (block == 0)
    {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 0x122);
        setReg(ctx, 2, 0x122);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {block, 0u, bytes});
    if (dst != 0)
    {
        const uint32_t words = g.ld32(from);
        if (words != 0)
            call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(to), words, count << 2});
        else
            call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(to), 0u, count << 2});
    }
    const uint32_t extra = g.ld32(from + 8u);
    g.st32(to + 4u, 0);
    g.st32(to + 8u, extra);
    return ret(ctx, dst);
}
