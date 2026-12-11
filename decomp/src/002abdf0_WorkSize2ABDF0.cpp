// 0x2ABDF0 WorkSize2ABDF0 (desc): the bytes a set-up from desc needs: n = desc->+0x14, m = desc->+8: n * 0x184 + 0x90 +
// 0x2B81F0(m, desc->+0x1C) + 0xC020 + ((m + 31) >> 5) * 0x1C + n * 0x2C + n * 4, + desc->+0x18 * 0xA0 when set,
// + ((k + 31) >> 5) * 4 + k * 16 for k = desc->+0xC when set, + m * 10 (the game's own sum order kept: 32-bit)
#include "decomp_d.h"

PS2X_DECOMP(0x2ABDF0, WorkSize2ABDF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = arg(ctx, 0);
    const uint32_t n = g.ld32(desc + 0x14);
    const uint32_t a2 = n << 5, t0 = n << 4, a3 = n * 0x30, v1 = n << 2;
    const uint32_t head = (n << 6) + 0x70 + a2 + t0 + a2 + t0 + a2 + a2 + a3 + a3 + v1 + v1 + 0x90;
    uint32_t s = head + jal(rdram, ctx, runtime, 0x2B81F0u, {g.ld32(desc + 8), g.ld32(desc + 0x1C)});
    const uint32_t m = g.ld32(desc + 8), n2 = g.ld32(desc + 0x14);
    s += 0xC020;
    s += ((m + 0x1F) >> 5) * 0x1C;
    s += n2 * 0x2C;
    s += n2 << 2;
    if (const uint32_t k = g.ld32(desc + 0x18))
        s = k * 0x9C + s + (k << 2);
    if (const uint32_t k = g.ld32(desc + 0xC))
    {
        s += ((k + 0x1F) >> 5) << 2;
        s += k << 4;
    }
    s += m << 2;
    s += m << 2;
    s += m << 1;
    ret(ctx, s + (m << 1));
}
