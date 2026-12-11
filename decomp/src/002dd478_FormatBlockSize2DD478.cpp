// 0x2DD478 FormatBlockSize2DD478 (obj): compares the 16-byte id at obj->+4 with the ids at 0x6AF100, 0x6AF0F0, 0x6AF110, 0x6AF120,
// 0x6AF130 / 0x6AF190 and 0x6AF150 (0x2DF450, 0 = same). Returns the byte at obj+0xC >> 3, 0x10, 4, 8, (0x24 if the
// byte at obj+0xD is 1, else 4), or for the last id (rate * 0x90) / (obj->+0 or 48000), rate = *(obj->+0x10) or
// 128000 when that is null. 0 for any other id
#include "decomp_d.h"

PS2X_DECOMP(0x2DD478, FormatBlockSize2DD478, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    auto same = [&](uint32_t id) {
        jal(rdram, ctx, runtime, 0x2DF450u, {g.ld32(obj + 4), id});
        return reg64(ctx, 2) == 0;
    };
    if (same(0x6AF100u))
    {
        ret(ctx, g.ld8(obj + 0xC) >> 3);
        return;
    }
    if (same(0x6AF0F0u))
    {
        ret(ctx, 0x10);
        return;
    }
    if (same(0x6AF110u))
    {
        ret(ctx, 4);
        return;
    }
    if (same(0x6AF120u))
    {
        ret(ctx, 8);
        return;
    }
    if (same(0x6AF130u) || same(0x6AF190u))
    {
        ret(ctx, g.ld8(obj + 0xD) == 1 ? 0x24u : 4u);
        return;
    }
    if (!same(0x6AF150u))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t p = g.ld32(obj + 0x10);
    const uint32_t rate = p != 0 ? g.ld32(p) : 0x1F400u;
    uint32_t d = g.ld32(obj);
    if (d == 0)
        d = 0xBB80u;
    ret(ctx, (rate * 0x90u) / d);
}
