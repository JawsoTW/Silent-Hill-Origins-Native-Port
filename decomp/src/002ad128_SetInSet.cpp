// 0x2AD128 SetInSet (set, obj, on): on sets obj's bit (+0x20) in set's second bitmap (+0x64); off first removes obj with RemoveFromSet
// (0x2AD448) when it is in the first bitmap (+0x60), then clears the bit in +0x64; returns set
#include "decomp_d.h"

PS2X_DECOMP(0x2AD128, SetInSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t set64 = reg64(ctx, 4), obj64 = reg64(ctx, 5);
    const uint32_t set = static_cast<uint32_t>(set64), obj = static_cast<uint32_t>(obj64);
    if (reg64(ctx, 6) != 0)
    {
        const uint32_t bit = g.ld16(obj + 0x20);
        const uint32_t word = g.ld32(set + 0x64) + (bit >> 5) * 4;
        g.st32(word, g.ld32(word) | (1u << (bit & 31)));
        setReg64(ctx, 2, set64);
        retVoid(ctx);
        return;
    }
    const uint32_t bit = g.ld16(obj + 0x20);
    if ((g.ld32(g.ld32(set + 0x60) + (bit >> 5) * 4) & (1u << (bit & 31))) != 0)
    {
        setReg64(ctx, 4, set64);
        setReg64(ctx, 5, obj64);
        jal(rdram, ctx, runtime, 0x2AD448u);
    }
    const uint32_t b = g.ld16(obj + 0x20);
    const uint32_t word = g.ld32(set + 0x64) + (b >> 5) * 4;
    g.st32(word, g.ld32(word) & ~(1u << (b & 31)));
    setReg64(ctx, 2, set64);
    retVoid(ctx);
}
