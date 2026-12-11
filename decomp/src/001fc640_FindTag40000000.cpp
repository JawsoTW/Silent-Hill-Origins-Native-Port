// 0x1FC640 FindTag40000000(out, x): walks the records that 0x1FC6F0(&it, x) starts on the stack (next = it +
// it->size) until one has the tag 0x40000000 at +4 (the walk goes one record past it); copies that record's 16
// bytes at +8 to out. Returns out. (0x50-byte frame: the 16 bytes at +0, it at +0x10, return address +0x20, s1 +0x30,
// s0 +0x40.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC640, FindTag40000000, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t out = reg64(ctx, 4);
    Frame f(ctx, 0x50);
    auto save128 = [&](uint32_t at, int r) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        g.st64(at, q[0]);
        g.st64(at + 8u, q[1]);
    };
    save128(f.at(0x30), 17);
    save128(f.at(0x40), 16);
    g.st64(f.at(0x20), reg64(ctx, 31));
    const uint32_t it = f.at(0x10);
    setReg(ctx, 4, it);
    call(rdram, ctx, runtime, 0x1FC6F0u);
    bool found = false;
    do
    {
        const uint32_t v1 = g.ld32(it);
        if (g.ld32(v1 + 4u) == 0x40000000u)
        {
            uint8_t b[16];
            for (uint32_t i = 0; i < 16; ++i)
                b[i] = g.ld8(v1 + 8u + i);
            for (uint32_t i = 0; i < 16; ++i)
                g.st8(f.at(0) + i, b[i]);
            found = true;
        }
        const uint32_t p = g.ld32(it);
        g.st32(it, p + g.ld32(p));
    } while (!found);
    uint8_t b[16];
    for (uint32_t i = 0; i < 16; ++i)
        b[i] = g.ld8(f.at(0) + i);
    for (uint32_t i = 0; i < 16; ++i)
        g.st8(static_cast<uint32_t>(out) + i, b[i]);
    setReg64(ctx, 2, out);
    retVoid(ctx);
}
