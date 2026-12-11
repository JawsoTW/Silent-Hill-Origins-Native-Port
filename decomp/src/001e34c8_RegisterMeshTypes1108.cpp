// 0x1E34C8 RegisterMeshTypes1108(): registers chunk type 0x1108 with 0x275CF8(&desc) (a 0x34-byte descriptor on the
// stack: id, 0x24, 0x24, 0x251120, 0x251868, 0x1E3788, 0x2521A8, 0x252038, 0x1E3630, 0x1E36E0, 0x1E3748, 0x34);
// then, when 0x275F30(0x44A07195) finds the base type, copies its descriptor, sets the id to 0x1109 and the reader
// functions (+0x14 0x1E3788, +0x20 0x1E3630, +0x24 0x1E36E0, +0x28 0x1E3748, +0x2C 0x34) and registers that too.
// Returns 1. 0xA0-byte frame: return address at +0x40, s4..s0 at +0x50..+0x90.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E34C8, RegisterMeshTypes1108, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0xA0);
    uint64_t s[10];
    std::memcpy(s, &ctx->r[16], 80);
    for (int i = 0; i < 5; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x40), reg64(ctx, 31));
    setReg(ctx, 20, 0x1E3788u);
    setReg(ctx, 18, 0x1E3630u);
    setReg(ctx, 19, 0x1E36E0u);
    setReg(ctx, 17, 0x1E3748u);
    setReg(ctx, 16, 0x34u);
    const uint32_t d = f.at(0);
    const uint32_t desc[12] = {0x1108u, 0x24u, 0x24u, 0x251120u, 0x251868u, 0x1E3788u,
                               0x2521A8u, 0x252038u, 0x1E3630u, 0x1E36E0u, 0x1E3748u, 0x34u};
    for (uint32_t i = 0; i < 12; ++i)
        g.st32(d + i * 4u, desc[i]);
    setReg(ctx, 3, 0x24u);
    setReg(ctx, 2, 0x1108u);
    call(rdram, ctx, runtime, 0x275CF8u, {d, 0x252038u, 0x2521A8u, 0x251120u, 0x251868u});
    call(rdram, ctx, runtime, 0x275F30u, {0x44A07195u});
    const uint64_t base64 = reg64(ctx, 2);
    const uint32_t base = static_cast<uint32_t>(base64);
    setReg64(ctx, 3, base64);
    setReg(ctx, 2, 0x1109u);
    if (base64 != 0)
    {
        // ldl/ldr pairs: 8 bytes from a possibly unaligned address, as two aligned doublewords.
        const auto ld8u = [&](uint32_t a) -> uint64_t
        {
            const uint32_t sh = (a & 7u) * 8u;
            const uint64_t lo = g.ld64(a & ~7u);
            if (sh == 0)
                return lo;
            const uint64_t hi = g.ld64((a + 7u) & ~7u);
            return (lo >> sh) | (hi << (64u - sh));
        };
        uint64_t q[6];
        for (uint32_t i = 0; i < 6; ++i)
            q[i] = ld8u(base + i * 8u);
        const uint32_t last = g.ld32(base + 0x30u);
        for (uint32_t i = 0; i < 6; ++i)
            g.st64(d + i * 8u, q[i]);
        g.st32(d + 0x30u, last);
        g.st32(d, 0x1109u);
        g.st32(d + 0x14u, 0x1E3788u);
        g.st32(d + 0x20u, 0x1E3630u);
        g.st32(d + 0x24u, 0x1E36E0u);
        g.st32(d + 0x28u, 0x1E3748u);
        g.st32(d + 0x2Cu, 0x34u);
        setReg64(ctx, 4, d);
        setReg64(ctx, 5, q[5]);
        setReg(ctx, 6, last);
        setReg64(ctx, 7, q[3]);
        call(rdram, ctx, runtime, 0x275CF8u);
    }
    std::memcpy(&ctx->r[16], s, 80);
    ret(ctx, 1u);
}
