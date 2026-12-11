// 0x23BB70 EndClearContext23BB70() (after a camera clear, 0x23BD00: puts the GS drawing context back). Makes room
// in the packet (0x22EF58(0x80000000, 0x20)), then writes at the packet pointer *(0x6B412C) a GIF tag for 5 A+D
// registers (EOP, NLOOP 5) and FRAME_1 = *(0x6B34C8), ZBUF_1 = *(0x6B34C0), ALPHA_1 = *(0x6B3500), each a 64-bit
// value with its register number in the high half. TEST_1 comes back as *(0x6B34F8) with its alpha-test bits
// (0x1E0) taken from *(0x6B3F48), kept at gp - 0x7B78. Then XYOFFSET_1 and register 0x19 both get *(0x6B34D8) with
// bit 35 cleared; when the field flag *(0x6B4131) is set, interrupts are off (di, waiting for Status.EIE to drop)
// while bit 35 becomes *(0x6B4132) ^ (*(0x6B415D) & 1) ^ *(0x6B415C) (shifted up by 35, all 8 bits). Clears
// *(0x6B4138). The packet pointer moves on by 0x50; v0 holds the last quad.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x23BB70, EndClearContext23BB70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto quad = [&](uint32_t at, uint64_t lo, uint64_t hi)
    {
        st<uint64_t>(rdram, at & ~15u, lo);
        st<uint64_t>(rdram, (at & ~15u) + 8u, hi);
    };
    auto advance = [&](uint32_t to) { g.st32(0x6B412Cu, to); };

    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 0x20u});

    uint32_t packet = g.ld32(0x6B412Cu);
    quad(packet, 0x1000000000008005ull, 0xE); // GIF tag: NLOOP 5, EOP, one A+D register
    packet += 0x10u;
    advance(packet);
    quad(packet, ld<uint64_t>(rdram, 0x6B34C8u), 0x4C); // FRAME_1
    advance(packet + 0x10u);
    quad(packet + 0x10u, ld<uint64_t>(rdram, 0x6B34C0u), 0x4E); // ZBUF_1
    advance(packet + 0x20u);
    quad(packet + 0x20u, ld<uint64_t>(rdram, 0x6B3500u), 0x42); // ALPHA_1
    packet += 0x30u;
    advance(packet);

    uint64_t test = (ld<uint64_t>(rdram, 0x6B34F8u) & ~0x1E0ull) | (ld<uint64_t>(rdram, 0x6B3F48u) & 0x1E0u);
    uint64_t offset = ld<uint64_t>(rdram, 0x6B34D8u) & 0xFFFFFFF7FFFFFFFFull;
    const uint8_t field = g.ld8(0x6B4131u);
    st<uint64_t>(rdram, reg(ctx, 28) - 0x7B78u, test);
    uint64_t a0 = test;
    if (field != 0)
    {
        ctx->cop0_status &= ~0x10000u; // di, then wait for Status.EIE to read back clear
        while ((ctx->cop0_status & 0x10000u) != 0)
            ctx->cop0_status &= ~0x10000u;
        a0 = g.ld8(0x6B415Cu);
        const uint64_t bit = static_cast<uint64_t>(g.ld8(0x6B4132u) ^ (g.ld8(0x6B415Du) & 1u) ^ g.ld8(0x6B415Cu));
        ctx->cop0_status |= 0x10000u; // ei
        offset |= bit << 35;
    }
    quad(packet, offset, 0x18); // XYOFFSET_1
    packet += 0x10u;
    advance(packet);
    quad(packet, offset, 0x19);
    packet += 0x10u;
    advance(packet);
    g.st32(0x6B4138u, 0);

    setReg64(ctx, 4, a0);
    setReg(ctx, 5, field);
    setReg64(ctx, 6, offset);
    setReg(ctx, 3, packet);
    const uint64_t v0[2] = {offset, 0x19};
    std::memcpy(&ctx->r[2], v0, 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
