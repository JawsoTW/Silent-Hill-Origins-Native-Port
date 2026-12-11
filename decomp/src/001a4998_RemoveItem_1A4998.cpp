// 0x1A4998 RemoveItem_1A4998(list, item): finds item's slot 0x1A4D40(list, item+0x44) and lets 0x1A4E08(slot, item)
// update it; a slot left empty (+0 = 0) is removed from the array of +0x2C 0x44-byte slots at list+0x30 by moving
// the last slot into its place, the old last slot is released (0x1A4DC8) and the count drops by one.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4998, RemoveItem_1A4998, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t slot = call(rdram, ctx, runtime, 0x1A4D40u, {list, g.ld32(item + 0x44u)});
    call(rdram, ctx, runtime, 0x1A4E08u, {slot, item});
    if (g.ld32(slot) != 0)
    {
        setReg(ctx, 2, g.ld32(slot));
        retVoid(ctx);
        return;
    }
    const int32_t index = static_cast<int32_t>((slot - 0x30u - list) * 0xF0F0F0F1u) >> 2;
    const uint32_t n = g.ld32(list + 0x2Cu);
    const uint32_t last = n * 0x44u + list - 0x14u;
    const uint32_t dst = static_cast<uint32_t>(index) * 0x44u + list + 0x30u;
    for (uint32_t off = 0; off < 0x40u; off += 0x20u)
    {
        uint32_t w[8];
        for (uint32_t k = 0; k < 8; ++k)
            w[k] = g.ld32(last + off + k * 4u);
        for (uint32_t k = 0; k < 8; ++k)
            g.st32(dst + off + k * 4u, w[k]);
    }
    const uint32_t tail = g.ld32(last + 0x40u);
    g.st32(dst + 0x40u, tail);
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(last + 0x28u)) | static_cast<uint64_t>(g.ld32(last + 0x2Cu)) << 32);
    setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(last + 0x30u)) | static_cast<uint64_t>(g.ld32(last + 0x34u)) << 32);
    setReg(ctx, 5, last + 0x40u);
    setReg(ctx, 6, tail);
    setReg(ctx, 3, dst + 0x40u);
    call(rdram, ctx, runtime, 0x1A4DC8u, {g.ld32(list + 0x2Cu) * 0x44u - 0x14u + list});
    g.st32(list + 0x2Cu, g.ld32(list + 0x2Cu) - 1u);
    setReg(ctx, 2, g.ld32(list + 0x2Cu));
    retVoid(ctx);
}
