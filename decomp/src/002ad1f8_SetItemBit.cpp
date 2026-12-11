// 0x2AD1F8 SetItemBit (obj, item, on): with item's bit (item->+0x20, 16-bit, in the bit array obj->+0x68) set: 0x2B7338(obj->+0,
// id) first. on: 0x2B7160(obj->+0, id, on) and the bit set; else the bit cleared. Returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2AD1F8, SetItemBit, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1), on = arg(ctx, 2);
    const bool onAll = reg64(ctx, 6) != 0;
    auto word = [&]() { const uint32_t id = g.ld16(item + 0x20); return (id >> 5) * 4 + g.ld32(obj + 0x68); };
    auto bit = [&]() { return 1u << (g.ld16(item + 0x20) & 31); };
    if ((g.ld32(word()) & bit()) != 0)
        jal(rdram, ctx, runtime, 0x2B7338u, {g.ld32(obj), g.ld16(item + 0x20)});
    if (onAll)
    {
        jal(rdram, ctx, runtime, 0x2B7160u, {g.ld32(obj), g.ld16(item + 0x20), on});
        const uint32_t w = word();
        g.st32(w, g.ld32(w) | bit());
    }
    else
    {
        const uint32_t w = word();
        g.st32(w, g.ld32(w) & ~bit());
    }
    ret(ctx, obj);
}
