// 0x242530 InitGsPackets242530() (builds the fixed GIF / DMA packets at 0x5C0F40..0x5C1120): the tags and register
// lists are constants; the screen (*(0x6B3498): width +0, height +4) gives the two scales at 0x5C1070 / 0x5C1074,
// size / (2047.9999 - size / 2), and 0x5C10E0..0x5C10FC get the factors 1.00004 / 0.50200. gp - 0x7B04 and gp - 0x7B08
// become the largest n whose packet (12 (n + 1) + 3 ((n + 16) / 16) + 0x20 quads) stays under 0x1FF; then the data
// cache over 0x5C0FC0.. is written back (0x321B90).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x242530, InitGsPackets242530, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    static const uint32_t kAt[8] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a, lo); st<uint64_t>(rdram, a + 8u, hi); };
    float *f = ctx->f;
    const uint32_t gp = reg(ctx, 28);

    sq(0x5C1110u, 0x1000000Du, 0x6C0D03F000000000ull);
    sq(0x5C1100u, 0x10000003u, 0x6C0303F900000000ull);
    sq(0x5C1000u, 0, 0);
    f[2] = fbits(0x44FFFDFFu); // 2047.9999
    const uint32_t screen = g.ld32(0x6B3498u);
    int32_t size = static_cast<int32_t>(g.ld32(screen));
    f[1] = cvtsw(size);
    f[0] = cvtsw(size >> 1);
    f[0] = sub_s(f[2], f[0]);
    f[1] = div_s(f[1], f[0]);
    g.stf(0x5C1070u, f[1]);
    size = static_cast<int32_t>(g.ld32(screen + 4u));
    sq(0x5C0F90u, 0x3000400000000001ull, 0x412u);
    f[0] = cvtsw(size);
    f[1] = cvtsw(size >> 1);
    sq(0x5C0F60u, 0x10000001u, 0);
    sq(0x5C0F80u, 0x60000001u, 0);
    sq(0x5C0F70u, 0x10000001u, 0);
    f[2] = sub_s(f[2], f[1]);
    f[0] = div_s(f[0], f[2]);
    f[3] = fbits(0x3F008312u); // 0.50200
    f[4] = fbits(0x3F800149u); // 1.00004
    g.stf(0x5C1074u, f[0]);
    sq(0x5C0F50u, 0x1000000Au, 0);
    sq(0x5C0FE0u, 0x1500000011000000ull, 0);
    sq(0x5C0F40u, 0x1700000010000000ull, 0);
    sq(0x5C10C0u, 0, 0x11000000u);
    sq(0x5C10D0u, 0x10000000u, 0);
    sq(0x5C10B0u, 0x020001E103000000ull, 0);
    g.stf(0x5C10ECu, f[3]);
    g.stf(0x5C10F0u, f[3]);
    g.stf(0x5C10FCu, f[3]);
    g.stf(0x5C10E0u, f[4]);
    g.stf(0x5C10E8u, f[4]);
    g.stf(0x5C10F4u, f[3]);
    g.stf(0x5C10F8u, f[3]);
    g.stf(0x5C10E4u, f[4]);

    auto largest = [&](uint32_t at) // counts up while the packet still fits; leaves the last n that did
    {
        g.st32(at, 0);
        uint32_t n;
        for (;;)
        {
            n = g.ld32(at);
            const uint32_t quads = ((n + 0x10u) >> 4) * 3u + 0x20u + (n + 1u) * 12u;
            g.st32(at, n + 1u);
            if (quads >= 0x1FFu)
                break;
        }
        return n;
    };
    g.st32(gp - 0x7B04u, largest(gp - 0x7B04u));
    const uint32_t n2 = largest(gp - 0x7B08u);
    sq(0x5C0FB0u, 0x1100000011000000ull, 0x11000000u);
    sq(0x5C0FF0u, 0x11000000u, 0);
    g.st32(gp - 0x7B08u, n2);
    g.st32(0x5C0FD0u, 0);
    sq(0x5C0FC0u, 0x10000001u, 0x6C0103D401000404ull);
    g.st32(0x5C0FD4u, 0);
    g.st32(0x5C0FD8u, 0);
    g.st32(0x5C0FDCu, 0);
    {
        const uint64_t a2[2] = {0x10000001u, 0x6C0103D401000404ull}, a3[2] = {0x11000000u, 0};
        std::memcpy(&ctx->r[6], a2, 16); // the registers as the game leaves them for the (faked) cache call
        std::memcpy(&ctx->r[7], a3, 16);
        setReg(ctx, 8, n2);
        setReg64(ctx, 9, 0x6C0103D401000404ull);
        setReg(ctx, 10, 0x5C0000u);
        setReg(ctx, 11, 0x5C0FE0u);
    }
    call(rdram, ctx, runtime, 0x321B90u, {0x5C0FC0u, 0x5C105Fu});
    for (int i = 0; i < 8; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
    std::memcpy(&ctx->r[30], &rdram[frame.at(0x10)], 16);
    ctx->pc = reg(ctx, 31);
}
