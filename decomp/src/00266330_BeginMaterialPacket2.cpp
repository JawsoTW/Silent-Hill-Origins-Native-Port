// 0x266330 BeginMaterialPacket2(mat): a byte-identical copy of 0x2657B8 BeginMaterialPacket. It writes a
// material's GS setup into the packet at 0x6B412C (each quad moves the pointer on by 0x10). After 0x22EF58(0, 0xD):
// - a tag {0x1000000A, 0}; mat+0x47 = 0xFE; a GIF tag {0, 0x6c0103fa01000404}. gp-0x6F34 = (mat+0x47 != 0xFF);
//   0x6B3510 gets 0x40 when that or 0x6B4134 is set, else loses it.
// - the 0x5C0F90 quad with bits 47-57 of its low half replaced by (0x6B3510 | mat+0x29) & 0x7FF (kept at
//   0x5C0F90 too).
// - a GIF tag {0, 0x6c0103fb01000404} and the colour mat+0x44..+0x47 as floats: r, g, b times 1/128.5 (1/255.5
//   with 0x6B3510 bit 0x10), a times 1/255.5.
// - a GIF tag {0, 0x6c0103fc01000404} and the vector at mat+0x3C times 255.00002, with mat+0x1C as w.
// - a GIF tag {0, 0x6c0303fd01000404}, then the 0x5C1030 / 0x5C1040 quads when 0x6B3560 is set and mode
//   (mat+0x28 & 7) has no 4, or 0x6B3564 is set and it has (mode gets 8), else 0x5C1010 / 0x5C1020.
// - gp-0x7B18 = 0; 0x6B3558 = 0x20 when 0x6B4140 is 3; the quad {mode, 0x6B3558 | 0x6B355C << 32}.
// - mat+0x2B = (+0x14 of the object at 0x706AD4 != 1); the texture word (+0x18 table of mat+4, by that byte)
//   goes out as {word << 32 | 0x50000000, 0} when it is not 0x6B3554's (which takes it).
// - the buffer b = *(mat+0x30): b+0x1C = 1, the quad {b+0x20 << 32 | 0x50000000, (mat+4)+0x14 | 0x2000000 << 32
//   | 0x3000000}; b+0x18 += 1 with interrupts off; b+0x1C += 1 and, when it becomes 1, 0x22E5F8(b+0x18, b,
//   0x2000000, 0x3000000, 0x50000000, 1, b+0x18). Returns 1.
// 0x20-byte frame: ra +0, s0 +0x10.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"

namespace
{
const uint32_t kPacketPtr = 0x6B412Cu;

void pushQuad(const ps2x_decomp::Guest &g, uint64_t lo, uint64_t hi)
{
    const uint32_t at = g.ld32(kPacketPtr);
    g.st64(at, lo);
    g.st64(at + 8u, hi);
    g.st32(kPacketPtr, at + 0x10u);
}
void pushCopy(const ps2x_decomp::Guest &g, uint32_t from)
{
    const uint64_t lo = g.ld64(from), hi = g.ld64(from + 8u);
    pushQuad(g, lo, hi);
}
uint64_t pair(float x, float y)
{
    return static_cast<uint64_t>(std::bit_cast<uint32_t>(x)) |
           static_cast<uint64_t>(std::bit_cast<uint32_t>(y)) << 32;
}
}

