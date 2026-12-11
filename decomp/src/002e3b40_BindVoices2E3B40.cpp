// 0x2E3B40 BindVoices2E3B40 (obj, which): first = 0x2DC108(0x707C98, 0); which 1: the list at obj->+0x4C {count +0xC (16-bit), array +0x10},
// else {count +0xE, array +0x14}: each 0x18-byte entry gets +0xC = first, +0x10 = 0, +0x14 = 0x2E4508 and goes through
// 0x2DF6C8. Returns what the game's v0 holds: count * 0x18, or obj->+0x4C when the count is 0
#include "decomp_d.h"

PS2X_DECOMP(0x2E3B40, BindVoices2E3B40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), which = arg(ctx, 1);
    const uint32_t first = jal(rdram, ctx, runtime, 0x2DC108u, {0x707C98u, 0u});
    const uint32_t q = g.ld32(obj + 0x4C);
    const uint32_t n = which == 1 ? g.ld16(q + 0xC) : g.ld16(q + 0xE);
    const uint32_t arr = which == 1 ? g.ld32(q + 0x10) : g.ld32(q + 0x14);
    if (n == 0)
    {
        ret(ctx, q);
        return;
    }
    uint32_t i = 0;
    do
    {
        const uint32_t e = i * 0x18 + arr;
        g.st32(e + 0xC, first);
        g.st32(e + 0x10, 0);
        g.st32(e + 0x14, 0x2E4508u);
        jal(rdram, ctx, runtime, 0x2DF6C8u, {e});
        i = (i + 1) & 0xFFFFu;
    } while (i < n);
    ret(ctx, i * 0x18);
}
