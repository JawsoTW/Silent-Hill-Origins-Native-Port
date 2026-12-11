// 0x320758 __mdiff (ptr, a, b) (newlib dtoa): |a - b| as a new Bigint (Balloc 0x31FDF0) with sign (+0xC) set when a < b (cmp 0x3206F0):
// 0 when they are equal (one zero word); else the word by word difference in 16-bit halves with the borrow carried, the
// leading zero words dropped; returns it
#include "decomp_d.h"

PS2X_DECOMP(0x320758, __mdiff, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t ptr = arg(ctx, 0);
    uint32_t a = arg(ctx, 1), b = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x3206F0u, {a, b});
    const uint64_t i = reg64(ctx, 2);
    if (i == 0)
    {
        const uint32_t c = jal(rdram, ctx, runtime, 0x31FDF0u, {ptr, 0u});
        g.st32(c + 0x14, 0);
        g.st32(c + 0x10, 1);
        ret(ctx, c);
        return;
    }
    uint32_t negative = 0;
    // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(i) < 0)
    {
        const uint32_t t = a;
        a = b;
        b = t;
        negative = 1;
    }
    const uint32_t c = jal(rdram, ctx, runtime, 0x31FDF0u, {ptr, g.ld32(a + 4)});
    g.st32(c + 0xC, negative);
    int32_t wa = static_cast<int32_t>(g.ld32(a + 0x10));
    uint32_t xa = a + 0x14, xb = b + 0x14, xc = c + 0x14;
    const uint32_t xae = xa + (static_cast<uint32_t>(wa) << 2), xbe = xb + (g.ld32(b + 0x10) << 2);
    int32_t borrow = 0;
    do
    {
        const uint32_t wordA = g.ld32(xa), wordB = g.ld32(xb);
        xa += 4;
        xb += 4;
        const int32_t y = static_cast<int32_t>((wordA & 0xFFFF) - (wordB & 0xFFFF)) + borrow;
        borrow = y >> 16;
        g.st16(xc, static_cast<uint16_t>(y));
        const int32_t z = static_cast<int32_t>((wordA >> 16) - (wordB >> 16)) + borrow;
        borrow = z >> 16;
        g.st16(xc + 2, static_cast<uint16_t>(z));
        xc += 4;
    } while (xb < xbe);
    while (xa < xae)
    {
        const uint32_t wordA = g.ld32(xa);
        xa += 4;
        const int32_t y = static_cast<int32_t>(wordA & 0xFFFF) + borrow;
        borrow = y >> 16;
        g.st16(xc, static_cast<uint16_t>(y));
        const int32_t z = static_cast<int32_t>(wordA >> 16) + borrow;
        g.st16(xc + 2, static_cast<uint16_t>(z));
        borrow = z >> 16;
        xc += 4;
    }
    xc -= 4;
    while (g.ld32(xc) == 0)
    {
        xc -= 4;
        --wa;
    }
    g.st32(c + 0x10, static_cast<uint32_t>(wa));
    ret(ctx, c);
}
