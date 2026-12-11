// 0x22E6B8 SendFlushPacket22E6B8(target, flags): reserves room (0x22EF58(0, 0x18)) and writes 24 quadwords at the
// packet pointer (0x6B412C): a DMA cnt tag of 0x17 quadwords with VIF FLUSH / DIRECT 2, a GIF tag (one A+D) with a
// write of 0 to register 0x7F, VIF FLUSHA, and 20 quadwords of VIF NOPs. If the GS is behind (0x6B3F08) it lets it
// drain (0x22E120). Marks gp - 0x7168, ends the packet with 0x22E3E0(target, 0x40, or 0x41 with flags bit 0), and
// with interrupts off counts 0x6B415D up and, when no DMA handler is running (0x6B3EF8 and 0x6B415C clear), starts
// the next transfer (0x22D460(-1)). Interrupts back on.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x22E6B8, SendFlushPacket22E6B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint64_t target = reg64(ctx, 4);
    const uint32_t flags = reg(ctx, 5) & 0xFFu;
    setReg64(ctx, 16, target); // s0 / s1 as the game keeps them (callees save them)
    setReg64(ctx, 17, flags);
    call(rdram, ctx, runtime, 0x22EF58u, {0u, 0x18u});

    uint32_t p = g.ld32(0x6B412Cu);
    auto put = [&](uint64_t lo, uint64_t hi)
    {
        const uint32_t at = p & ~0xFu; // sq
        g.st64(at, lo);
        g.st64(at + 8u, hi);
        p += 0x10u;
    };
    put(0x10000017ull, 0x5000000211000000ull); // DMA cnt, 0x17 qw | VIF FLUSH, DIRECT 2
    put(0x1000000000008001ull, 0xEull);        // GIF tag: NLOOP 1, EOP, one A+D
    put(0, 0x7F);                              // A+D: 0 to register 0x7F
    put(0, 0x13000000ull);                     // VIF NOP, NOP, NOP, FLUSHA
    for (int i = 0; i < 20; ++i)
        put(0, 0);
    g.st32(0x6B412Cu, p);
    setReg64(ctx, 4, 0);
    setReg64(ctx, 5, sext(p));
    if (g.ld8(0x6B3F08u) != 0)
        call(rdram, ctx, runtime, 0x22E120u, {});
    g.st8(reg(ctx, 28) - 0x7168u, 1);
    setReg64(ctx, 4, target); // all 64 bits, as the game passes s0
    setReg64(ctx, 5, (flags & 1u) ? 0x41u : 0x40u);
    call(rdram, ctx, runtime, 0x22E3E0u, {});

    ctx->cop0_status &= ~0x10000u; // di (it waits until Status shows interrupts off)
    g.st8(0x6B415Du, static_cast<uint8_t>(g.ld8(0x6B415Du) + 1));
    // v0 is left as the last flag read (nonzero) or the handler's answer
    uint64_t v0 = g.ld8(0x6B3EF8u);
    if (v0 == 0)
        v0 = g.ld8(0x6B415Cu);
    if (v0 == 0)
        v0 = g.ld8(0x6B3EF8u);
    if (v0 == 0)
    {
        call(rdram, ctx, runtime, 0x22D460u, {0xFFFFFFFFu});
        v0 = reg64(ctx, 2);
    }
    ctx->cop0_status |= 0x10000u; // ei
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, v0);
    ctx->pc = reg(ctx, 31);
}
