// 0x1DD708 ReadSlot33E664Pair(stream, unused, obj): 0x1DC028(obj); then reads two 4-byte values with 0x249E08(stream,
// dst, 4) into obj + (word at 0x33E664) + 0xC and + 0x10 (the second only if the first worked). Returns stream (whole
// register) if both worked, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD708, ReadSlot33E664Pair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), obj64 = reg64(ctx, 6);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg64(ctx, 4, obj64);
    call(rdram, ctx, runtime, 0x1DC028u);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, obj + g.ld32(0x33E664u) + 0xCu);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    setReg(ctx, 5, g.ld32(0x33E664u));
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, obj + g.ld32(0x33E664u) + 0x10u);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    if (reg64(ctx, 2) != 0)
        setReg64(ctx, 2, stream);
    else
        setReg(ctx, 2, 0);
    retVoid(ctx);
}
