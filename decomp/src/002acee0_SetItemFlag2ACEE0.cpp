// 0x2ACEE0 SetItemFlag2ACEE0 (obj, item, on): id = item's 16-bit +0x20, its bit in the bitmap at obj->+0x68; 0x2B7CC8(obj->+0, id,
// on & 0xFFFF); bit set: 0x2B7C48(obj->+0, id, a 0x70-byte stack buffer); bit (still) set: 0x2B7338(obj->+0, id).
// If the bit was set at first: 0x2B7160(obj->+0, id, the buffer) and the bit is set again, else it is cleared.
// Returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2ACEE0, SetItemFlag2ACEE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    setReg64(ctx, 6, reg64(ctx, 6) & 0xFFFFu);
    const Frame frame(ctx, 0x70);
    const uint32_t sp = frame.at(0);
    auto word = [&]() { return g.ld32(obj + 0x68) + ((g.ld16(item + 0x20) >> 5) << 2); };
    auto mask = [&]() { return 1u << (g.ld16(item + 0x20) & 0x1Fu); };
    jal(rdram, ctx, runtime, 0x2B7CC8u, {g.ld32(obj), g.ld16(item + 0x20)});
    uint32_t buf = 0;
    const bool was = (g.ld32(word()) & mask()) != 0;
    setReg64(ctx, 6, sp);
    if (was)
    {
        jal(rdram, ctx, runtime, 0x2B7C48u, {g.ld32(obj), g.ld16(item + 0x20)});
        buf = sp;
    }
    if ((g.ld32(word()) & mask()) != 0)
        jal(rdram, ctx, runtime, 0x2B7338u, {g.ld32(obj), g.ld16(item + 0x20)});
    setReg64(ctx, 6, buf);
    if (buf != 0)
    {
        jal(rdram, ctx, runtime, 0x2B7160u, {g.ld32(obj), g.ld16(item + 0x20)});
        const uint32_t w = word(), m = mask();
        g.st32(w, g.ld32(w) | m);
    }
    else
    {
        const uint32_t w = word(), m = mask();
        g.st32(w, g.ld32(w) & ~m);
    }
    ret(ctx, obj);
}