// The same body as 0x2657B8.
static void beginMaterialPacket(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    mpeg_mmi::Quad savedS0;
    std::memcpy(savedS0.b, &ctx->r[16], 16);
    mpeg_mmi::sq(g, sp + 0x10u, savedS0);
    g.st64(sp, reg64(ctx, 31));
    setReg(ctx, 16, mat);

    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0xD);
    call(rdram, ctx, runtime, 0x22EF58u);

    pushQuad(g, 0x1000000Au, 0);
    g.st8(mat + 0x47u, 0xFE);
    pushQuad(g, 0, 0x6c0103fa01000404ull);
    const uint32_t notOpaque = g.ld8(mat + 0x47u) != 0xFFu;
    g.st32(gp - 0x6F34u, notOpaque);
    uint64_t state = g.ld64(0x6B3510u);
    if ((notOpaque | g.ld32(0x6B4134u)) != 0)
        state |= 0x40u;
    else
        state &= ~0x40ull;
    g.st64(0x6B3510u, state);

    const uint64_t bits = (g.ld32(0x6B3510u) | g.ld8(mat + 0x29u)) & 0x7FFu;
    const uint64_t lo = (g.ld64(0x5C0F90u) & 0xfc007fffffffffffull) | bits << 47;
    const uint64_t hi = g.ld64(0x5C0F98u);
    g.st64(0x5C0F90u, lo);
    g.st64(0x5C0F98u, hi);
    pushQuad(g, lo, hi);

    pushQuad(g, 0, 0x6c0103fb01000404ull);
    const float k = (g.ld64(0x6B3510u) & 0x10u) ? fbits(0x3B011B50u) : fbits(0x3B808081u);
    const float r = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x44u)));
    const float gr = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x45u)));
    const float b = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x46u)));
    const float a = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x47u)));
    const float alpha = mul_s(a, fbits(0x3B011B50u));
    const float green = mul_s(gr, k);
    const float blue = mul_s(b, k);
    const float red = mul_s(r, k);
    pushQuad(g, pair(red, green), pair(blue, alpha));

    pushQuad(g, 0, 0x6c0103fc01000404ull);
    const uint32_t v = g.ld32(mat + 0x3Cu);
    const float scale = fbits(0x437F0001u);
    const float vz = g.ldf(v + 8u), vx = g.ldf(v), vy = g.ldf(v + 4u);
    const float w = g.ldf(mat + 0x1Cu);
    const float y = mul_s(vy, scale);
    const float z = mul_s(vz, scale);
    const float x = mul_s(vx, scale);
    pushQuad(g, pair(x, y), pair(z, w));
    ctx->f[0] = w;

    uint32_t mode = g.ld8(mat + 0x28u) & 7u;
    pushQuad(g, 0, 0x6c0303fd01000404ull);
    const bool useAlt = (g.ld32(0x6B3560u) != 0 && !(mode & 4u)) || (g.ld32(0x6B3564u) != 0 && (mode & 4u));
    if (useAlt)
    {
        mode |= 8u;
        pushCopy(g, 0x5C1030u);
        pushCopy(g, 0x5C1040u);
    }
    else
    {
        pushCopy(g, 0x5C1010u);
        pushCopy(g, 0x5C1020u);
    }
    g.st32(gp - 0x7B18u, 0);
    if (g.ld32(0x6B4140u) == 3)
        g.st32(0x6B3558u, 0x20);
    const uint64_t blend = static_cast<uint64_t>(g.ld32(0x6B355Cu)) << 32 | g.ld32(0x6B3558u);
    pushQuad(g, mode, blend);

    const uint32_t which = g.ld32(g.ld32(0x706AD4u) + 0x14u) != 1u;
    g.st8(mat + 0x2Bu, static_cast<uint8_t>(which));
    const uint32_t tex = g.ld32(g.ld32(g.ld32(mat + 4u) + 0x18u) + (which & 0xFFu) * 4u);
    if (tex != g.ld32(0x6B3554u))
    {
        pushQuad(g, static_cast<uint64_t>(tex) << 32 | 0x50000000u, 0);
        g.st32(0x6B3554u, tex);
    }

    g.st32(g.ld32(g.ld32(mat + 0x30u)) + 0x1Cu, 1);
    const uint32_t buf = g.ld32(g.ld32(mat + 0x30u));
    const uint32_t counts = buf + 0x18u;
    const uint32_t size = g.ld32(g.ld32(mat + 4u) + 0x14u) | 0x2000000u;
    pushQuad(g, static_cast<uint64_t>(g.ld32(counts + 8u)) << 32 | 0x50000000u,
             static_cast<uint64_t>(size) << 32 | 0x3000000u);
    ctx->cop0_status &= ~0x10000u; // di
    g.st32(buf + 0x18u, g.ld32(buf + 0x18u) + 1u);
    ctx->cop0_status |= 0x10000u; // ei
    const uint32_t users = g.ld32(counts + 4u) + 1u;
    g.st32(counts + 4u, users);
    if (users == 1)
    {
        setReg(ctx, 4, counts);
        setReg(ctx, 5, buf);
        setReg(ctx, 6, 0x2000000);
        setReg(ctx, 7, 0x3000000);
        setReg(ctx, 8, 0x50000000);
        setReg(ctx, 9, 1);
        setReg(ctx, 10, counts);
        call(rdram, ctx, runtime, 0x22E5F8u);
    }

    const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + 0x10u);
    std::memcpy(&ctx->r[16], q.b, 16);
    setReg(ctx, 2, 1);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}

PS2X_DECOMP(0x266330, BeginMaterialPacket2, ps2x_decomp::Calls)
{
    beginMaterialPacket(rdram, ctx, runtime);
}
