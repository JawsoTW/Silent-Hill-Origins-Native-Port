// 0x255408 SetAtomicGeometry(atomic, geometry, flags): nothing when it is already the atomic's geometry (+0x18).
// Otherwise adds a reference to the new one (0x256C08), releases the old one (0x256C20) and stores the new one. Unless
// flags bit 0 is set: copies the new geometry's bounding sphere (16 bytes at +4 of its morph target, +0x5C) to atomic
// +0x1C, and when the atomic has a frame (+4) and 0x25E558(atomic) agrees, marks the frame dirty (0x2264B8). Returns
// atomic.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x255408, SetAtomicGeometry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint64_t atomicv = reg64(ctx, 4);
    const uint32_t atomic = static_cast<uint32_t>(atomicv), geometry = arg(ctx, 1), flags = arg(ctx, 2);
    if (geometry == g.ld32(atomic + 0x18))
    {
        setReg64(ctx, 2, atomicv);
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (geometry != 0)
        call(rdram, ctx, runtime, 0x256C08u, {geometry});
    const uint32_t old = g.ld32(atomic + 0x18);
    if (old != 0)
        call(rdram, ctx, runtime, 0x256C20u, {old});
    g.st32(atomic + 0x18, geometry);
    if ((flags & 1) == 0)
    {
        if (geometry != 0)
        {
            const uint32_t morph = g.ld32(geometry + 0x5C);
            uint64_t a = 0, b = 0;
            for (uint32_t i = 0; i < 8; ++i)
            {
                a |= static_cast<uint64_t>(g.ld8(morph + 4 + i)) << (i * 8);
                b |= static_cast<uint64_t>(g.ld8(morph + 0xC + i)) << (i * 8);
            }
            for (uint32_t i = 0; i < 8; ++i)
            {
                g.st8(atomic + 0x1C + i, static_cast<uint8_t>(a >> (i * 8)));
                g.st8(atomic + 0x24 + i, static_cast<uint8_t>(b >> (i * 8)));
            }
            setReg64(ctx, 3, a);
            setReg64(ctx, 4, b);
        }
        const uint32_t frame = g.ld32(atomic + 4);
        if (frame != 0)
        {
            call(rdram, ctx, runtime, 0x25E558u, {atomic});
            if (reg64(ctx, 2) != 0)
                call(rdram, ctx, runtime, 0x2264B8u, {frame});
        }
    }
    setReg64(ctx, 2, atomicv);
    ctx->pc = reg(ctx, 31);
}
