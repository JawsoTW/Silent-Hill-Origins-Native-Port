// 0x250138 PluginStreamSize41A0(obj): the stream size of obj's plugin data (obj + the offset at 0x6B41A0, {id, list}):
// 0 when id is -1 and there is no list; 0xC with no list or with flag bit 0 of the list set; else 0x14 + 12 * the
// list's count (+4).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x250138, PluginStreamSize41A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t data = arg(ctx, 0) + g.ld32(0x6B41A0u);
    const uint32_t id = g.ld32(data);
    setReg(ctx, 5, 0xFFFFFFFFu);
    setReg(ctx, 4, data);
    setReg(ctx, 3, id);
    bool any = id != 0xFFFFFFFFu;
    if (!any)
    {
        const uint32_t w4 = g.ld32(data + 4u);
        setReg(ctx, 2, w4);
        any = w4 != 0;
    }
    setReg(ctx, 6, any ? 1u : 0u);
    if (!any)
        return ret(ctx, 0);
    const uint32_t list = g.ld32(data + 4u);
    setReg(ctx, 3, list);
    setReg(ctx, 4, 0xCu);
    if (list == 0)
        return ret(ctx, 0xCu);
    const uint32_t bit = g.ld32(list) & 1u;
    setReg(ctx, 2, bit);
    if (bit != 0)
        return ret(ctx, 0xCu);
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(g.ld32(list + 4u))) * 12; // mult: LO / HI
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    setReg(ctx, 3, 0xCu);
    const uint32_t size = static_cast<uint32_t>(product) + 0x14u;
    setReg(ctx, 4, size);
    return ret(ctx, size);
}
