// 0x307490 WriteMaterialPacket (mat): after 0x22EF58(0, 13) appends to the packet at 0x6B412C: a DMA tag (0x1000000A); the
// alpha-test flag (mat +0x47 not 0xFF, or 0x6B4134; bit 6 of 0x6B3510, kept at gp-0x6F34); the TEST register word at
// 0x5C0F90 with bits 47-57 = 0x6B3510 | +0x29 (stored back too); three VIF UNPACKs (0x3FB / 0x3FC / 0x3FD) of: the
// colour +0x44..+0x47 as floats (rgb scaled by 1/255 or 0x3B011B50 with flag 0x10, alpha by 0x3B011B50); the
// vector at +0x3C times 255 with +0x1C; the blend mode words (0x5C1010 / 0x5C1020, or 0x5C1030 / 0x5C1040 with mode
// bit 3 for the 0x6B3560 / 0x6B3564 cases) and a mode word (0x6B3558 / 0x6B355C, 0x20 for pipeline 3); +0x2B the
// texture slot (+0x28 bits 3-5), its texture (+4 -> +0x18 table) as a new TEX0 when it changed (0x6B3554); the mesh
// header (+0x30 -> +0): +0x1C = 1, the instance word; then with interrupts off its +0x18 count up, and +0x1C up
// (the first time 0x22E5F8 queues it); returns 1
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x307490, WriteMaterialPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28); // gp-relative globals below
    const Frame frame(ctx, 0x20);
    jal(rdram, ctx, runtime, 0x22EF58u, {0, 0xD});
    const uint32_t cursor = 0x6B412Cu, flags = 0x6B3510u;
    auto put = [&](uint64_t lo, uint64_t hi) { // one quadword at the packet cursor
        const uint32_t p = g.ld32(cursor);
        g.st64(p, lo);
        g.st64(p + 8, hi);
        g.st32(cursor, p + 0x10);
    };
    auto copy = [&](uint32_t from) { put(g.ld64(from), g.ld64(from + 8)); };
    auto packFloats = [&](float w0, float w1, float w2, float w3) {
        uint32_t w[4];
        std::memcpy(&w[0], &w0, 4);
        std::memcpy(&w[1], &w1, 4);
        std::memcpy(&w[2], &w2, 4);
        std::memcpy(&w[3], &w3, 4);
        put(w[0] | static_cast<uint64_t>(w[1]) << 32, w[2] | static_cast<uint64_t>(w[3]) << 32);
    };
    put(0x1000000Au, 0);
    put(0, 0x6C0103FA01000404ull); // STCYCL 4/4, UNPACK V4-32 at 0x3FA

    const uint32_t alphaTest = (g.ld8(mat + 0x47) ^ 0xFF) != 0;
    g.st32(gp - 0x6F34, alphaTest);
    if ((alphaTest | g.ld32(0x6B4134u)) != 0)
        g.st64(flags, g.ld64(flags) | 0x40);
    else
        g.st64(flags, g.ld64(flags) & ~0x40ull);
    const uint64_t test = (g.ld64(0x5C0F90u) & 0xFC007FFFFFFFFFFFull) |
                          (static_cast<uint64_t>((g.ld32(flags) | g.ld8(mat + 0x29)) & 0x7FF) << 47);
    const uint64_t testHi = g.ld64(0x5C0F98u);
    g.st64(0x5C0F90u, test);
    g.st64(0x5C0F98u, testHi);
    put(test, testHi);

    put(0, 0x6C0103FB01000404ull);
    const float scale = (g.ld64(flags) & 0x10) != 0 ? fbits(0x3B011B50u) : fbits(0x3B808081u);
    const float alphaScale = fbits(0x3B011B50u);
    packFloats(mul_s(static_cast<float>(g.ld8(mat + 0x44)), scale), mul_s(static_cast<float>(g.ld8(mat + 0x45)), scale),
               mul_s(static_cast<float>(g.ld8(mat + 0x46)), scale), mul_s(static_cast<float>(g.ld8(mat + 0x47)), alphaScale));

    put(0, 0x6C0103FC01000404ull);
    const uint32_t vec = g.ld32(mat + 0x3C);
    const float k = fbits(0x437F0001u);
    const float w = g.ldf(mat + 0x1C);
    packFloats(mul_s(g.ldf(vec), k), mul_s(g.ldf(vec + 4), k), mul_s(g.ldf(vec + 8), k), w);
    ctx->f[0] = w;

    uint32_t mode = g.ld8(mat + 0x28) & 7;
    put(0, 0x6C0303FD01000404ull);
    const bool other = (g.ld32(0x6B3560u) != 0 && (mode & 4) == 0) || (g.ld32(0x6B3564u) != 0 && (mode & 4) != 0);
    if (other)
    {
        mode |= 8;
        copy(0x5C1030u);
        copy(0x5C1040u);
    }
    else
    {
        copy(0x5C1010u);
        copy(0x5C1020u);
    }
    g.st32(gp - 0x7B18, 0);
    if (g.ld32(0x6B4140u) == 3)
        g.st32(0x6B3558u, 0x20);
    put(mode, static_cast<uint64_t>(g.ld32(0x6B355Cu)) << 32 | g.ld32(0x6B3558u));

    const uint32_t bits = g.ld8(mat + 0x28);
    const uint8_t slot = static_cast<uint8_t>((((bits & 0x10) | (bits & 8)) >> 2) | ((bits & 0x20) >> 5));
    g.st8(mat + 0x2B, slot);
    const uint32_t tex = g.ld32(slot * 4 + g.ld32(g.ld32(mat + 4) + 0x18));
    if (g.ld32(0x6B3554u) != tex)
    {
        put(static_cast<uint64_t>(tex) << 32 | 0x50000000u, 0);
        g.st32(0x6B3554u, tex);
    }

    g.st32(g.ld32(g.ld32(mat + 0x30)) + 0x1C, 1);
    const uint32_t mesh = g.ld32(g.ld32(mat + 0x30));
    const uint32_t entry = mesh + 0x18;
    put(static_cast<uint64_t>(g.ld32(entry + 8)) << 32 | 0x50000000u,
        static_cast<uint64_t>(g.ld32(g.ld32(mat + 4) + 0x14) | 0x2000000u) << 32 | 0x3000000u);
    do
        ctx->cop0_status &= ~0x10000u; // di; sync.p
    while ((ctx->cop0_status & 0x10000u) != 0);
    g.st32(mesh + 0x18, g.ld32(mesh + 0x18) + 1);
    ctx->cop0_status |= 0x10000u; // ei
    const uint32_t uses = g.ld32(entry + 4) + 1;
    g.st32(entry + 4, uses);
    if (uses == 1)
    {
        setReg(ctx, 5, mesh);
        setReg(ctx, 6, 0x2000000u);
        setReg(ctx, 7, 0x3000000u);
        setReg(ctx, 8, 0x50000000u);
        setReg(ctx, 9, 1);
        setReg(ctx, 10, entry);
        jal(rdram, ctx, runtime, 0x22E5F8u, {entry});
    }
    ret(ctx, 1);
}
