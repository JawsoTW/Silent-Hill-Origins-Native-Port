// 0x2EFBD0 WriteTextureSlots(stream, unused, offset): writes the eight slots at (the base at gp-0x6F58) + offset + 8
// to the stream as chunk 0x65: a mask word of the slots in use (bit k for slot k) goes in after the chunk header
// (0x249BD0(stream, 1, 4 + 0x20 per slot in use, 0x37002, 0x65); 0x249E08(stream, &mask, 4)), then each slot in
// use, in order, as 0x24D6A8(stream, 0x2EF6F8(the slot's first word), 0x20).
// Returns stream, or 0 when either write fails. 0x60-byte frame: the mask +0, ra +0x10, s3..s0 +0x20..+0x50.
// Reached only through a pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EFBD0, WriteTextureSlots, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[4] = {0x50u, 0x40u, 0x30u, 0x20u};
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t slots = reg(ctx, 6) + g.ld32(gp - 0x6F58u) + 8u;
    setReg64(ctx, 18, stream);
    setReg(ctx, 16, slots);
    g.st32(sp, 0);
    uint32_t size = 4;
    for (uint32_t k = 0; k < 8u; ++k)
        if (g.ld32(slots + k * 4u) != 0)
        {
            size += 0x20u;
            g.st32(sp, g.ld32(sp) | (1u << k));
        }
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 4; ++i)
        {
            saved[2 * i] = g.ld64(sp + slotOf[i]);
            saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
        }
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, g.ld64(sp + 0x10u));
        retVoid(ctx);
    };
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, 1);
    setReg(ctx, 6, size);
    setReg(ctx, 7, 0x37002u);
    setReg(ctx, 8, 0x65u);
    call(rdram, ctx, runtime, 0x249BD0u);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    setReg64(ctx, 4, stream);
    setReg64(ctx, 5, reg64(ctx, 29));
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249E08u);
    setReg(ctx, 17, slots);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    setReg(ctx, 19, slots + 0x20u);
    for (uint32_t k = 0; k < 8u; ++k)
    {
        const uint32_t slot = g.ld32(slots + k * 4u);
        if (slot == 0)
            continue;
        setReg(ctx, 4, g.ld32(slot));
        call(rdram, ctx, runtime, 0x2EF6F8u);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg64(ctx, 4, stream);
        setReg(ctx, 6, 0x20u);
        call(rdram, ctx, runtime, 0x24D6A8u);
    }
    finish(stream);
}
