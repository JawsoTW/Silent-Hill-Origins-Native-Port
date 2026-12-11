// 0x2ED348 OpenSoundBuffer(object): with the header at object +0x10 and the descriptor at object +0x2C:
//   unless 0x2DDD08(0x6AF6E0, descriptor) or bit 0 of header +0x19 is set, returns 0 at once;
//   when 0x2DF450(header +4, 0x6AF0F0) and bit 0 and 0x2DF450(header +4, 0x6AF100) all hold, the buffer is
//     0x2DC230(header +8 size, 1, 0x30806) with +0x50 = 1 and +0x48 = the size; when the last check fails it is
//     0x2DC230(size * 2, 1, 0x30806) with +0x50 = 4 and +0x48 = size * 8;
//   otherwise the buffer is 0x2ED948(descriptor +8) with +0x50 = 1, and +0x48 is what 0x2E7DD0(descriptor, buffer,
//     copy, 0x6AF100) returns, copy being the descriptor's 0x1C bytes with +4 = 0x6AF100, +0xC = 0x10, +0x18 = 0.
// The buffer goes to +0x4C. Returns object when it is not 0, otherwise 0.
// 0x60-byte frame: the copy +0, ra +0x20, s2..s0 +0x30..+0x50. Reached only through a pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2ED348, OpenSoundBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4);
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x40u, saved[2]);
    g.st64(sp + 0x48u, saved[3]);
    g.st64(sp + 0x30u, saved[4]);
    g.st64(sp + 0x38u, saved[5]);
    g.st64(sp + 0x50u, saved[0]);
    g.st64(sp + 0x58u, saved[1]);
    g.st64(sp + 0x20u, reg64(ctx, 31));
    const uint32_t o = static_cast<uint32_t>(object), header = o + 0x10u, desc = o + 0x2Cu;
    setReg64(ctx, 17, object);
    setReg(ctx, 18, desc);
    setReg(ctx, 16, header);
    const auto finish = [&](uint64_t result) {
        setReg64(ctx, 2, result);
        saved[0] = g.ld64(sp + 0x50u);
        saved[1] = g.ld64(sp + 0x58u);
        saved[2] = g.ld64(sp + 0x40u);
        saved[3] = g.ld64(sp + 0x48u);
        saved[4] = g.ld64(sp + 0x30u);
        saved[5] = g.ld64(sp + 0x38u);
        std::memcpy(&ctx->r[16], saved, sizeof saved);
        setReg64(ctx, 31, g.ld64(sp + 0x20u));
        retVoid(ctx);
    };
    const auto flagged = [&]() { return (g.ld8(header + 0x19u) & 1u) != 0; };
    setReg(ctx, 4, 0x6AF6E0u);
    setReg(ctx, 5, desc);
    call(rdram, ctx, runtime, 0x2DDD08u);
    if (reg64(ctx, 2) == 0 && !flagged())
        return finish(0);
    setReg(ctx, 4, g.ld32(header + 4u));
    setReg(ctx, 5, 0x6AF0F0u);
    call(rdram, ctx, runtime, 0x2DF450u);
    bool viaStream = reg64(ctx, 2) == 0;
    if (!viaStream && !flagged())
    {
        setReg(ctx, 5, 0x6B0000u);
        viaStream = true;
    }
    uint32_t size;
    if (viaStream)
    {
        setReg(ctx, 4, g.ld32(desc + 8u));
        call(rdram, ctx, runtime, 0x2ED948u);
        const uint64_t buffer = reg64(ctx, 2);
        g.st32(o + 0x4Cu, static_cast<uint32_t>(buffer));
        g.st32(o + 0x50u, 1);
        uint8_t copy[0x1C];
        for (uint32_t i = 0; i < 0x18u; ++i)
            copy[i] = g.ld8(desc + i);
        const uint32_t last = g.ld32(desc + 0x18u);
        for (uint32_t i = 0; i < 0x18u; ++i)
            g.st8(sp + i, copy[i]);
        g.st32(sp + 0x18u, last);
        g.st8(sp + 0xCu, 0x10u);
        g.st32(sp + 4u, 0x6AF100u);
        g.st8(sp + 0x18u, 0);
        uint64_t t0;
        std::memcpy(&t0, copy + 0x10, 8);
        setReg(ctx, 4, desc);
        setReg64(ctx, 5, buffer);
        setReg(ctx, 6, sp);
        setReg(ctx, 7, 0x6AF100u);
        setReg64(ctx, 8, t0);
        setReg(ctx, 9, last);
        call(rdram, ctx, runtime, 0x2E7DD0u);
        size = reg(ctx, 2);
    }
    else
    {
        setReg(ctx, 4, g.ld32(header + 4u));
        setReg(ctx, 5, 0x6AF100u);
        call(rdram, ctx, runtime, 0x2DF450u);
        const bool plain = reg64(ctx, 2) != 0;
        setReg(ctx, 4, plain ? g.ld32(header + 8u) : g.ld32(header + 8u) << 1);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, 0x30806u);
        call(rdram, ctx, runtime, 0x2DC230u);
        g.st32(o + 0x4Cu, reg(ctx, 2));
        g.st32(o + 0x50u, plain ? 1u : 4u);
        size = plain ? g.ld32(header + 8u) : g.ld32(header + 8u) << 3;
    }
    g.st32(o + 0x48u, size);
    finish(g.ld32(o + 0x4Cu) != 0 ? object : 0);
}
