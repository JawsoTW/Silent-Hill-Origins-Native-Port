// 0x241F40 BeginImageUpload241F40(rows, width, depth, dest, tex): starts an image upload packet.
// Opens it with 0x22EF58 BeginPacket(0, rows * ((depth + 15) >> 4) + width * depth + 9 + 0xC, or + 0xD when tex
// differs from the last one at gp - 0x7B1C). Then writes at the packet pointer (the word at 0x6B412C; sq, low 4
// address bits ignored, the pointer moved on after each qword):
//   the DMA tag at 0x5C0F70, the GIF tag {0x01000404, 0x11000000}, the qwords at 0x5C1100 and 0x5C1120,
//   the BITBLTBUF qword at 0x5C0F90 after putting ((the 64-bit word at 0x6B3510 | dest) & 0x7FF) into bits 15..25 of
//   its word +4, the qword at 0x5C10F0 or 0x5C10E0 (bit 4 of 0x6B3510 set or not),
//   then (the pointer read again) the DMA tag at 0x5C0F70 and the qword at 0x5C10B0,
//   and when tex is new: {(tex << 32) | 0x50000000, 0}, keeping tex at gp - 0x7B1C.
// Returns 1.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include <cstring>

PS2X_DECOMP(0x241F40, BeginImageUpload241F40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kPacket = 0x6B412Cu;
    const uint32_t gp = reg(ctx, 28), lastTex = gp - 0x7B1Cu;
    const uint32_t rows = reg(ctx, 4), width = reg(ctx, 5), depth = reg(ctx, 6);
    const uint64_t dest = reg64(ctx, 7), tex = reg64(ctx, 8);
    auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    auto set128 = [&](int n, __m128i v) { std::memcpy(&ctx->r[n], &v, 16); };
    auto upper = [&](int n, __m128i v) { std::memcpy(reinterpret_cast<uint8_t *>(&ctx->r[n]) + 8, reinterpret_cast<uint8_t *>(&v) + 8, 8); };
    auto read128 = [&](uint32_t addr) { return READ128(addr & ~0xFu); };
    auto put = [&](uint32_t to, __m128i v) { WRITE128(to & ~0xFu, v); };

    // the packet size
    const uint32_t blocks = (depth + 0xFu) >> 4;
    const uint32_t bytes = mult(width, depth);
    const uint32_t base = mult(rows, blocks) + bytes + 9u;
    const uint64_t changed = sext(g.ld32(lastTex)) ^ tex;
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    setReg(ctx, 2, blocks);
    setReg64(ctx, 9, changed);
    setReg64(ctx, 17, tex);
    setReg64(ctx, 16, dest);
    setReg(ctx, 3, base + 0xDu);
    setReg(ctx, 4, 0);
    setReg(ctx, 5, changed != 0 ? base + 0xDu : base + 0xCu);
    call(rdram, ctx, runtime, 0x22EF58u, {});

    const uint32_t p = g.ld32(kPacket);
    put(p, read128(0x5C0F70u));
    const uint32_t q = p + 0x10u;
    g.st32(kPacket, q);
    put(q, _mm_set_epi64x(0x11000000, 0x01000404));
    g.st32(kPacket, q + 0x10u);
    put(q + 0x10u, read128(0x5C1100u));
    g.st32(kPacket, q + 0x20u);
    put(q + 0x20u, read128(0x5C1120u));
    g.st32(kPacket, q + 0x30u);
    // BITBLTBUF: the destination base
    const uint32_t dbp = static_cast<uint32_t>((g.ld64(0x6B3510u) | (dest & 0xFFFFFFFFu)) & 0x7FFu);
    g.st32(0x5C0F94u, (g.ld32(0x5C0F94u) & 0xFC007FFFu) | (dbp << 15));
    put(q + 0x30u, read128(0x5C0F90u));
    g.st32(kPacket, q + 0x40u);
    const uint32_t sel = (g.ld64(0x6B3510u) & 0x10u) != 0 ? 0x5C10F0u : 0x5C10E0u;
    const __m128i selected = read128(sel);
    put(q + 0x40u, selected);
    g.st32(kPacket, q + 0x50u);

    const uint32_t r = g.ld32(kPacket);
    put(r, read128(0x5C0F70u));
    const uint32_t s = r + 0x10u;
    g.st32(kPacket, s);
    const __m128i tail = read128(0x5C10B0u);
    put(s, tail);
    g.st32(kPacket, s + 0x10u);
    const uint64_t texShifted = tex << 32;
    set128(4, _mm_set_epi64x(0x11000000, static_cast<int64_t>(texShifted)));
    upper(2, tail);
    upper(3, selected);
    setReg(ctx, 3, 0x5C10B0u);
    if (sext(g.ld32(lastTex)) != tex)
    {
        const uint64_t tag = texShifted | 0x50000000u;
        put(s + 0x10u, _mm_set_epi64x(0, static_cast<int64_t>(tag)));
        g.st32(kPacket, s + 0x20u);
        g.st32(lastTex, static_cast<uint32_t>(tex));
        set128(4, _mm_set_epi64x(0, static_cast<int64_t>(tag)));
        setReg64(ctx, 3, 0);
    }
    setReg(ctx, 5, s);
    setReg(ctx, 6, 0x5C0000u);
    setReg(ctx, 7, q);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg(ctx, 2, 1);
    ctx->pc = reg(ctx, 31);
}
