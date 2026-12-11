// 0x246AF8 SetTextureContext246AF8(owner, context) (makes a texture current on GS context 1 or 2): the owner's record
// is at owner + *(0x6B416C) (+8 / +0xC TEX0, +0x10 width, +0x14 / +0x16 clamp bits, +0x17 has-slot, +0x18.. MIPTBP1/2,
// +0x58 slot). An owner that is not the ring's current one (0x5C1180 +0x24), has a source (+4), no bit 7 in +0x20
// and no slot asks the ring's loader (+0x20) for one. With a slot and the ring on, TEX0's base / width words follow
// the slot's address. Unless the format (+0x20 & 7) is 2, an owner still without a slot returns 0. An owner already
// current for this context (with the GS state 0x6B4138 valid) returns 1 at once, as does a format-2 one whose +0
// points at itself. Otherwise it becomes current (+0x24 / +0x28; its slot index goes to +0x2C for context 1, +0x30
// for 2); without a slot of its own (and no upload pending at gp - 0x7AFC) the ring's flag gp - 0x6F0C is cleared.
// The GS is told to wait (0x22EF58(0x80000000, 6 or 5)), then at *(0x6B412C) go an A+D tag (TEXFLUSH-style 0x...8005
// / 0x...8004), the register-list end 0x3F, TEX0 (register 6 / 7; format 2 takes its CLUT base from the CSM word at
// 0x735120, or 0x735290 when 0x6B3524 bit 0 is set), for context 1 CLAMP (0x14, merged into the copy at 0x6B34F8),
// and MIPTBP1 / MIPTBP2 (0x34 / 0x36, or 0x35 / 0x37) with the slot base added when the ring is on. gp - 0x6F44 keeps
// where TEX0 went; the pending upload gp - 0x7AFC is cleared. Returns 1.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x246AF8, SetTextureContext246AF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    static const uint32_t kAt[4] = {0x40, 0x30, 0x20, 0x10}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 4; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        ret(ctx, v0);
    };
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t ring = 0x5C1180u;
    const uint64_t owner64 = reg64(ctx, 4), context64 = reg64(ctx, 5);
    const uint32_t owner = static_cast<uint32_t>(owner64);
    const bool second = context64 != 0;
    const uint32_t record = owner + g.ld32(0x6B416Cu);
    uint64_t a2 = ring, a3 = reg64(ctx, 7), t0 = reg64(ctx, 8); // what the GS wait call will see

    if (sext(g.ld32(ring + 0x24u)) != owner64 && (g.ld8(owner + 0x20u) & 0x80u) == 0 && g.ld32(owner + 4u) != 0 &&
        g.ld32(record + 0x58u) == 0)
    {
        setReg(ctx, 5, 0);
        setReg(ctx, 6, ring);
        call(rdram, ctx, runtime, g.ld32(ring + 0x20u)); // the loader (a0 is still the owner)
    }
    const uint32_t slot = g.ld32(record + 0x58u);
    if (slot != 0 && g.ld32(ring) != 0) // TEX0's base and width words follow the slot
    {
        const uint32_t block = g.ld32(slot + 4u) >> 6;
        const uint32_t width = g.ld32(record + 0x10u);
        a3 = sext(width);
        t0 = block & 0x3FFFu;
        a2 = 0xFFFFFFFFFFFFC000ull;
        const uint32_t w8 = g.ld32(record + 8u), wC = g.ld32(record + 0xCu);
        g.st32(record + 8u, (w8 & 0xFFFFC000u) | (block & 0x3FFFu));
        g.st32(record + 0xCu, (wC & 0xFFF8001Fu) | (((block + width) & 0x3FFFu) << 5));
    }
    const uint32_t flags = g.ld8(owner + 0x20u);
    const bool clut = (flags & 7u) == 2u; // format 2: an indexed texture
    if (!clut && g.ld32(record + 0x58u) == 0)
        return finish(0);
    if (sext(g.ld32(ring + 0x24u)) == owner64 && g.ld32(0x6B4138u) != 0xFFFFFFFFu &&
        sext(g.ld32(ring + 0x28u)) == context64) // already current here
    {
        if (!clut)
            return finish(1);
        if (sext(g.ld32(owner)) == owner64)
            return finish(1);
    }
    g.st32(ring + 0x24u, owner);
    g.st32(ring + 0x28u, static_cast<uint32_t>(context64));
    const uint32_t mine = g.ld32(record + 0x58u);
    if (mine != 0 && g.ld32(ring) != 0)
    {
        const uint32_t index =
            static_cast<uint32_t>(static_cast<int32_t>((mine - g.ld32(ring + 0x14u)) * 0xAAAAAAABu) >> 2);
        g.st32(ring + (second ? 0x30u : 0x2Cu), index);
    }
    if (g.ld8(record + 0x17u) == 0 && g.ld32(gp - 0x7AFCu) == 0 && g.ld32(ring) != 0)
        g.st32(gp - 0x6F0Cu, 0);
    setReg64(ctx, 6, a2);
    setReg64(ctx, 7, a3);
    setReg64(ctx, 8, t0);
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, second ? 5u : 6u});

    uint32_t q = g.ld32(0x6B412Cu);
    sq(q, second ? 0x1000000000008004ull : 0x1000000000008005ull, 0xEu);
    q += 0x10u;
    g.st32(0x6B412Cu, q);
    sq(q, 0, 0x3Fu);
    g.st32(0x6B412Cu, q + 0x10u);
    uint64_t tex0 = static_cast<uint64_t>(g.ld32(record + 8u)) | (static_cast<uint64_t>(g.ld32(record + 0xCu)) << 32);
    if ((g.ld8(owner + 0x20u) & 7u) == 2u) // the CLUT base from the CSM word in use
    {
        const uint64_t csm = ld<uint64_t>(rdram, (g.ld32(0x6B3524u) & 1u) ? 0x735290u : 0x735120u);
        tex0 = (tex0 & 0xFFFFFFFFFFFFC000ull) | ((g.ld32(record + 8u) & 0x3FFFu) + ((csm & 0x1FFu) << 5));
    }
    uint32_t at = g.ld32(0x6B412Cu);
    sq(at, tex0, second ? 7u : 6u);
    at += 0x10u;
    g.st32(gp - 0x6F44u, at);
    if (!second) // CLAMP_1, kept in its copy at 0x6B34F8
    {
        uint64_t clamp = ld<uint64_t>(rdram, 0x6B34F8u) & 0xFFFFF000FFE7FDE3ull;
        st<uint64_t>(rdram, 0x6B34F8u, clamp);
        const uint32_t bits = g.ld16(record + 0x14u);
        clamp |= static_cast<uint64_t>(g.ld8(record + 0x16u)) | (static_cast<uint64_t>(bits & 0xFFFu) << 32) |
                 (static_cast<uint64_t>((bits >> 12) & 3u) << 19);
        st<uint64_t>(rdram, 0x6B34F8u, clamp);
        sq(at, clamp, 0x14u);
        g.st32(0x6B412Cu, at + 0x10u);
    }
    const uint32_t base = g.ld32(record + 8u) & 0x3FFFu;
    const uint64_t add = g.ld32(ring) != 0 ? (static_cast<uint64_t>(base) | (static_cast<uint64_t>(base) << 20) |
                                              (static_cast<uint64_t>(base) << 40))
                                           : 0;
    const uint64_t mip1 = static_cast<uint64_t>(g.ld32(record + 0x18u)) | (static_cast<uint64_t>(g.ld32(record + 0x1Cu)) << 32);
    uint32_t p = g.ld32(0x6B412Cu);
    sq(p, mip1 + add, second ? 0x35u : 0x34u);
    p += 0x10u;
    g.st32(0x6B412Cu, p);
    const uint64_t mip2 = static_cast<uint64_t>(g.ld32(record + 0x20u)) | (static_cast<uint64_t>(g.ld32(record + 0x24u)) << 32);
    sq(p, mip2 + add, second ? 0x37u : 0x36u);
    g.st32(0x6B412Cu, p + 0x10u);
    g.st32(gp - 0x7AFCu, 0);
    finish(1);
}
