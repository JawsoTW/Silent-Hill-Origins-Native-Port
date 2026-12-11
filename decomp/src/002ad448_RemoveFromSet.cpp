// 0x2AD448 RemoveFromSet (set, obj): when obj has an owner (+0x24) whose bitmap (+0x60) has obj's bit (+0x20), calls obj's vtable +0x14
// slot, clears the bit in set's bitmap and drops set's count (+0x4C); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2AD448, RemoveFromSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 5);
    const uint32_t set = arg(ctx, 0), obj = static_cast<uint32_t>(obj64);
    const uint32_t owner = g.ld32(obj + 0x24);
    if (owner == 0)
    {
        setReg64(ctx, 2, obj64);
        retVoid(ctx);
        return;
    }
    const uint32_t bit = g.ld16(obj + 0x20);
    if ((g.ld32(g.ld32(owner + 0x60) + (bit >> 5) * 4) & (1u << (bit & 31))) == 0)
    {
        setReg64(ctx, 2, obj64);
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 4, obj64);
    setReg(ctx, 5, g.ld32(owner + 0x60)); // still in a1 from the bit test
    jal(rdram, ctx, runtime, g.ld32(g.ld32(obj) + 0x14));
    const uint32_t b = g.ld16(obj + 0x20);
    const uint32_t word = g.ld32(set + 0x60) + (b >> 5) * 4;
    g.st32(word, g.ld32(word) & ~(1u << (b & 31)));
    g.st32(set + 0x4C, g.ld32(set + 0x4C) - 1);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
