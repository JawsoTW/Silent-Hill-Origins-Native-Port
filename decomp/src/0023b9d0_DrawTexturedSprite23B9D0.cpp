// 0x23B9D0 DrawTexturedSprite23B9D0(x0, y0, x1, y1, u0, v0, u1, v1, [sp+0] blend): like 0x23B848 but textured:
// after making room (0x22EF58(0x80000000, 32)) it writes at the packet pointer (0x6B412C) an A+D GIFtag (6
// registers, EOP), PRIM 0x156 (textured sprite, UV, alpha blending) or 0x116, UV (u0 | v0 << 16), XYZ2 (x0 << 4,
// y0 << 4), RGBAQ 0x80FFFFFF, UV (u1 | v1 << 16) and XYZ2 (x1, y1). The GIFtag's end is kept at [gp-0x6F44].
// As in 0x23B848, without blending PRIM lands on the GIFtag's own qword; copied as it is. The u registers are
// or-ed in with all 64 bits, as the game does.
#include "ps2x_decomp.h"
#include <cstring>

namespace
{
void sq(const ps2x_decomp::Guest &g, uint32_t addr, uint64_t lo, uint64_t hi) // sq: the low 4 address bits are ignored
{
    addr &= ~15u;
    g.st64(addr, lo);
    g.st64(addr + 8u, hi);
}
} // namespace

PS2X_DECOMP(0x23B9D0, DrawTexturedSprite23B9D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29);
    const uint32_t x0 = arg(ctx, 0), y0 = arg(ctx, 1), x1 = arg(ctx, 2), y1 = arg(ctx, 3);
    const uint64_t u0 = reg64(ctx, 8), u1 = reg64(ctx, 10);
    const uint32_t v0 = arg(ctx, 5), v1 = arg(ctx, 7);
    const uint32_t blend = g.ld32(sp);
    {
        Frame frame(ctx, 0xA0);
        std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[19], 16);
        std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[20], 16);
        std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
        std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
        std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[18], 16);
        std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[21], 16);
        std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[22], 16);
        std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[23], 16);
        std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[30], 16);
        st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
        call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 0x20u});
    }
    const uint32_t gp = reg(ctx, 28);
    const uint32_t tag = g.ld32(0x6B412Cu);
    sq(g, tag, 0x1000000000008006ull, 0xE); // NLOOP 6, EOP, 1 register: A+D
    g.st32(gp - 0x6F44u, tag + 0x10u);
    uint32_t at;
    if (blend != 0)
    {
        at = g.ld32(gp - 0x6F44u);
        sq(g, at, 0x156, 0); // PRIM: textured sprite, UV, alpha blending
    }
    else
    {
        at = g.ld32(0x6B412Cu);
        sq(g, at, 0x116, 0); // PRIM: textured sprite, UV
    }
    at += 0x10u;
    g.st32(0x6B412Cu, at);
    sq(g, at, sext(v0 << 16) | u0, 3); // UV
    g.st32(0x6B412Cu, at + 0x10u);
    sq(g, at + 0x10u, sext(y0 << 20) | sext(x0 << 4), 5); // XYZ2
    g.st32(0x6B412Cu, at + 0x20u);
    sq(g, at + 0x20u, 0x80FFFFFFull, 1); // RGBAQ
    g.st32(0x6B412Cu, at + 0x30u);
    sq(g, at + 0x30u, sext(v1 << 16) | u1, 3); // UV
    g.st32(0x6B412Cu, at + 0x40u);
    sq(g, at + 0x40u, sext(y1 << 20) | sext(x1 << 4), 5); // XYZ2
    g.st32(0x6B412Cu, at + 0x50u);
    return ret(ctx, x1 << 4); // v0 still holds the last x shifted into place
}
