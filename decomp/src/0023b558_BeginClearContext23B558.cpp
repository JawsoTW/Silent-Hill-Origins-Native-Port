// 0x23B558 BeginClearContext23B558(mode) (before a camera clear, 0x23BD00: points the GS at the raster to clear).
// The saved FRAME_1 *(0x6B34C8) is first set from *(0x735120) (when *(0x6B3524) bit 0 is set) or *(0x735290).
// Makes room in the packet (0x22EF58(0x80000000, 0x20)) and writes at the packet pointer *(0x6B412C) a GIF tag for 6
// A+D registers; the moved pointer goes to gp - 0x6F44 (the same word in the game), while the next writes still use
// the old one. Each register is a 64-bit value with its number in the high half:
//   - mode 2: FRAME_1 with only the low word of *(0x6B34C8) (no draw mask), ZBUF_1 *(0x6B34C0) with ZMSK set (bit
//     32), TEST_1 *(0x6B34D0) with bits 0 / 14 / 16 cleared and 16-17 set (always pass, no alpha test); then at
//     *(0x6B412C) DTHE 1 when the raster's depth (+0x14) is 16 or 4, else 0.
//   - otherwise: ZBUF_1 with ZMSK cleared, FRAME_1 with all of the high word set (everything masked), TEST_1 with bits
//     0 / 14 / 18 cleared and 16-17 set, DTHE 0.
// Then PRMODECONT 0x44 (register 0x42 ... the pair as the game writes it), the old *(0x6B34F8) saved at 0x6B3F48 and
// written back with bits 5-8 set to 3 (0x60), and XYOFFSET_1 from the raster's +0x1C / +0x1E (12 bits each, as 12.4
// fixed point); with the field flag *(0x6B4131) set, interrupts are off while bit 35 becomes *(0x6B4132) ^
// (*(0x6B415D) & 1) ^ *(0x6B415C) (all 8 bits, shifted up by 35). Returns the packet pointer after the last quad.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x23B558, BeginClearContext23B558, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto quad = [&](uint32_t at, uint64_t lo, uint64_t hi)
    {
        st<uint64_t>(rdram, at & ~15u, lo);
        st<uint64_t>(rdram, (at & ~15u) + 8u, hi);
    };
    auto advance = [&](uint32_t to) { g.st32(0x6B412Cu, to); };

    const uint64_t mode = reg64(ctx, 4);
    st<uint64_t>(rdram, 0x6B34C8u, ld<uint64_t>(rdram, (g.ld32(0x6B3524u) & 1u) ? 0x735120u : 0x735290u));
    setReg64(ctx, 16, mode);
    call(rdram, ctx, runtime, 0x22EF58u, {0x80000000u, 0x20u});

    const uint32_t old = g.ld32(0x6B412Cu);
    quad(old, 0x1000000000008006ull, 0xE); // GIF tag: NLOOP 6, EOP, one A+D register
    const uint32_t a1 = old + 0x10u;
    g.st32(reg(ctx, 28) - 0x6F44u, a1);
    if (mode == 2u)
    {
        quad(a1, g.ld32(0x6B34C8u), 0x4C); // FRAME_1, low word only
        advance(a1 + 0x10u);
        quad(a1 + 0x10u, ld<uint64_t>(rdram, 0x6B34C0u) | 0x100000000ull, 0x4E); // ZBUF_1, ZMSK
        advance(a1 + 0x20u);
        quad(a1 + 0x20u, (ld<uint64_t>(rdram, 0x6B34D0u) & 0xFFFFFFFFFFFABFFEull) | 0x30000u, 0x47); // TEST_1
        advance(a1 + 0x30u);
        const uint32_t depth = g.ld32(g.ld32(0x6B3F30u) + 0x14u);
        const uint32_t at = g.ld32(0x6B412Cu);
        quad(at, (depth == 0x10u || depth == 4u) ? 1u : 0u, 0x45); // DTHE
        advance(at + 0x10u);
    }
    else
    {
        quad(a1, ld<uint64_t>(rdram, 0x6B34C0u) & 0xFFFFFFFEFFFFFFFFull, 0x4E); // ZBUF_1, ZMSK clear
        advance(a1 + 0x10u);
        quad(a1 + 0x10u, ld<uint64_t>(rdram, 0x6B34C8u) | 0xFFFFFFFF00000000ull, 0x4C); // FRAME_1, all masked
        advance(a1 + 0x20u);
        quad(a1 + 0x20u, (ld<uint64_t>(rdram, 0x6B34D0u) & 0xFFFFFFFFFFFBBFFEull) | 0x30000u, 0x47); // TEST_1
        advance(a1 + 0x30u);
        quad(a1 + 0x30u, 0, 0x45); // DTHE
        advance(a1 + 0x40u);
    }
    uint32_t at = g.ld32(0x6B412Cu);
    quad(at, 0x44, 0x42);
    advance(at + 0x10u);

    const uint64_t test = ld<uint64_t>(rdram, 0x6B34F8u);
    st<uint64_t>(rdram, 0x6B3F48u, test);
    st<uint64_t>(rdram, 0x6B34F8u, (test & ~0x1E0ull) | 0x60u);
    const uint32_t raster = g.ld32(0x6B3F30u);
    const uint8_t field = g.ld8(0x6B4131u);
    uint64_t offset = (static_cast<uint64_t>(g.ld16(raster + 0x1Cu) & 0xFFFu) << 4) |
                      (static_cast<uint64_t>(g.ld16(raster + 0x1Eu) & 0xFFFu) << 36);
    uint64_t a0 = sext(raster);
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
    at = g.ld32(0x6B412Cu);
    quad(at, offset, 0x18); // XYOFFSET_1
    setReg64(ctx, 4, a0);
    setReg(ctx, 5, field);
    setReg64(ctx, 6, offset);
    const uint64_t v1[2] = {offset, 0x18};
    std::memcpy(&ctx->r[3], v1, 16);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    advance(at + 0x10u);
    setReg(ctx, 2, at + 0x10u);
    ctx->pc = reg(ctx, 31);
}
