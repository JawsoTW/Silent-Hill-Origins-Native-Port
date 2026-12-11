// 0x238718 InitFadeTables238718() (builds four 0xE0-byte GS packets at 0x703CD0 / 0x703DB0 / 0x703E90 / 0x703F70):
// COP2 is made usable (Status bit 30), each packet gets the same three header quads (+0, +0x10, +0x70), then for
// i = 0..95 three 96-step ramps go in as halfwords << 4: 255 - i * 2.6842 (float, truncated), and 255 - 256 * x and
// 255 - 256 * x * x in double precision (x = i / 95; the soft-float helpers 0x1F8150 float to double, 0x26C850 multiply,
// 0x1F7970 subtract, 0x1F7CF8 double to int). Entry (95 - i) / 2 of each ramp is filled from +0x1C (packets 1, 2, 3)
// when 95 - i is even, from +0x80 when odd. The packets are written back from the cache (0x321B90) and the GS state
// set: 0x6B4168 = the first packet, 0x6B3F18 = 0x59, 0x6B3F20 = 0, 0x6B3F1C = 0x500 when 0x5C0CD8 is 0x20 else 0x100.
// Returns 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: PS2Recomp's mtc0 Status keeps only the bits in 0xFF57FFFF (cop0_status); the EE's register has its
// own read-only bits.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x238718, InitFadeTables238718, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    static const uint32_t kAt[9] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0-s7, fp
    for (int i = 0; i < 9; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[i < 8 ? 16 + i : 30], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    for (int k = 0; k < 4; ++k)
        g.stf(frame.at(0xA0u + 8u * k), ctx->f[20 + k]);
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    auto setQ = [&](int r, uint64_t lo, uint64_t hi) { std::memcpy(&ctx->r[r], &lo, 8); std::memcpy(reinterpret_cast<uint8_t *>(&ctx->r[r]) + 8, &hi, 8); };

    ctx->cop0_status = (ctx->cop0_status | 0x40000000u) & 0xFF57FFFFu; // COP2 usable
    const uint32_t p[4] = {0x703CD0u, 0x703DB0u, 0x703E90u, 0x703F70u};
    static const uint32_t kOrder[4] = {0, 3, 2, 1}; // the order the game stores the header quads in
    for (uint32_t k : kOrder)
        sq(p[k], 0xF000000Dull, 0x0500000001000102ull);
    for (uint32_t k : {0u, 3u, 2u, 1u})
        sq(p[k] + 0x10u, 0x3F3F3F3F20000000ull, 0x71304001ull);
    for (uint32_t k : {3u, 0u, 2u, 1u})
        sq(p[k] + 0x70u, 0, 0x7130420200000000ull);
    // what the registers hold going into the loop (the helpers may keep or change them)
    setReg64(ctx, 4, p[0]);
    setReg64(ctx, 5, p[3]);
    setReg64(ctx, 6, 0);
    setQ(7, 0, 0x7130420200000000ull);
    setReg64(ctx, 8, 0x7130420200000000ull);
    setReg64(ctx, 9, 0x3F3F3F3F20000000ull);

    const float step = fbits(0x402BC9EFu), top = 255.0f, last = 95.0f;
    ctx->f[23] = step; // the loop's constants and x live in f20-f23 across the helper calls
    ctx->f[22] = top;
    ctx->f[21] = last;
    const uint64_t d256 = 0x4070000000000000ull, d255 = 0x406FE00000000000ull; // 256.0, 255.0
    auto ramp = [&](float x) // (int)(255.0 - 256.0 * (double)x), soft-float
    {
        ctx->f[12] = x;
        call(rdram, ctx, runtime, 0x1F8150u);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg64(ctx, 4, d256);
        call(rdram, ctx, runtime, 0x26C850u);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg64(ctx, 4, d255);
        call(rdram, ctx, runtime, 0x1F7970u);
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1F7CF8u);
        return static_cast<uint16_t>(reg(ctx, 2) << 4);
    };
    for (int32_t i = 0; i < 0x60; ++i)
    {
        const int32_t back = 0x5F - i;
        const uint32_t at = static_cast<uint32_t>(back >> 1) << 1;
        const bool odd = (back & 1) != 0;
        const uint32_t a = odd ? p[0] + 0x80u : p[0] + 0x1Cu, b = odd ? p[1] + 0x80u : p[1] + 0x1Cu,
                       c = odd ? p[2] + 0x80u : p[2] + 0x1Cu;
        float fi = cvtsw(i);
        ctx->f[0] = mul_s(fi, step);
        const float x = div_s(fi, last);
        ctx->f[20] = x;
        ctx->f[0] = sub_s(top, ctx->f[0]);
        const int32_t lin = cvtws(ctx->f[0]);
        std::memcpy(&ctx->f[1], &lin, 4);
        g.st16(a + at, static_cast<uint16_t>(static_cast<uint32_t>(lin) << 4));
        const uint16_t r1 = ramp(x);
        g.st16(b + at, r1);
        const uint16_t r2 = ramp(mul_s(x, x));
        g.st16(c + at, r2);
    }
    for (uint32_t k = 0; k < 4; ++k)
        call(rdram, ctx, runtime, 0x321B90u, {p[k], p[k] + 0x15Fu}); // write the packets back from the cache
    const uint32_t mode = g.ld32(0x5C0CD8u);
    g.st32(0x6B4168u, p[0]);
    g.st32(0x6B3F18u, 0x59);
    g.st32(0x6B3F20u, 0);
    g.st32(0x6B3F1Cu, mode == 0x20u ? 0x500u : 0x100u);

    for (int i = 0; i < 9; ++i)
        std::memcpy(&ctx->r[i < 8 ? 16 + i : 30], &rdram[frame.at(kAt[i])], 16);
    for (int k = 0; k < 4; ++k)
        ctx->f[20 + k] = g.ldf(frame.at(0xA0u + 8u * k));
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ret(ctx, 1);
}
