// 0x2474E8 ResendTextureRegs2474E8() (sends the ring's current texture to the GS again): with no current owner
// (0x5C1180 +0x24) it returns 0x5C0000 at once. Otherwise, for the owner's record (owner + *(0x6B416C)) and the
// current context (+0x28, 0 = context 1), the GS is told to wait (0x22EF58(0x80000000, 0x20)), then at *(0x6B412C)
// go an A+D tag (0x1000000000008004, 0xE), TEX0 (register 6 / 7; format 2 takes its CLUT base from the CSM word at
// 0x735120, or 0x735290 when 0x6B3524 bit 0 is set), TEX1 (0x14 / 0x15, merged into the copy at 0x6B34F8 from the
// record's +0x14 / +0x16 bits) and MIPTBP1 / MIPTBP2 (0x34 / 0x36, or 0x35 / 0x37) with the record's base block
// added to each level when the ring is on (0x5C1180 != 0). Returns the packet pointer after the 0x40 bytes.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2474E8, ResendTextureRegs2474E8, ps2x_decomp::Calls)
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
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        ret(ctx, v0);
    };
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    auto lwu64 = [&](uint32_t a) { return static_cast<uint64_t>(g.ld32(a)) | (static_cast<uint64_t>(g.ld32(a + 4u)) << 32); };
    const uint32_t ring = 0x5C1180u, packet = 0x6B412Cu, tex1Copy = 0x6B34F8u;

    const uint32_t owner = g.ld32(ring + 0x24u);
    if (owner == 0)
        return finish(0x5C0000u);
    const bool second = g.ld32(ring + 0x28u) != 0;
    const uint32_t record = owner + g.ld32(0x6B416Cu);
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 0x20u}); // wait for the GS

    uint32_t at = g.ld32(packet);
    sq(at, 0x1000000000008004ull, 0xEu); // A+D tag
    g.st32(packet, at + 0x10u);

    uint64_t tex0 = lwu64(record + 8u);
    if ((g.ld8(owner + 0x20u) & 7u) == 2u) // CLUT base from the CSM word
    {
        const uint64_t csm = ld<uint64_t>(rdram, (g.ld32(0x6B3524u) & 1u) ? 0x735290u : 0x735120u);
        tex0 = (tex0 & 0xFFFFFFFFFFFFC000ull) | ((g.ld32(record + 8u) & 0x3FFFu) + ((csm & 0x1FFu) << 5));
    }
    at = g.ld32(packet);
    sq(at, tex0, second ? 7u : 6u);
    at += 0x10u;
    g.st32(packet, at);

    const uint16_t clamp = g.ld16(record + 0x14u);
    uint64_t tex1 = ld<uint64_t>(rdram, tex1Copy) & 0xFFFFF000FFE7FDE3ull;
    st<uint64_t>(rdram, tex1Copy, tex1);
    tex1 |= g.ld8(record + 0x16u) | (static_cast<uint64_t>(clamp & 0xFFFu) << 32) |
            (static_cast<uint64_t>((clamp >> 12) & 3u) << 19);
    st<uint64_t>(rdram, tex1Copy, tex1);
    sq(at, tex1, second ? 0x15u : 0x14u);
    g.st32(packet, at + 0x10u);

    const uint64_t base = g.ld32(record + 8u) & 0x3FFFu;
    const uint64_t levels = g.ld32(ring) != 0 ? (base | (base << 20) | (base << 40)) : 0u; // each MIPTBP level's base
    sq(at + 0x10u, lwu64(record + 0x18u) + levels, second ? 0x35u : 0x34u);
    g.st32(packet, at + 0x20u);
    sq(at + 0x20u, lwu64(record + 0x20u) + levels, second ? 0x37u : 0x36u);
    g.st32(packet, at + 0x30u);
    finish(at + 0x30u);
}
