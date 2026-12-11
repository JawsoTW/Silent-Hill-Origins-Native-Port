// 0x2451C8 PacketImageTransfer2451C8(x, y, dbp, dbw, psm, bytes, flag): asks for 10 quadwords of packet room
// (0x22E958), then adds a GS image transfer setup at the packet pointer (0x6B412C, sq: low 4 bits ignored): a DMA
// tag 0x50000006 with the byte count rounded up to 64, the quadwords at 0x704170 and 0x704140, BITBLTBUF (register
// 0x50: dbp & 0x3FFF at bit 32, dbw at 48, psm at 56 and again at 24, 0xA0000), the quadword at 0x704150, TRXPOS
// (0x52: x low, y high) and the one at 0x704160. The flag (a byte) picks between two identical copies of the code.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2451C8, PacketImageTransfer2451C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    setReg64(ctx, 10, reg64(ctx, 10) & 0xFFu); // the flag is masked first, and stays so in t2
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[21], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint64_t a0 = reg64(ctx, 4), a1 = reg64(ctx, 5), a2 = reg64(ctx, 6), a3 = reg64(ctx, 7);
    const uint64_t t0 = reg64(ctx, 8), t1 = reg64(ctx, 9);

    call(rdram, ctx, runtime, 0x22E958u, {0xA});
    const uint32_t p = g.ld32(0x6B412Cu), q = p & ~0xFu;
    auto put = [&](uint32_t at, uint64_t lo, uint64_t hi) { g.st64(q + at, lo); g.st64(q + at + 8u, hi); };
    auto copy = [&](uint32_t at, uint32_t from) { put(at, g.ld64(from), g.ld64(from + 8u)); };
    const uint64_t bytes = static_cast<uint32_t>(static_cast<uint32_t>(t1) + 0x3Fu) & ~0x3Fu;
    const uint64_t psm = static_cast<uint32_t>(t0);
    const uint64_t bitbltbuf = (psm << 56) | (a3 << 48) | ((a2 & 0x3FFFu) << 32) | (psm << 24) | 0xA0000u;

    put(0, (bytes << 32) | 0x50000006u, 0);
    copy(0x10, 0x704170u);
    copy(0x20, 0x704140u);
    put(0x30, bitbltbuf, 0x50);
    copy(0x40, 0x704150u);
    put(0x50, (a1 << 32) | static_cast<uint32_t>(a0), 0x52);
    copy(0x60, 0x704160u);
    g.st32(0x6B412Cu, p + 0x70u);
    std::memcpy(&ctx->r[2], mem(rdram, 0x704160u), 16); // v0: the last quadword copied
    return retVoid(ctx);
}
