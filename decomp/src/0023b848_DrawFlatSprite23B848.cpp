// 0x23B848 DrawFlatSprite23B848(x0, y0, x1, y1, r, g, b, a, [sp+0] z, [sp+8] blend): makes room in the GS packet
// (0x22EF58(0x80000000, 32)), then writes at the packet pointer (0x6B412C) an A+D GIFtag (4 registers, EOP), PRIM =
// sprite (0x46 with alpha blending when blend is set, else 6), XYZ2 (x0 << 4, y0 << 4, z), RGBAQ and XYZ2 (x1, y1, z).
// The GIFtag's end is kept at [gp-0x6F44].
// The game does not move the packet pointer past the GIFtag before the no-blend PRIM, so then PRIM lands on the
// GIFtag's own qword and the sprite is one qword shorter; copied as it is.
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

PS2X_DECOMP(0x23B848, DrawFlatSprite23B848, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29);
    const uint32_t x0 = arg(ctx, 0), y0 = arg(ctx, 1), x1 = arg(ctx, 2), y1 = arg(ctx, 3);
    const uint32_t r = arg(ctx, 4), gr = arg(ctx, 5), b = arg(ctx, 6), a = arg(ctx, 7);
    const uint32_t blend = g.ld32(sp + 8u);
    {
        Frame frame(ctx, 0xA0);
        std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
        std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
        std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[18], 16);
        std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[19], 16);
        std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[20], 16);
        std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[21], 16);
        std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[22], 16);
        std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[23], 16);
        std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[30], 16);
        st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
        call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 0x20u});
    }
    const uint32_t gp = reg(ctx, 28);
    const uint32_t tag = g.ld32(0x6B412Cu);
    sq(g, tag, 0x1000000000008004ull, 0xE); // NLOOP 4, EOP, 1 register: A+D
    g.st32(gp - 0x6F44u, tag + 0x10u);
    uint32_t at;
    if (blend != 0)
    {
        at = g.ld32(gp - 0x6F44u);
        sq(g, at, 0x46, 0); // PRIM: sprite, alpha blending
    }
    else
    {
        at = g.ld32(0x6B412Cu);
        sq(g, at, 6, 0); // PRIM: sprite
    }
    at += 0x10u;
    g.st32(0x6B412Cu, at);
    const uint64_t z = static_cast<uint64_t>(g.ld32(sp)) << 32;
    sq(g, at, sext(x0 << 4) | sext(y0 << 20) | z, 5); // XYZ2
    g.st32(0x6B412Cu, at + 0x10u);
    sq(g, at + 0x10u, (a << 24) | (b << 16) | (gr << 8) | r, 1); // RGBAQ
    g.st32(0x6B412Cu, at + 0x20u);
    const uint64_t corner = sext(x1 << 4) | sext(y1 << 20) | z;
    sq(g, at + 0x20u, corner, 5); // XYZ2
    g.st32(0x6B412Cu, at + 0x30u);
    setReg64(ctx, 2, corner);
    retVoid(ctx);
}
