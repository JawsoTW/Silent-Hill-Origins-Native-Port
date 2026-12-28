// Hand-written game functions 0x2651A0 to 0x272EA0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2651A0 SendShadowConstants
//   0x265558 SendShadowConstantsPair
//   0x265580 SetupScreenEffect265580
//   0x2657B8 BeginMaterialPacket
//   0x265CE0 SendShadowConstantsStrips
//   0x2660D0 SendShadowConstantsStripsPair
//   0x2660F8 SetupScreenEffect2660F8
//   0x266330 BeginMaterialPacket2
//   0x266858 CallPipelineByType
//   0x2668E0 InstanceAtomicCallback
//   0x266960 BeginSkinnedAtomic
//   0x267078 CachedViewMatrix267078
//   0x2671A8 GatherIndexedVectors
//   0x267228 BuildHierarchyMatrices
//   0x2675E8 CreateLinkedChildIfType1
//   0x267630 LinkSkinToHierarchy
//   0x2676E0 CreateChildByType
//   0x267748 PointerArrayCreate
//   0x2677B0 FreeEntryArray14
//   0x267848 AddUniqueEntry267848
//   0x267990 RebuildEntries14
//   0x267A30 FindEntry14ByKey8
//   0x267A68 CreateTextureFromDesc
//   0x267C98 CreateLightFromDesc
//   0x267D60 BeginTwoTextureMaterialPacket
//   0x2689D8 BeginEnvMapMaterialPacket
//   0x2694A8 BeginEffectMaterialPacket
//   0x26A028 BeginFogEffectMaterialPacket
//   0x26AA28 BeginTwoTextureFogMaterialPacket
//   0x26B540 BeginBlockEffectMaterialPacket
//   0x26BE20 Cos26BE20
//   0x26BF28 Sin26BF28
//   0x26C020 Atanf26C020
//   0x26C2C8 ceilf
//   0x26C3A0 Cosf26C3A0
//   0x26C488 Fabsf26C488
//   0x26C4A8 floorf
//   0x26C590 Sinf26C590
//   0x26C680 TanF
//   0x26C708 Log26C708
//   0x26C850 Pow26C850
//   0x26CC80 Acosf26CC80
//   0x26CD80 Asinf26CD80
//   0x26CE80 Atan2f26CE80
//   0x26CFB0 Powf26CFB0
//   0x26D4B8 Sqrtf26D4B8
//   0x26D5E0 LogCore26D5E0
//   0x26DAD0 Pow
//   0x26E7F8 RemPio2Core26E7F8
//   0x26ED18 SqrtCore26ED18
//   0x26F020 AcosfCore26F020
//   0x26F450 AsinfCore26F450
//   0x26F7F0 Atan2fCore26F7F0
//   0x26FAD8 PowF
//   0x270368 RemPio2f
//   0x270748 Sqrtf270748
//   0x270880 KernelCos
//   0x270AD0 KernelRemPio2
//   0x271638 KernelSin271638
//   0x271810 __kernel_cosf
//   0x271968 KernelRemPio2f
//   0x2722B8 __kernel_sinf
//   0x2723C0 KernelTanf
//   0x272660 fabs
//   0x272698 finite
//   0x2726B8 Floor
//   0x272890 isnan
//   0x2728C8 CallWithMember8Twice
//   0x2728F0 Rint
//   0x272AF0 Scalbn272AF0
//   0x272CA8 finitef
//   0x272CD0 isnanf
//   0x272CF8 Scalbnf272CF8
//   0x272E58 copysign
//   0x272EA0 Copysignf

// ===== 0x2651A0 SendShadowConstants (was 002651a0_SendShadowConstants.cpp) =====
// 0x2651A0 SendShadowConstants(xy, zw): copies the shadow state's paired points (G = 0x7063B0: half the count at
// G+0x764, walked forward from G+0x738 and backward from G+0x73C, 0x18 apart) into two arrays: words 1..2 of each to
// xy, words 3..4 to zw. Then, when 0x22EF58(0, 12) gives room (else the assert 0x313C28 at line 0xF3), writes a
// VIF header and ten qwords at the packet pointer (0x6B412C): {object +0x70, G+0x740, G+0x6F8, G+0x744}, the
// object's (G+0x728) four planes (+0, +0x18, +0x30, +0x48) scaled by 1 (0.50235 with +0x68 set) and 0.50235 in
// w, their pairs (+0x10, +0x28, +0x40, +0x58) with zeroes, then G+0x74C / +0x750 / +0x75C / +0x760. Returns 1.
// 0x30-byte frame: the qword being built +0, ra +0x10, s0 +0x20.
// PS2RECOMP-QUIRK: float results round to nearest here, as the recompiled build does; the PS2 FPU truncates
// (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_002651a0 {
PS2X_DECOMP(0x2651A0, SendShadowConstants, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    uint32_t xy = reg(ctx, 4), zw = reg(ctx, 5);
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(f.at(0x20u), s0[0]);
    g.st64(f.at(0x28u), s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x10u), ra);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], s0, sizeof s0);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, 1);
        retVoid(ctx);
    };
    const uint32_t G = 0x7063B0u;
    uint32_t front = g.ld32(G + 0x738u), back = g.ld32(G + 0x73Cu); // a3, a2
    uint32_t i = 0; // t0
    for (; static_cast<int32_t>(i) < (static_cast<int32_t>(g.ld32(G + 0x764u)) >> 1); ++i)
    {
        g.st32(xy, g.ld32(front + 4u));
        g.st32(xy + 4u, g.ld32(front + 8u));
        g.st32(zw, g.ld32(front + 0xCu));
        g.st32(zw + 4u, g.ld32(front + 0x10u));
        g.st32(xy + 8u, g.ld32(back + 4u));
        g.st32(xy + 0xCu, g.ld32(back + 8u));
        g.st32(zw + 8u, g.ld32(back + 0xCu));
        ctx->f[0] = g.ldf(back + 0x10u);
        g.st32(zw + 0xCu, g.ld32(back + 0x10u));
        xy += 0x10u;
        zw += 0x10u;
        front += 0x18u;
        back -= 0x18u;
    }
    setReg(ctx, 6, back);
    setReg(ctx, 7, front);
    setReg(ctx, 8, i);
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0xC);
    if (call(rdram, ctx, runtime, 0x22EF58u), reg64(ctx, 2) == 0)
    {
        setReg(ctx, 4, 0x6AB990u);
        setReg(ctx, 5, 0x6AB9B0u);
        setReg(ctx, 6, 0xF3);
        call(rdram, ctx, runtime, 0x313C28u);
        return finish();
    }
    const auto put = [&](uint32_t at, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3) { // built on the stack
        g.st32(sp, w0);
        g.st32(sp + 4u, w1);
        g.st32(sp + 8u, w2);
        g.st32(sp + 0xCu, w3);
        g.st64(at, g.ld64(sp));
        g.st64(at + 8u, g.ld64(sp + 8u));
    };
    const auto bits = [](float x) { return std::bit_cast<uint32_t>(x); };
    uint32_t p = g.ld32(0x6B412Cu);
    g.st64(p, 0x1000000Aull); // STCYCL / UNPACK header
    g.st64(p + 8u, 0x6C0A03CF01000101ull);
    p += 0x10u;
    g.st32(0x6B412Cu, p);
    const auto object = [&]() { return g.ld32(G + 0x728u); };
    put(p, g.ld32(object() + 0x70u), g.ld32(G + 0x740u), g.ld32(G + 0x6F8u), g.ld32(G + 0x744u));
    g.st32(0x6B412Cu, p + 0x10u);
    const float half = std::bit_cast<float>(0x3F009A34u);
    const float scale = g.ld32(object() + 0x68u) != 0 ? half : 1.0f;
    for (uint32_t k = 0; k < 4; ++k)
    {
        const uint32_t plane = object() + k * 0x18u;
        put(p + 0x10u + k * 0x10u, bits(mul_s(g.ldf(plane), scale)), bits(mul_s(g.ldf(plane + 4u), scale)),
            bits(mul_s(g.ldf(plane + 8u), scale)), bits(mul_s(g.ldf(plane + 0xCu), half)));
        g.st32(0x6B412Cu, p + 0x20u + k * 0x10u);
    }
    for (uint32_t k = 0; k < 4; ++k)
    {
        const uint32_t pair = object() + 0x10u + k * 0x18u;
        put(p + 0x50u + k * 0x10u, g.ld32(pair), g.ld32(pair + 4u), 0, 0);
        g.st32(0x6B412Cu, p + 0x60u + k * 0x10u);
    }
    put(p + 0x90u, g.ld32(G + 0x74Cu), g.ld32(G + 0x750u), g.ld32(G + 0x75Cu), g.ld32(G + 0x760u));
    g.st32(0x6B412Cu, p + 0xA0u);
    ctx->f[0] = g.ldf(G + 0x750u);
    ctx->f[1] = g.ldf(G + 0x75Cu);
    ctx->f[2] = g.ldf(G + 0x74Cu);
    ctx->f[3] = g.ldf(G + 0x760u);
    setReg(ctx, 1, 0x6B0000u);
    setReg(ctx, 4, p);
    setReg(ctx, 5, G);
    setReg(ctx, 3, object());
    finish();
}
} // namespace fn_002651a0

// ===== 0x265558 SendShadowConstantsPair (was 00265558_SendShadowConstantsPair.cpp) =====
// 0x265558 SendShadowConstantsPair(a0, pair): 0x2651A0(pair[0], pair[1]) (v0 = pair on the way in) and returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_00265558 {
PS2X_DECOMP(0x265558, SendShadowConstantsPair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 2, reg64(ctx, 5));
    setReg(ctx, 5, g.ld32(reg(ctx, 2) + 4u));
    setReg(ctx, 4, g.ld32(reg(ctx, 2)));
    call(rdram, ctx, runtime, 0x2651A0u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_00265558

// ===== 0x265580 SetupScreenEffect265580 (was 00265580_SetupScreenEffect265580.cpp) =====
// 0x265580 SetupScreenEffect265580(object, out): fills object's record (object +8) from the block at 0x7063B0:
// +0x2C and +8 = the half at block +0x764, +4 = 0x287680() (the arguments as they came), +0x24 = 4, +0 = block +0x6F4,
// +0x20 / +0x28 = 0. object +0x10 = 0x6B3D70 (its +4 then cleared), object +0xC = 0x686950, which gets +8 = record
// +0x2C, +0xC / +0 = 0, then its low byte from byte +0x47 of (word 0x6B41A8) + 0x730FC8 + record +0x24 and, with record
// +0x28 clear, bit 8; +0x18 = 0x5C1518, +0x10 = record +0x28, +0x14 = record +0x2C. object +0x14 = 0x7FFF8.
// *out becomes 0x24B670(*out, record +4, word 0x730FC8 + 0x20) when record +4 is set, else word 0x730FC8 + 0x20.
// Then the bytes +0x29 / +0x28 as SetupDrawFlags262748 sets them from the word at *(object +0xC) (the byte at 0x6B3550
// plus bits), +0x28 also getting bit 1 unless record +0 has bit 2 set. Returns 1.
// 0x50-byte frame: ra +0, s3..s0 +0x10..+0x40. Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_00265580 {
PS2X_DECOMP(0x265580, SetupScreenEffect265580, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4), out = reg64(ctx, 5);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[4] = {0x40u, 0x30u, 0x20u, 0x10u};
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp, reg64(ctx, 31));
    const uint32_t block = 0x7063B0u, o = static_cast<uint32_t>(object), p = static_cast<uint32_t>(out);
    const uint32_t record = g.ld32(o + 8u);
    setReg(ctx, 16, block);
    setReg64(ctx, 17, object);
    setReg64(ctx, 19, out);
    setReg(ctx, 18, record);
    g.st32(record + 0x2Cu, g.ld16(block + 0x764u));
    g.st32(record + 8u, g.ld16(block + 0x764u));
    call(rdram, ctx, runtime, 0x287680u);
    g.st32(record + 4u, reg(ctx, 2));
    g.st32(record + 0x24u, 4);
    g.st32(record, g.ld32(block + 0x6F4u));
    g.st32(record + 0x20u, 0);
    g.st32(record + 0x28u, 0);
    g.st32(o + 0x10u, 0x6B3D70u);
    g.st32(o + 0xCu, 0x686950u);
    const uint32_t table = 0x730FC8u;
    g.st32(0x686950u + 8u, g.ld32(record + 0x2Cu));
    g.st32(g.ld32(o + 0xCu) + 0xCu, 0);
    g.st32(g.ld32(o + 0xCu), 0);
    const uint32_t entry = g.ld32(0x6B41A8u) + table;
    const uint32_t mat = g.ld32(o + 0xCu);
    const uint32_t low = g.ld8(entry + g.ld8(record + 0x24u) + 0x47u);
    g.st32(mat, (g.ld32(mat) & 0xFFFFFF00u) | low);
    if (g.ld32(record + 0x28u) == 0)
    {
        const uint32_t m = g.ld32(o + 0xCu);
        g.st32(m, g.ld32(m) | 0x100u);
    }
    g.st32(g.ld32(o + 0x10u) + 4u, 0);
    const uint32_t m = g.ld32(o + 0xCu);
    g.st32(m + 0x18u, 0x5C1518u);
    g.st32(m + 0x10u, g.ld32(record + 0x28u));
    g.st32(m + 0x14u, g.ld32(record + 0x2Cu));
    g.st32(o + 0x14u, 0x7FFF8u);
    const uint32_t raster = g.ld32(record + 4u);
    const uint32_t value = g.ld32(table) + 0x20u;
    if (raster != 0)
    {
        setReg(ctx, 4, g.ld32(p));
        setReg(ctx, 5, raster);
        setReg(ctx, 6, value);
        setReg(ctx, 7, mat);
        setReg(ctx, 8, table);
        setReg(ctx, 9, 0x730000u);
        call(rdram, ctx, runtime, 0x24B670u);
    }
    else
        g.st32(p, value);
    const uint32_t keep = (g.ld32(record) & 4u) != 0 ? 2u : 1u;
    const uint32_t flags = g.ld32(g.ld32(o + 0xCu));
    const uint32_t base = g.ld8(0x6B3550u);
    uint32_t mode, bits;
    if ((flags & 1u) != 0)
        mode = 4, bits = base;
    else if ((flags & 0xFFu) == 0 || (flags & 2u) != 0)
        mode = 3, bits = base | 4u;
    else if ((flags & 0x10u) != 0)
        mode = 4, bits = base;
    else if ((flags & 8u) != 0)
        mode = 2, bits = base | 0x10u;
    else
        mode = (flags & 0x20u) != 0 ? 6u : 1u, bits = base | 0x14u;
    g.st8(o + 0x29u, mode);
    g.st8(o + 0x28u, bits);
    if (keep != 2u)
        g.st8(o + 0x28u, g.ld8(o + 0x28u) | 2u);
    for (int i = 0; i < 4; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    ret(ctx, 1);
}
} // namespace fn_00265580

// ===== 0x2657B8 BeginMaterialPacket (was 002657b8_BeginMaterialPacket.cpp) =====
// 0x2657B8 BeginMaterialPacket(mat): writes a material's GS setup into the packet at 0x6B412C (each quad moves
// the pointer on by 0x10). After 0x22EF58(0, 0xD):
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
namespace fn_002657b8 {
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

// Shared by 0x2657B8 and its byte-identical copy at 0x266330.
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

PS2X_DECOMP(0x2657B8, BeginMaterialPacket, ps2x_decomp::Calls)
{
    beginMaterialPacket(rdram, ctx, runtime);
}
} // namespace fn_002657b8

// ===== 0x265CE0 SendShadowConstantsStrips (was 00265ce0_SendShadowConstantsStrips.cpp) =====
// 0x265CE0 SendShadowConstantsStrips(xy, zw): as 0x2651A0 for the shadow's strips. The points (G = 0x7063B0,
// from G+0x738, 0x18 apart) are copied in runs (G+0x768 of them) of 40, the run's last point copied again and
// starting the next run, then the rest of the G+0x764 points (0x28 fewer per run); words 1..2 of each to xy,
// words 3..5 to zw. Then, when 0x22EF58(0, 11) gives room (else the assert
// 0x313C28 at line 0x10A), the VIF header and nine qwords at the packet pointer (0x6B412C), as 0x2651A0 without
// its last. Returns 1.
// 0x30-byte frame: the qword being built +0, ra +0x10, s0 +0x20.
// PS2RECOMP-QUIRK: float results round to nearest here, as the recompiled build does; the PS2 FPU truncates
// (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00265ce0 {
PS2X_DECOMP(0x265CE0, SendShadowConstantsStrips, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    uint32_t xy = reg(ctx, 4), zw = reg(ctx, 5);
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(f.at(0x20u), s0[0]);
    g.st64(f.at(0x28u), s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x10u), ra);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], s0, sizeof s0);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, 1);
        retVoid(ctx);
    };
    const uint32_t G = 0x7063B0u;
    uint32_t from = g.ld32(G + 0x738u), rest = g.ld32(G + 0x764u); // a2, a3
    const auto copy = [&](uint32_t point) {
        g.st32(xy, g.ld32(point + 4u));
        g.st32(xy + 4u, g.ld32(point + 8u));
        g.st32(zw, g.ld32(point + 0xCu));
        g.st32(zw + 4u, g.ld32(point + 0x10u));
        ctx->f[0] = g.ldf(point + 0x14u);
        g.st32(zw + 8u, g.ld32(point + 0x14u));
        xy += 8u;
        zw += 0xCu;
    };
    uint32_t runs = 0; // t0
    if (static_cast<int32_t>(g.ld32(G + 0x768u)) > 0)
    {
        setReg(ctx, 9, G);
        do
        {
            rest -= 0x28u;
            for (int k = 0; k < 0x27; ++k, from += 0x18u)
                copy(from);
            copy(from); // the run's last point, again the next run's first
            ++runs;
        } while (static_cast<int32_t>(runs) < static_cast<int32_t>(g.ld32(G + 0x768u)));
    }
    setReg(ctx, 3, rest);
    if (static_cast<int32_t>(rest) > 0)
    {
        for (uint32_t k = rest; k != 0; --k, from += 0x18u)
            copy(from);
        setReg(ctx, 3, 0);
    }
    setReg(ctx, 6, from);
    setReg(ctx, 7, rest);
    setReg(ctx, 8, runs);
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0xB);
    if (call(rdram, ctx, runtime, 0x22EF58u), reg64(ctx, 2) == 0)
    {
        setReg(ctx, 4, 0x6ABA08u);
        setReg(ctx, 5, 0x6ABA28u);
        setReg(ctx, 6, 0x10A);
        call(rdram, ctx, runtime, 0x313C28u);
        return finish();
    }
    const auto put = [&](uint32_t at, uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3) { // built on the stack
        g.st32(sp, w0);
        g.st32(sp + 4u, w1);
        g.st32(sp + 8u, w2);
        g.st32(sp + 0xCu, w3);
        g.st64(at, g.ld64(sp));
        g.st64(at + 8u, g.ld64(sp + 8u));
    };
    const auto bits = [](float x) { return std::bit_cast<uint32_t>(x); };
    uint32_t p = g.ld32(0x6B412Cu);
    g.st64(p, 0x10000009ull); // STCYCL / UNPACK header
    g.st64(p + 8u, 0x6C0903CF01000101ull);
    p += 0x10u;
    g.st32(0x6B412Cu, p);
    const auto object = [&]() { return g.ld32(G + 0x728u); };
    put(p, g.ld32(object() + 0x70u), g.ld32(G + 0x740u), g.ld32(G + 0x6F8u), g.ld32(G + 0x744u));
    g.st32(0x6B412Cu, p + 0x10u);
    const float half = std::bit_cast<float>(0x3F009A34u);
    const float scale = g.ld32(object() + 0x68u) != 0 ? half : 1.0f;
    for (uint32_t k = 0; k < 4; ++k)
    {
        const uint32_t plane = object() + k * 0x18u;
        put(p + 0x10u + k * 0x10u, bits(mul_s(g.ldf(plane), scale)), bits(mul_s(g.ldf(plane + 4u), scale)),
            bits(mul_s(g.ldf(plane + 8u), scale)), bits(mul_s(g.ldf(plane + 0xCu), half)));
        g.st32(0x6B412Cu, p + 0x20u + k * 0x10u);
    }
    for (uint32_t k = 0; k < 4; ++k)
    {
        const uint32_t pair = object() + 0x10u + k * 0x18u;
        put(p + 0x50u + k * 0x10u, g.ld32(pair), g.ld32(pair + 4u), 0, 0);
        g.st32(0x6B412Cu, p + 0x60u + k * 0x10u);
    }
    ctx->f[0] = g.ldf(object() + 0x58u);
    ctx->f[1] = g.ldf(object() + 0x5Cu);
    ctx->f[2] = half;
    ctx->f[3] = scale;
    setReg(ctx, 1, 0x6B0000u);
    setReg(ctx, 4, p);
    setReg(ctx, 5, G);
    setReg(ctx, 3, object());
    finish();
}
} // namespace fn_00265ce0

// ===== 0x2660D0 SendShadowConstantsStripsPair (was 002660d0_SendShadowConstantsStripsPair.cpp) =====
// 0x2660D0 SendShadowConstantsStripsPair(a0, pair): 0x265CE0(pair[0], pair[1]) (v0 = pair on the way in) and returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"
namespace fn_002660d0 {
PS2X_DECOMP(0x2660D0, SendShadowConstantsStripsPair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 2, reg64(ctx, 5));
    setReg(ctx, 5, g.ld32(reg(ctx, 2) + 4u));
    setReg(ctx, 4, g.ld32(reg(ctx, 2)));
    call(rdram, ctx, runtime, 0x265CE0u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
} // namespace fn_002660d0

// ===== 0x2660F8 SetupScreenEffect2660F8 (was 002660f8_SetupScreenEffect2660F8.cpp) =====
// 0x2660F8 SetupScreenEffect2660F8(object, out): fills object's record (object +8) from the block at 0x7063B0:
// +0x2C and +8 = the half at block +0x764, +4 = 0x287680() (the arguments as they came), +0x24 = 6, +0 = block +0x6F4,
// +0x20 / +0x28 = 0. object +0x10 = 0x6B3D70 (its +4 then cleared), object +0xC = 0x686950, which gets +8 = record
// +0x2C, +0xC / +0 = 0, then its low byte from byte +0x47 of (word 0x6B41A8) + 0x730FC8 + record +0x24 and, with record
// +0x28 clear, bit 8; +0x18 = 0x5C5C20, +0x10 = record +0x28, +0x14 = record +0x2C. object +0x14 = 0x7FFF8.
// *out becomes 0x24B670(*out, record +4, word 0x730FC8 + 0x20) when record +4 is set, else word 0x730FC8 + 0x20.
// Then the bytes +0x29 / +0x28 as SetupDrawFlags262748 sets them from the word at *(object +0xC) (the byte at 0x6B3550
// plus bits), +0x28 also getting bit 1 unless record +0 has bit 2 set. Returns 1.
// 0x50-byte frame: ra +0, s3..s0 +0x10..+0x40. Reached only through a pointer.
#include "ps2x_decomp.h"
namespace fn_002660f8 {
PS2X_DECOMP(0x2660F8, SetupScreenEffect2660F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4), out = reg64(ctx, 5);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[4] = {0x40u, 0x30u, 0x20u, 0x10u};
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp, reg64(ctx, 31));
    const uint32_t block = 0x7063B0u, o = static_cast<uint32_t>(object), p = static_cast<uint32_t>(out);
    const uint32_t record = g.ld32(o + 8u);
    setReg(ctx, 16, block);
    setReg64(ctx, 17, object);
    setReg64(ctx, 19, out);
    setReg(ctx, 18, record);
    g.st32(record + 0x2Cu, g.ld16(block + 0x764u));
    g.st32(record + 8u, g.ld16(block + 0x764u));
    call(rdram, ctx, runtime, 0x287680u);
    g.st32(record + 4u, reg(ctx, 2));
    g.st32(record + 0x24u, 6);
    g.st32(record, g.ld32(block + 0x6F4u));
    g.st32(record + 0x20u, 0);
    g.st32(record + 0x28u, 0);
    g.st32(o + 0x10u, 0x6B3D70u);
    g.st32(o + 0xCu, 0x686950u);
    const uint32_t table = 0x730FC8u;
    g.st32(0x686950u + 8u, g.ld32(record + 0x2Cu));
    g.st32(g.ld32(o + 0xCu) + 0xCu, 0);
    g.st32(g.ld32(o + 0xCu), 0);
    const uint32_t entry = g.ld32(0x6B41A8u) + table;
    const uint32_t mat = g.ld32(o + 0xCu);
    const uint32_t low = g.ld8(entry + g.ld8(record + 0x24u) + 0x47u);
    g.st32(mat, (g.ld32(mat) & 0xFFFFFF00u) | low);
    if (g.ld32(record + 0x28u) == 0)
    {
        const uint32_t m = g.ld32(o + 0xCu);
        g.st32(m, g.ld32(m) | 0x100u);
    }
    g.st32(g.ld32(o + 0x10u) + 4u, 0);
    const uint32_t m = g.ld32(o + 0xCu);
    g.st32(m + 0x18u, 0x5C5C20u);
    g.st32(m + 0x10u, g.ld32(record + 0x28u));
    g.st32(m + 0x14u, g.ld32(record + 0x2Cu));
    g.st32(o + 0x14u, 0x7FFF8u);
    const uint32_t raster = g.ld32(record + 4u);
    const uint32_t value = g.ld32(table) + 0x20u;
    if (raster != 0)
    {
        setReg(ctx, 4, g.ld32(p));
        setReg(ctx, 5, raster);
        setReg(ctx, 6, value);
        setReg(ctx, 7, mat);
        setReg(ctx, 8, table);
        setReg(ctx, 9, 0x730000u);
        call(rdram, ctx, runtime, 0x24B670u);
    }
    else
        g.st32(p, value);
    const uint32_t keep = (g.ld32(record) & 4u) != 0 ? 2u : 1u;
    const uint32_t flags = g.ld32(g.ld32(o + 0xCu));
    const uint32_t base = g.ld8(0x6B3550u);
    uint32_t mode, bits;
    if ((flags & 1u) != 0)
        mode = 4, bits = base;
    else if ((flags & 0xFFu) == 0 || (flags & 2u) != 0)
        mode = 3, bits = base | 4u;
    else if ((flags & 0x10u) != 0)
        mode = 4, bits = base;
    else if ((flags & 8u) != 0)
        mode = 2, bits = base | 0x10u;
    else
        mode = (flags & 0x20u) != 0 ? 6u : 1u, bits = base | 0x14u;
    g.st8(o + 0x29u, mode);
    g.st8(o + 0x28u, bits);
    if (keep != 2u)
        g.st8(o + 0x28u, g.ld8(o + 0x28u) | 2u);
    for (int i = 0; i < 4; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    ret(ctx, 1);
}
} // namespace fn_002660f8

// ===== 0x266330 BeginMaterialPacket2 (was 00266330_BeginMaterialPacket2.cpp) =====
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
namespace fn_00266330 {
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
} // namespace fn_00266330

// ===== 0x266858 CallPipelineByType (was 00266858_CallPipelineByType.cpp) =====
// 0x266858 CallPipelineByType(obj): type = the word +0x80 of the object at (obj +0x2C -> +8) plus the offset at
// 0x6B3888, or 0 when there is none. Temporarily moves obj's +4 object's vertex pointer (+0x18) on by type * 16,
// calls the handler for that type from the table at 0x5F56B4 with (obj, that object, type), then puts the pointer
// back. Returns the handler's result.
#include "ps2x_decomp.h"
namespace fn_00266858 {
PS2X_DECOMP(0x266858, CallPipelineByType, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0);
    const uint32_t source = g.ld32(g.ld32(g.ld32(obj + 0x2C) + 8) + g.ld32(0x6B3888u));
    const uint32_t type = source != 0 ? g.ld32(source + 0x80) : 0;
    const uint32_t target = g.ld32(obj + 4);
    const uint32_t saved = g.ld32(target + 0x18);
    const uint32_t entry = 0x5F56B0u + (type << 2);
    g.st32(target + 0x18, saved + (type << 4));
    const uint32_t handler = g.ld32(entry + 4);
    setReg(ctx, 3, entry);
    setReg(ctx, 2, handler);
    call(rdram, ctx, runtime, handler, {obj, target, type});
    const uint32_t back = g.ld32(obj + 4);
    g.st32(back + 0x18, saved);
    setReg(ctx, 3, back);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00266858

// ===== 0x2668E0 InstanceAtomicCallback (was 002668e0_InstanceAtomicCallback.cpp) =====
// 0x2668E0 InstanceAtomicCallback(obj, params): skips objects whose geometry (obj +8 -> +0x18) has flag 0x1000000
// (+8). Otherwise takes the word at the geometry's plugin offset (0x67E6E8), calls 0x260F58(obj, geometry) and then
// 0x2671A8(obj +0x2C, that word, *params). Always returns 1.
#include "ps2x_decomp.h"
namespace fn_002668e0 {
PS2X_DECOMP(0x2668E0, InstanceAtomicCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), params = arg(ctx, 1);
    const uint32_t geometry = g.ld32(g.ld32(obj + 8) + 0x18);
    if ((g.ld32(geometry + 8) & 0x1000000u) == 0)
    {
        const uint32_t word = g.ld32(geometry + g.ld32(0x67E6E8u));
        call(rdram, ctx, runtime, 0x260F58u, {obj, geometry});
        call(rdram, ctx, runtime, 0x2671A8u, {g.ld32(obj + 0x2C), word, g.ld32(params)});
    }
    ret(ctx, 1);
}
} // namespace fn_002668e0

// ===== 0x266960 BeginSkinnedAtomic (was 00266960_BeginSkinnedAtomic.cpp) =====
// 0x266960 BeginSkinnedAtomic(inst, camera): sets up a skinned atomic for drawing. a = inst+8 (a+4 the frame,
// a+0x18 the geometry geo, a+0x4C flags, a+0x50 / +0x52 two shorts, a+0x58 / +0x5C two floats, a+0x62 the light
// mask, a+0x64 the sector list); the skin s = *(geo + *(0x67E6E0+8)) with s+0 the bone count n. Then:
// - inst+0xC = mesh header m (geo+0x54); inst+0x10 = *the cached instance record (at a or geo, by geo+0x18 == 1,
//   plus 0x6B41B8 / 0x6B41B0) when its first word is m's +4 short, else of 0x264E90(record, that short).
// - no meshes (m+4 is 0): returns 0. inst+0x20 = geo+0x18 and (2 and up) inst+0x1C = a+0x58 * a+0x5C.
// - unless geo+8 has 0x1000000: inst+0x18 = m+6 | (geo+8 & 0x9F) << 16 | geo+0x18 byte << 24 and inst+0x14
//   loses bit 0; with an instance (record+4): | 8 when byte 2 or 3 of the instance's +0x28 differ, else | 4 when
//   it differs at all; geo+0xC: 1 -> | 8, other non-zero -> | 2 | geo+0xC << 3; with a+0x4C bit 0, | 4 when the
//   instance's +0x40 / +0x3C differ from a+0x52 / a+0x50. Then geo+0xC = 0 and a+0x4C loses bit 0.
// - 0x24B670(*camera, 0x226528(a+4), *0x730FC8 + 0x20); the bounding sphere 0x254CF0(a) is tested against the
//   6 planes (0x14 bytes from *0x730FC8 + 0x6B4170 + 0x60, last first): 1 when one has it partly outside, else 2.
// - inst+0x29 / +0x28 (from 0x6B3550's byte) by m+0's flags: 1 or none or 2 -> 3 / |4; 0x10 -> 4 / -; 8 -> 2 /
//   |0x10; 0x20 -> 6 / |0x14; else 1 / |0x14; +0x28 | 2 when culled 1. inst+0x2A = bit 6 of geo+8.
// - with a hook at 0x67E6E0+0x24: hook(1, inst+8). Otherwise, for geo+8 bit 0x20 (lit): the light stamp
//   0x730FC8+0xA += 1; the frame matrix (0x24B9F0 into frame +0x10) gives the scale +0x50 (its length, or 1
//   with frame+0xC & 3 == 3) and +0x54 (its inverse, or the same when not over 0); frame+0 = the mesh data
//   (*(m2+0xC + m2 + 0x18) + 0xC, m2 = geo+0x54) for 0x25C0F0(0x25FCC0, frame, m2); then each light of each
//   sector (not yet stamped, sharing a mask bit) is stamped and, when the sphere reaches it (light+0x14 added
//   to the radius), passed to 0x25FD40(light, frame) (the offset at frame +0x60).
// - the bone matrices b = 0x267228(a, s) go to the packet at 0x6B412C after 0x22EF58(0, n*4 | 2): the tag
//   {n*4 | 0x10000000, 0x01000101 | (0x6C0002BC | (n*4 & 0xFF) << 16) << 32}, then n matrices of 0x40 bytes.
//   Returns 1.
// 0x120-byte frame: the 0x25C0F0 data +0..+0x5F, the light offset +0x60, culled +0x70, s +0x74, n +0x78, ra +0x80,
// fp, s7..s0 +0x90..+0x110.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"
namespace fn_00266960 {
PS2X_DECOMP(0x266960, BeginSkinnedAtomic, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inst = arg(ctx, 0), camera = arg(ctx, 1);
    Frame f(ctx, 0x120);
    const uint32_t sp = f.at(0);
    const int savedRegs[9] = {18, 19, 16, 17, 20, 22, 23, 30, 21};
    const uint32_t savedAt[9] = {0xF0u, 0xE0u, 0x110u, 0x100u, 0xD0u, 0xB0u, 0xA0u, 0x90u, 0xC0u};
    for (int i = 0; i < 9; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0x80u, reg64(ctx, 31));
    const auto finish = [&](uint32_t result) {
        setReg(ctx, 2, result);
        for (int i = 0; i < 9; ++i)
        {
            const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
            std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
        }
        setReg64(ctx, 31, g.ld64(sp + 0x80u));
        retVoid(ctx);
    };
    const uint32_t plugins = 0x67E6E0u;
    setReg(ctx, 18, inst);
    setReg(ctx, 19, camera);
    setReg(ctx, 20, 0x680000u);
    const uint32_t a = g.ld32(inst + 8u);
    setReg(ctx, 21, a);
    uint32_t geo = g.ld32(a + 0x18u);
    const uint32_t skin = g.ld32(geo + g.ld32(plugins + 8u));
    g.st32(sp + 0x74u, skin);
    g.st32(sp + 0x78u, g.ld32(skin));
    g.st32(inst + 0xCu, g.ld32(geo + 0x54u));

    // The instance record cached at a (or the geometry) for this mesh header.
    {
        const bool onGeo = g.ld32(geo + 0x18u) == 1u;
        const uint32_t off = g.ld32(onGeo ? 0x6B41B0u : 0x6B41B8u);
        const uint32_t mh = g.ld32(geo + 0x54u);
        const uint32_t record = (onGeo ? geo : a) + off;
        if (onGeo)
        {
            setReg(ctx, 6, geo);
            setReg(ctx, 7, off);
        }
        else
            setReg(ctx, 6, off);
        setReg(ctx, 4, mh);
        setReg(ctx, 5, record);
        uint32_t p = record;
        const uint32_t entry = g.ld32(record);
        if (entry == 0 || g.ld32(entry) != g.ld16(mh + 4u))
        {
            setReg(ctx, 4, record);
            setReg(ctx, 5, g.ld16(mh + 4u));
            call(rdram, ctx, runtime, 0x264E90u);
            p = reg(ctx, 2);
        }
        g.st32(inst + 0x10u, g.ld32(p));
    }
    if (g.ld16(g.ld32(inst + 0xCu) + 4u) == 0)
        return finish(0);

    const uint32_t lods = g.ld32(g.ld32(a + 0x18u) + 0x18u);
    g.st32(inst + 0x20u, lods);
    if (static_cast<int32_t>(lods) >= 2)
        g.stf(inst + 0x1Cu, mul_s(g.ldf(a + 0x58u), g.ldf(a + 0x5Cu)));

    // What changed since the instance was last drawn.
    geo = g.ld32(a + 0x18u);
    setReg(ctx, 8, geo);
    if (!(g.ld32(geo + 8u) & 0x1000000u))
    {
        const uint32_t m = g.ld32(inst + 0xCu);
        const uint32_t word = g.ld16(m + 6u) | (g.ld8(geo + 8u) & 0x9Fu) << 16 | g.ld8(geo + 0x18u) << 24;
        const uint32_t dirty = g.ld32(inst + 0x14u) & ~1u;
        const uint32_t rec = g.ld32(inst + 0x10u);
        g.st32(inst + 0x14u, dirty);
        g.st32(inst + 0x18u, word);
        setReg(ctx, 5, word);
        setReg(ctx, 6, dirty);
        setReg(ctx, 7, rec);
        const uint32_t instData = g.ld32(rec + 4u);
        setReg(ctx, 9, instData + 0x18u);
        if (instData != 0)
        {
            const uint32_t at = instData + 0x18u;
            const uint32_t last = g.ld32(at + 0x10u);
            setReg(ctx, 7, a + 0x4Cu);
            if (word != last)
            {
                const bool big = ((word >> 16) & 0xFFu) != ((last >> 16) & 0xFFu) || (word >> 24) != (last >> 24);
                g.st32(inst + 0x14u, dirty | (big ? 8u : 4u));
            }
            const uint32_t blend = g.ld16(geo + 0xCu);
            if (blend != 0)
            {
                if (blend & 1u)
                    g.st32(inst + 0x14u, g.ld32(inst + 0x14u) | 8u);
                else
                {
                    uint32_t v = g.ld32(inst + 0x14u) | 2u;
                    g.st32(inst + 0x14u, v);
                    v |= g.ld16(geo + 0xCu) << 3;
                    g.st32(inst + 0x14u, v);
                }
            }
            if (g.ld32(a + 0x4Cu) & 1u)
            {
                const auto sh = [&](uint32_t addr) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(addr)))); };
                if (g.ld32(at + 0x28u) != sh(a + 0x52u) || g.ld32(at + 0x24u) != sh(a + 0x50u))
                    g.st32(inst + 0x14u, g.ld32(inst + 0x14u) | 4u);
            }
        }
    }
    g.st16(g.ld32(a + 0x18u) + 0xCu, 0);
    g.st32(a + 0x4Cu, g.ld32(a + 0x4Cu) & ~1u);

    // The camera, and the bounding sphere against the view planes.
    const uint32_t view = g.ld32(0x730FC8u) + 0x20u;
    setReg(ctx, 4, g.ld32(a + 4u));
    call(rdram, ctx, runtime, 0x226528u);
    const uint32_t frameMatrix = reg(ctx, 2);
    setReg(ctx, 4, g.ld32(camera));
    setReg(ctx, 5, frameMatrix);
    setReg(ctx, 6, view);
    call(rdram, ctx, runtime, 0x24B670u);
    g.st32(sp + 0x70u, 2);
    setReg(ctx, 4, a);
    call(rdram, ctx, runtime, 0x254CF0u);
    const uint32_t sphere = reg(ctx, 2);
    uint32_t plane = g.ld32(0x730FC8u) + g.ld32(0x6B4170u) + 0x60u;
    const uint32_t boneWords = g.ld32(sp + 0x78u) << 2;
    int32_t left = 6;
    while (--left != -1)
    {
        float d = mul_s(g.ldf(sphere), g.ldf(plane));
        d = add_s(d, mul_s(g.ldf(sphere + 4u), g.ldf(plane + 4u)));
        d = add_s(d, mul_s(g.ldf(sphere + 8u), g.ldf(plane + 8u)));
        d = sub_s(d, g.ldf(plane + 0xCu));
        if (lt_s(neg_s(g.ldf(sphere + 0xCu)), d))
        {
            g.st32(sp + 0x70u, 1);
            break;
        }
        plane += 0x14u;
    }
    setReg(ctx, 5, static_cast<uint32_t>(left));

    // The draw mode.
    const uint32_t flags = g.ld32(g.ld32(inst + 0xCu));
    const uint32_t culled = g.ld32(sp + 0x70u);
    const auto mode = [&](uint32_t kind, uint32_t extra, bool withBase) {
        g.st8(inst + 0x29u, static_cast<uint8_t>(kind));
        g.st8(inst + 0x28u, static_cast<uint8_t>(withBase ? g.ld8(0x6B3550u) | extra : g.ld8(0x6B3550u)));
    };
    if (flags & 1u)
        mode(4, 0, false);
    else if ((flags & 0xFFu) == 0 || (flags & 2u))
        mode(3, 4, true);
    else if (flags & 0x10u)
        mode(4, 0, false);
    else if (flags & 8u)
        mode(2, 0x10, true);
    else
        mode((flags & 0x20u) ? 6u : 1u, 0x14, true);
    if (culled != 2)
        g.st8(inst + 0x28u, static_cast<uint8_t>(g.ld8(inst + 0x28u) | 2u));
    g.st8(inst + 0x2Au, static_cast<uint8_t>((g.ld32(g.ld32(a + 0x18u) + 8u) >> 6) & 1u));

    // Lighting.
    if (const uint32_t hook = g.ld32(plugins + 0x24u); hook != 0)
    {
        setReg(ctx, 4, 1);
        setReg(ctx, 5, g.ld32(inst + 8u));
        call(rdram, ctx, runtime, hook);
    }
    else
    {
        const uint32_t atom = g.ld32(inst + 8u);
        setReg(ctx, 19, atom);
        const uint32_t lgeo = g.ld32(atom + 0x18u);
        setReg(ctx, 18, lgeo);
        if (g.ld32(lgeo + 8u) & 0x20u)
        {
            const uint32_t stampAt = 0x730FC8u + 0xAu;
            g.st16(stampAt, static_cast<uint16_t>(g.ld16(stampAt) + 1u));
            setReg(ctx, 4, g.ld32(atom + 4u));
            call(rdram, ctx, runtime, 0x226528u);
            const uint32_t frame = reg(ctx, 2);
            setReg(ctx, 16, frame);
            setReg(ctx, 4, sp + 0x10u);
            setReg(ctx, 5, frame);
            call(rdram, ctx, runtime, 0x24B9F0u);
            if ((g.ld32(frame + 0xCu) & 3u) == 3u)
            {
                ctx->f[0] = 1.0f;
                g.stf(sp + 0x54u, 1.0f);
                g.stf(sp + 0x50u, 1.0f);
            }
            else
            {
                const float x = g.ldf(sp + 0x30u), y = g.ldf(sp + 0x34u), z = g.ldf(sp + 0x38u);
                const float len = sqrt_s(add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z)));
                g.stf(sp + 0x50u, len);
                if (lt_s(0.0f, len))
                {
                    ctx->f[0] = div_s(1.0f, len);
                    g.stf(sp + 0x54u, ctx->f[0]);
                }
                else
                    g.stf(sp + 0x54u, len);
            }
            const uint32_t m2 = g.ld32(lgeo + 0x54u);
            g.st32(sp, g.ld32(g.ld32(m2 + 0xCu) + m2 + 0x18u) + 0xCu);
            setReg(ctx, 4, 0x25FCC0u);
            setReg(ctx, 5, sp);
            setReg(ctx, 6, m2);
            call(rdram, ctx, runtime, 0x25C0F0u);
            const uint32_t sectors = atom + 0x64u;
            for (uint32_t node = g.ld32(atom + 0x64u); node != sectors; node = g.ld32(node))
            {
                const uint32_t sector = g.ld32(node + 8u);
                const uint32_t lights = sector + 0x40u;
                for (uint32_t link = g.ld32(sector + 0x40u); link != lights; link = g.ld32(link))
                {
                    const uint32_t light = g.ld32(link + 8u);
                    if (light == 0)
                        continue;
                    const uint32_t stamp = g.ld16(stampAt);
                    if (g.ld16(light + 0x3Cu) == stamp)
                        continue;
                    if ((g.ld8(light + 2u) & g.ld8(atom + 0x62u)) == 0)
                        continue;
                    g.st16(light + 0x3Cu, static_cast<uint16_t>(stamp));
                    setReg(ctx, 4, g.ld32(g.ld32(link + 8u) + 4u));
                    setReg(ctx, 5, stamp);
                    call(rdram, ctx, runtime, 0x226528u);
                    const uint32_t lightFrame = reg(ctx, 2);
                    setReg(ctx, 4, atom);
                    call(rdram, ctx, runtime, 0x254CF0u);
                    const uint32_t sph = reg(ctx, 2);
                    const float dx = sub_s(g.ldf(sph), g.ldf(lightFrame + 0x30u));
                    g.stf(sp + 0x60u, dx);
                    const float dy = sub_s(g.ldf(sph + 4u), g.ldf(lightFrame + 0x34u));
                    g.stf(sp + 0x64u, dy);
                    const float dz = sub_s(g.ldf(sph + 8u), g.ldf(lightFrame + 0x38u));
                    g.stf(sp + 0x68u, dz);
                    const uint32_t light2 = g.ld32(link + 8u);
                    const float dist2 = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
                    float reach = add_s(g.ldf(sph + 0xCu), g.ldf(light2 + 0x14u));
                    reach = mul_s(reach, reach);
                    if (lt_s(dist2, reach))
                    {
                        setReg(ctx, 4, light2);
                        setReg(ctx, 5, sp);
                        call(rdram, ctx, runtime, 0x25FD40u);
                    }
                }
            }
        }
    }

    // The bone matrices.
    setReg(ctx, 4, a);
    setReg(ctx, 5, g.ld32(sp + 0x74u));
    call(rdram, ctx, runtime, 0x267228u);
    uint32_t bones = reg(ctx, 2);
    setReg(ctx, 4, 0);
    setReg(ctx, 5, boneWords | 2u);
    call(rdram, ctx, runtime, 0x22EF58u);
    uint32_t at = g.ld32(0x6B412Cu);
    const uint32_t unpack = 0x6C0002BCu | (boneWords & 0xFFu) << 16;
    g.st64(at, boneWords | 0x10000000u);
    g.st64(at + 8u, 0x01000101u | static_cast<uint64_t>(unpack) << 32);
    at += 0x10u;
    for (uint32_t i = 0; i < g.ld32(sp + 0x78u); ++i, bones += 0x40u)
    {
        uint64_t q[8];
        for (int w = 0; w < 8; ++w)
            q[w] = g.ld64(bones + w * 8u);
        for (int w = 0; w < 8; ++w)
            g.st64(at + w * 8u, q[w]);
        at += 0x40u;
    }
    g.st32(0x6B412Cu, at);
    finish(1);
}
} // namespace fn_00266960

// ===== 0x267078 CachedViewMatrix267078 (was 00267078_CachedViewMatrix267078.cpp) =====
// 0x267078 CachedViewMatrix267078(camera, out, object): the object's frame (object+8) in the camera's space (NULL
// camera: the engine's current one), into out (64 bytes). Kept at 0x705370 and only worked out again when the
// frame, camera or engine frame counter (0x730FD0) changed since last time (gp-0x790C / gp-0x7910 / gp-0x7908):
// the inverse of the camera's LTM (0x226528, 0x24B9F0) times the frame's LTM (0x24B670), or just the camera's
// inverse for a frame whose first byte is 0xFF; a matrix not flagged orthonormal (+0xC & 3 != 3) gets 0x24B6F0.
// Gives the camera.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_00267078 {
PS2X_DECOMP(0x267078, CachedViewMatrix267078, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    // the game's own frame holds what its prologue saved (callees get a pointer into it)
    const int kSaved[] = {16, 17, 18, 19, 20, 21}; // s0 at +0xA0 down to s5 at +0x50 (sq)
    for (int i = 0; i < 6; ++i)
        std::memcpy(mem(rdram, frame.at(0xA0u - 0x10u * i)), &ctx->r[kSaved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28), out = arg(ctx, 1), cached = 0x705370u;
    uint32_t camera = arg(ctx, 0);
    if (camera == 0)
        camera = g.ld32(g.ld32(rw_engine::kGlobals) + 4u);
    const uint32_t objectFrame = g.ld32(arg(ctx, 2) + 8u);
    const uint32_t stamp = g.ld16(rw_engine::kGlobals + 8u);
    if (objectFrame != g.ld32(gp - 0x790Cu) || camera != g.ld32(gp - 0x7910u) || stamp != g.ld64(gp - 0x7908u))
    {
        const uint32_t cameraLtm = call(rdram, ctx, runtime, 0x226528u, {camera});
        const uint32_t inverse = frame.at(0);
        if (g.ld8(objectFrame) != 0xFFu)
        {
            call(rdram, ctx, runtime, 0x24B9F0u, {inverse, cameraLtm});
            const uint32_t ltm = call(rdram, ctx, runtime, 0x226528u, {g.ld32(objectFrame + 4u)});
            call(rdram, ctx, runtime, 0x24B670u, {cached, ltm, inverse});
        }
        else
            call(rdram, ctx, runtime, 0x24B9F0u, {cached, cameraLtm});
        if ((g.ld32(cached + 0xCu) & 3u) != 3u)
            call(rdram, ctx, runtime, 0x24B6F0u, {cached, cached});
        g.st32(gp - 0x790Cu, objectFrame);
        g.st64(gp - 0x7908u, stamp);
        g.st32(gp - 0x7910u, camera);
    }
    for (uint32_t q = 0; q < 0x40u; q += 0x10u) // lq / sq: the low 4 address bits are ignored
        std::memcpy(mem(rdram, (out + q) & ~0xFu), mem(rdram, cached + q), 16);
    return ret(ctx, camera);
}
} // namespace fn_00267078

// ===== 0x2671A8 GatherIndexedVectors (was 002671a8_GatherIndexedVectors.cpp) =====
// 0x2671A8 GatherIndexedVectors(indices, mesh, out): indices = {halfword list, count}. For each index copies the
// 16-byte vector at mesh's vertex array (+0x18) + index * 16 to out, out advancing by 16. Leaves v0 / f0 as the
// game does (the last source address and word, or v0 = count when there is nothing to copy).
#include <cstring>
#include "ps2x_decomp.h"
namespace fn_002671a8 {
PS2X_DECOMP(0x2671A8, GatherIndexedVectors, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = g.ld32(arg(ctx, 0) + 4);
    const uint32_t vertices = g.ld32(arg(ctx, 1) + 0x18);
    uint32_t index = g.ld32(arg(ctx, 0)), out = arg(ctx, 2);
    if (static_cast<int32_t>(count) <= 0)
        return ret(ctx, count);
    uint32_t left = count, from = 0, word = 0;
    do
    {
        for (uint32_t k = 0; k < 4; ++k)
        {
            from = (static_cast<uint32_t>(g.ld16(index)) << 4) + vertices;
            word = g.ld32(from + k * 4);
            g.st32(out + k * 4, word);
        }
        index += 2;
        out += 0x10;
    } while (--left != 0);
    std::memcpy(&ctx->f[0], &word, 4);
    ret(ctx, from);
}
} // namespace fn_002671a8

// ===== 0x267228 BuildHierarchyMatrices (was 00267228_BuildHierarchyMatrices.cpp) =====
// 0x267228 BuildHierarchyMatrices(clump, hierarchy): fills the global matrix array (the word at 0x67E6E0+0xC) for
// a hierarchy. With no plugin data (clump + the word at 0x67E6E0+4) every one of the hierarchy's count (its word
// +0) matrices becomes the identity (flags +0xC |= 0x20003). Else, with the data's frame count +4, local matrices +8
// and the source matrices from 0x282F10(hierarchy):
//  flag 2 (+0): out[i] = (source[i] * frame(entry i)) * base, base = the clump frame's matrix copied by 0x24B9F0 and
//               each entry's frame matrix from 0x226528(the word at +0x10 + 0xC + i*0x10);
//  flag 0x4000: out[i] = source[i] * local[i];
//  else:        out[i] = (source[i] * local[i]) * base.
// The products are VU0 macro code (vmulax / vmadday / vmaddz / vmaddw with vf0.w), done here the same way, leaving
// vf1-vf16, ACC and the MAC flags as the original does. Returns the matrix array.
// 0x130-byte frame: base +0 (flag 2) / +0x80 (else), the first product +0x40, ra +0xC0, s5..s0 +0xD0..+0x120.
// PS2RECOMP-QUIRK: the VU0 products go through PS2Recomp's PS2_VMUL / PS2_VADD (host rounding), as the
// recompiled code does; the real VU0 rounds toward zero.
#include "upper_fpu.h"
namespace fn_00267228 {
namespace
{
// one VU0 4x4 product as the game writes it: rows a..a+3 times rows b..b+3 into rows out..out+3
void vu0MulMatrix(R5900Context *ctx, int out, int a, int b)
{
    __m128 *const vf = ctx->vu0_vf;
    const auto splat = [&](int r, int lane) {
        switch (lane)
        {
        case 0: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(0, 0, 0, 0));
        case 1: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(1, 1, 1, 1));
        case 2: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(2, 2, 2, 2));
        default: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(3, 3, 3, 3));
        }
    };
    for (int i = 0; i < 4; ++i)
    {
        ctx->vu0_acc = PS2_VMUL(vf[b], splat(a + i, 0));
        PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xFu);
        ctx->vu0_acc = PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[b + 1], splat(a + i, 1)));
        PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xFu);
        if (i < 3)
        {
            vf[out + i] = PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[b + 2], splat(a + i, 2)));
            PS2_VU0_SET_MAC(ctx, vf[out + i], 0xFu);
        }
        else
        {
            ctx->vu0_acc = PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[b + 2], splat(a + i, 2)));
            PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xFu);
            vf[out + 3] = PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[b + 3], splat(0, 3)));
            PS2_VU0_SET_MAC(ctx, vf[out + 3], 0xFu);
        }
    }
}
} // namespace

PS2X_DECOMP(0x267228, BuildHierarchyMatrices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto lq = [&](int r, uint32_t a) { // lqc2 (the address's low 4 bits dropped)
        a &= ~0xFu;
        ctx->vu0_vf[r] = _mm_castsi128_ps(_mm_set_epi32(static_cast<int>(g.ld32(a + 12u)), static_cast<int>(g.ld32(a + 8u)),
                                                        static_cast<int>(g.ld32(a + 4u)), static_cast<int>(g.ld32(a))));
    };
    const auto sq = [&](int r, uint32_t a) { // sqc2
        a &= ~0xFu;
        uint32_t w[4];
        std::memcpy(w, &ctx->vu0_vf[r], 16);
        for (uint32_t k = 0; k < 4; ++k)
            g.st32(a + k * 4u, w[k]);
    };
    const auto lqMatrix = [&](int r, uint32_t a) {
        for (int k = 0; k < 4; ++k)
            lq(r + k, a + static_cast<uint32_t>(k) * 0x10u);
    };
    const auto sqMatrix = [&](int r, uint32_t a) {
        for (int k = 0; k < 4; ++k)
            sq(r + k, a + static_cast<uint32_t>(k) * 0x10u);
    };
    const uint64_t clump64 = reg64(ctx, 4), hier64 = reg64(ctx, 5);
    const uint32_t clump = static_cast<uint32_t>(clump64);
    Frame f(ctx, 0x130);
    const uint32_t sp = f.at(0);
    uint64_t s[12]; // s0-s5
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 6; ++i)
    {
        g.st64(f.at(0x120u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x128u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0xC0u), ra);
    const auto finish = [&](uint64_t out) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, out);
        retVoid(ctx);
    };
    const uint32_t globals = 0x67E6E0u;
    setReg(ctx, 3, globals);
    setReg64(ctx, 4, hier64);
    const uint32_t dataAt = clump + g.ld32(globals + 4u);
    setReg(ctx, 2, dataAt);
    const uint32_t data = g.ld32(dataAt);
    const uint64_t out64 = sx(g.ld32(globals + 0xCu));
    const uint32_t out = static_cast<uint32_t>(out64);
    if (data == 0)
    {
        // no data: identity matrices
        const uint32_t count = g.ld32(static_cast<uint32_t>(hier64));
        setReg(ctx, 4, count);
        setReg(ctx, 6, 0);
        if (count != 0)
        {
            setReg(ctx, 7, 0x20003u);
            setReg(ctx, 1, 0x3F800000u);
            ctx->f[1] = 1.0f;
            ctx->f[0] = 0.0f;
            uint32_t m = out, k = 0;
            do
            {
                g.st32(m + 0xCu, g.ld32(m + 0xCu) | 0x20003u);
                g.stf(m + 0x28u, 1.0f);
                g.stf(m + 0x14u, 1.0f);
                g.stf(m, 1.0f);
                for (const uint32_t o : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
                    g.stf(m + o, 0.0f);
                ++k;
                m += 0x40u;
            } while (k < count);
            setReg(ctx, 6, k);
            setReg(ctx, 3, m);
        }
        return finish(out64);
    }
    int32_t frames = static_cast<int32_t>(g.ld32(data + 4u));
    const uint32_t local = g.ld32(data + 8u);
    call(rdram, ctx, runtime, 0x282F10u);
    const uint32_t source = reg(ctx, 2);
    const uint32_t kind = g.ld32(data);
    setReg(ctx, 3, kind);
    if (kind & 2u)
    {
        // flag 2: (source * entry frame) * base (the local matrices are not used)
        setReg(ctx, 2, kind & 0x4000u);
        const uint32_t entries = g.ld32(data + 0x10u);
        g.st32(sp + 0xCu, 0);
        g.st32(sp + 0x4Cu, 0);
        setReg(ctx, 4, g.ld32(clump + 4u));
        call(rdram, ctx, runtime, 0x226528u);
        setReg(ctx, 5, reg(ctx, 2));
        setReg(ctx, 4, sp);
        call(rdram, ctx, runtime, 0x24B9F0u);
        if (frames > 0)
        {
            uint32_t entry = entries + 0xCu, m = out, src = source;
            do
            {
                setReg(ctx, 4, g.ld32(entry));
                call(rdram, ctx, runtime, 0x226528u);
                lqMatrix(1, src);
                lqMatrix(5, reg(ctx, 2));
                vu0MulMatrix(ctx, 9, 1, 5);
                sqMatrix(9, sp + 0x40u);
                lqMatrix(1, sp + 0x40u);
                lqMatrix(5, sp);
                vu0MulMatrix(ctx, 9, 1, 5);
                sqMatrix(9, m);
                m += 0x40u;
                src += 0x40u;
                entry += 0x10u;
            } while (--frames != 0);
        }
        return finish(out64);
    }
    const int64_t span = static_cast<int64_t>(frames) * 0x40;
    const auto setMult = [&](uint64_t base) {
        ctx->lo = sx(static_cast<uint32_t>(span));
        ctx->hi = sx(static_cast<uint32_t>(static_cast<uint64_t>(span) >> 32));
        setReg(ctx, 1, static_cast<uint32_t>(base) + static_cast<uint32_t>(span));
    };
    if (kind & 0x4000u)
    {
        // source * local
        setReg(ctx, 2, 0x40);
        uint32_t a1 = source, a0 = local, m = out;
        setMult(out);
        const uint32_t end = reg(ctx, 1);
        do
        {
            lqMatrix(1, a1);
            lqMatrix(5, a0);
            vu0MulMatrix(ctx, 9, 1, 5);
            sqMatrix(9, m);
            m += 0x40u;
            a1 += 0x40u;
            a0 += 0x40u;
        } while (end != m);
        setReg(ctx, 3, m);
        setReg(ctx, 5, a1);
        setReg(ctx, 4, a0);
        return finish(out64);
    }
    // (source * local) * base
    g.st32(sp + 0x8Cu, 0);
    setReg(ctx, 4, g.ld32(clump + 4u));
    call(rdram, ctx, runtime, 0x226528u);
    setReg(ctx, 5, reg(ctx, 2));
    setReg(ctx, 4, sp + 0x80u);
    call(rdram, ctx, runtime, 0x24B9F0u);
    setReg(ctx, 3, 0x40);
    uint32_t a1 = source, a0 = local, m = out;
    setMult(out);
    const uint32_t end = reg(ctx, 1);
    lqMatrix(13, sp + 0x80u);
    do
    {
        lqMatrix(1, a1);
        lqMatrix(5, a0);
        vu0MulMatrix(ctx, 9, 1, 5);
        vu0MulMatrix(ctx, 1, 9, 13);
        sqMatrix(1, m);
        m += 0x40u;
        a1 += 0x40u;
        a0 += 0x40u;
    } while (end != m);
    setReg(ctx, 5, a1);
    setReg(ctx, 4, a0);
    finish(out64);
}
} // namespace fn_00267228

// ===== 0x2675E8 CreateLinkedChildIfType1 (was 002675e8_CreateLinkedChildIfType1.cpp) =====
// 0x2675E8 CreateLinkedChildIfType1(obj): if obj->type (+0xC) is 1, child = 0x267A68(obj->word_0), obj->child (+0x10)
// = child and child->word_30 = obj->word_8, returning child; otherwise returns the type.
#include "ps2x_decomp.h"
namespace fn_002675e8 {
PS2X_DECOMP(0x2675E8, CreateLinkedChildIfType1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t type = g.ld32(obj + 0xCu);
    setReg(ctx, 3, 1);
    if (type != 1)
        return ret(ctx, type);
    const uint32_t child = call(rdram, ctx, runtime, 0x267A68u, {g.ld32(obj)});
    const uint32_t word8 = g.ld32(obj + 8u);
    g.st32(obj + 0x10u, child);
    g.st32(child + 0x30u, word8);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002675e8

// ===== 0x267630 LinkSkinToHierarchy (was 00267630_LinkSkinToHierarchy.cpp) =====
// 0x267630 LinkSkinToHierarchy(skin, table): only for skin type 2 (+0xC; else returns 2). Looks up the skin's id
// (+4) in table's entries (20 bytes each from table +0, count at +4, id at +8) and stores the found entry's +0x10
// at +0x10 of skin->target (+0), or 0 when the id is 0; nothing when the table is empty or the id is not found.
// Then skin +0x10 = 0x267C98() (with the registers as the game leaves them), and that object's +0x30 = skin +8.
// Returns that object.
#include "ps2x_decomp.h"
namespace fn_00267630 {
PS2X_DECOMP(0x267630, LinkSkinToHierarchy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t skin = arg(ctx, 0), table = arg(ctx, 1);
    if (g.ld32(skin + 0xC) != 2)
    {
        setReg(ctx, 3, g.ld32(skin + 0xC));
        return ret(ctx, 2);
    }
    const uint32_t id = g.ld32(skin + 4);
    const uint32_t target = g.ld32(skin);
    setReg(ctx, 7, id);
    setReg(ctx, 4, target);
    if (id == 0)
        g.st32(target + 0x10, 0);
    else
    {
        const uint32_t count = g.ld32(table + 4);
        setReg(ctx, 6, 0);
        setReg(ctx, 8, count);
        setReg(ctx, 2, count);
        if (count != 0)
        {
            const uint32_t entries = g.ld32(table);
            setReg(ctx, 3, entries);
            setReg(ctx, 5, entries);
            const uint32_t first = g.ld32(entries + 8);
            setReg(ctx, 2, first);
            if (id == first)
            {
                const uint32_t v = g.ld32(entries + 0x10);
                setReg(ctx, 2, v);
                g.st32(target + 0x10, v);
            }
            else
            {
                uint32_t i = 0;
                for (;;)
                {
                    ++i;
                    setReg(ctx, 6, i);
                    if (!(i < count))
                    {
                        setReg(ctx, 2, 0x14);
                        break;
                    }
                    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(i)) * 0x14;
                    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
                    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
                    const uint32_t entry = static_cast<uint32_t>(product) + entries;
                    setReg(ctx, 2, entry);
                    const uint32_t eid = g.ld32(entry + 8);
                    setReg(ctx, 3, eid);
                    if (id == eid)
                    {
                        setReg(ctx, 6, i + 1);
                        const uint32_t v = g.ld32(entry + 0x10);
                        setReg(ctx, 2, v);
                        g.st32(target + 0x10, v);
                        break;
                    }
                }
            }
        }
    }
    const uint32_t made = call(rdram, ctx, runtime, 0x267C98u);
    const uint32_t parent = g.ld32(skin + 8);
    setReg(ctx, 3, parent);
    g.st32(skin + 0x10, made);
    g.st32(made + 0x30, parent);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00267630

// ===== 0x2676E0 CreateChildByType (was 002676e0_CreateChildByType.cpp) =====
// 0x2676E0 CreateChildByType(obj): by obj->type (+0xC): 1 -> 0x2675E8 CreateLinkedChildIfType1(obj), 2 -> 0x267630(obj);
// any other type raises a RenderWare error (RwErrorSet({0x131, _rwerror(1)})). Returns what the call returns.
#include "ps2x_decomp.h"
namespace fn_002676e0 {
PS2X_DECOMP(0x2676E0, CreateChildByType, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t type = g.ld32(arg(ctx, 0) + 0xCu);
    setReg(ctx, 3, type);
    setReg(ctx, 2, 2); // the delay slot of the type-1 test
    if (type == 1)
    {
        call(rdram, ctx, runtime, 0x2675E8u);
        return retVoid(ctx);
    }
    if (type == 2)
    {
        setReg(ctx, 2, 0x131);
        call(rdram, ctx, runtime, 0x267630u);
        return retVoid(ctx);
    }
    const uint32_t error = stackFrame.at(0); // RwError { pluginID, errorCode }
    g.st32(error, 0x131);
    const uint32_t code = call(rdram, ctx, runtime, 0x24A120u, {1});
    g.st32(error + 4u, code);
    call(rdram, ctx, runtime, 0x24A068u, {error});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002676e0

// ===== 0x267748 PointerArrayCreate (was 00267748_PointerArrayCreate.cpp) =====
// 0x267748 PointerArrayCreate(array, capacity): an array of 0x14-byte entries; capacity 0 means 9. array->data (+0)
// = RwMalloc(capacity * 0x14, hint 0x01040131), capacity at +8, count (+4) and +0xC cleared. No check that the
// allocation worked, as in the game. Returns array.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00267748 {
PS2X_DECOMP(0x267748, PointerArrayCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t array = reg64(ctx, 4);
    const uint64_t capacity = reg64(ctx, 5) != 0 ? reg64(ctx, 5) : 9; // movn on the whole register
    const uint32_t rwMalloc = g.ld32(rw_engine::kMalloc);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, rwMalloc);
    const uint32_t data = call(rdram, ctx, runtime, rwMalloc, {static_cast<uint32_t>(capacity) * 0x14u, 0x01040131u});
    const uint32_t a = static_cast<uint32_t>(array);
    g.st32(a, data);
    g.st32(a + 8u, static_cast<uint32_t>(capacity));
    g.st32(a + 4u, 0);
    g.st32(a + 0xCu, 0);
    setReg64(ctx, 2, array);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00267748

// ===== 0x2677B0 FreeEntryArray14 (was 002677b0_FreeEntryArray14.cpp) =====
// 0x2677B0 FreeEntryArray14(array): the array holds entries of 0x14 bytes (data +0, count +4, re-read each step).
// For each entry with something at +0x10, releases it with 0x249198; then frees the data (memoryFuncs rwfree) and
// zeroes the four header words. Returns what the free returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002677b0 {
PS2X_DECOMP(0x2677B0, FreeEntryArray14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t array = arg(ctx, 0);
    for (uint32_t i = 0; i < g.ld32(array + 4u); ++i)
    {
        const uint32_t held = g.ld32(g.ld32(array) + 0x14u * i + 0x10u);
        if (held != 0)
            call(rdram, ctx, runtime, 0x249198u, {held});
    }
    setReg(ctx, 2, rw_engine::kGlobals);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {g.ld32(array)});
    g.st32(array + 0xCu, 0);
    g.st32(array + 8u, 0);
    g.st32(array + 4u, 0);
    g.st32(array + 0u, 0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002677b0

// ===== 0x267848 AddUniqueEntry267848 (was 00267848_AddUniqueEntry267848.cpp) =====
// 0x267848 AddUniqueEntry267848(list, entry): appends a copy of a 20-byte entry (its +0..+0xC, +0x10 cleared) to a
// list (+0 data, +4 count, +8 capacity, +0xC sorted), doubling the capacity with the engine's realloc (hint
// 0x1040131, the result not checked) when it is full, and re-sorts it (0x2676E0) when the list keeps itself sorted.
// An entry with the same id (+8) already there reports error 2 (plugin 0x131) and gives NULL; otherwise the list.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_00267848 {
namespace
{
uint32_t multLo(R5900Context* ctx, uint32_t a, uint32_t b) // mult: rd, lo and hi
{
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    return static_cast<uint32_t>(product);
}
} // namespace

PS2X_DECOMP(0x267848, AddUniqueEntry267848, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t list = arg(ctx, 0), entry = arg(ctx, 1);
    const uint32_t count = g.ld32(list + 4u);
    if (count != 0)
    {
        const uint32_t data = g.ld32(list), id = g.ld32(entry + 8u);
        setReg(ctx, 7, count); // a3 / a2 as the search leaves them for the calls after it
        if (g.ld32(data + 8u) != id)
            setReg(ctx, 6, id);
        for (uint32_t i = 0; i < count; ++i)
        {
            if (g.ld32(data + 20u * i + 8u) != id)
                continue;
            const uint32_t error = frame.at(0);
            g.st32(error, 0x131u);
            setReg(ctx, 2, 0x131u);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {2u}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
    }
    const uint32_t used = g.ld32(list + 4u);
    if (used == g.ld32(list + 8u))
    {
        const uint32_t capacity = used << 1;
        const uint32_t bytes = multLo(ctx, capacity, 20u);
        g.st32(list + 8u, capacity);
        g.st32(list, call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {g.ld32(list), bytes, 0x1040131u}));
    }
    const uint32_t index = g.ld32(list + 4u);
    const uint32_t offset = multLo(ctx, index, 20u);
    g.st32(list + 4u, index + 1u);
    const uint32_t slot = g.ld32(list) + offset;
    g.st32(slot + 8u, g.ld32(entry + 8u));
    g.st32(slot + 0xCu, g.ld32(entry + 0xCu));
    g.st32(slot, g.ld32(entry));
    const uint32_t word4 = g.ld32(entry + 4u);
    g.st32(slot + 0x10u, 0);
    g.st32(slot + 4u, word4);
    if (g.ld32(list + 0xCu) != 0)
        call(rdram, ctx, runtime, 0x2676E0u, {slot, list});
    return ret(ctx, list);
}
} // namespace fn_00267848

// ===== 0x267990 RebuildEntries14 (was 00267990_RebuildEntries14.cpp) =====
// 0x267990 RebuildEntries14(object): the object holds entries of 0x14 bytes (data +0, count +4, both re-read each
// step). Resets each with 0x2675E8(entry), then sets each up again with 0x267630(entry, object), and marks the
// object (+0xC = 1). Returns object.
#include "ps2x_decomp.h"
namespace fn_00267990 {
PS2X_DECOMP(0x267990, RebuildEntries14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t object = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(object);
    for (uint32_t i = 0; i < g.ld32(o + 4u); ++i)
        call(rdram, ctx, runtime, 0x2675E8u, {g.ld32(o) + 0x14u * i});
    for (uint32_t i = 0; i < g.ld32(o + 4u); ++i)
    {
        setReg64(ctx, 5, object);
        call(rdram, ctx, runtime, 0x267630u, {g.ld32(o) + 0x14u * i});
    }
    g.st32(o + 0xCu, 1);
    setReg(ctx, 3, 1);
    setReg64(ctx, 2, object);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00267990

// ===== 0x267A30 FindEntry14ByKey8 (was 00267a30_FindEntry14ByKey8.cpp) =====
// 0x267A30 FindEntry14ByKey8(array, key): array = {entries +0, count +4}; the first 0x14-byte entry whose +8 is key,
// or 0.
#include "ps2x_decomp.h"
namespace fn_00267a30 {
PS2X_DECOMP(0x267A30, FindEntry14ByKey8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), key = arg(ctx, 1);
    const uint32_t count = g.ld32(array + 4);
    if (count == 0)
        return ret(ctx, 0);
    uint32_t e = g.ld32(array);
    for (uint32_t i = 1;; ++i, e += 0x14)
    {
        if (g.ld32(e + 8) == key)
            return ret(ctx, e);
        if (!(i < count))
            return ret(ctx, 0);
    }
}
} // namespace fn_00267a30

// ===== 0x267A68 CreateTextureFromDesc (was 00267a68_CreateTextureFromDesc.cpp) =====
// 0x267A68 CreateTextureFromDesc(desc): builds an object from a creation record. obj = 0x249108(); obj+0x2C / +0x30
// = desc+0 / +4; r = 0x304B30(0x304878(obj), 0, raster = 0x308980(), 0); t = 0x304A18(r, raster+0 word, 0, 0); up to
// 10 pairs from desc+8 (stopping at a zero first word): 0x3083D0(t, a, b). By the kind at desc+0x58: 1-2:
// 0x3086D0(t, +0x5C, +0x60, +0x64); 3-5: 0x3085F8(t, same); 6: 0x3087A0(t, +0x5C, +0x60); otherwise an error
// {0x131, 0x24A120(0)} is reported with 0x24A068(&error). Then t = 0x308858(0x304A18(0x304360(r), raster+0, 0, 0),
// +0x68); 0x308888(t, the pair at *(desc+0x6C)); 0x3088E8 chained for slots 1..5 with desc+0x70..+0x80. Returns obj.
// 0xA0-byte frame: the error record at +0, ra at +0x10, s7..s0 at +0x20..+0x90.
#include "ps2x_decomp.h"
namespace fn_00267a68 {
PS2X_DECOMP(0x267A68, CreateTextureFromDesc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t desc64 = reg64(ctx, 4);
    const uint32_t desc = static_cast<uint32_t>(desc64);
    Frame f(ctx, 0xA0);
    const uint32_t sp = f.at(0);
    uint64_t s[16];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x90u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x98u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x10u), ra);
    // a call with whole 64-bit argument registers, as the original's daddu moves leave them
    const auto callR = [&](uint32_t fn, std::initializer_list<uint64_t> args) {
        int r = 4;
        for (const uint64_t a : args)
            setReg64(ctx, r++, a);
        call(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    setReg64(ctx, 18, desc64);
    setReg(ctx, 20, 0);
    const uint64_t obj = callR(0x249108u, {});
    setReg64(ctx, 23, obj);
    g.st32(static_cast<uint32_t>(obj) + 0x2Cu, g.ld32(desc));
    g.st32(static_cast<uint32_t>(obj) + 0x30u, g.ld32(desc + 4u));
    const uint64_t first = callR(0x304878u, {obj});
    setReg64(ctx, 21, first);
    const uint64_t raster = callR(0x308980u, {});
    setReg64(ctx, 22, raster);
    const uint64_t r = callR(0x304B30u, {first, 0u, raster, 0u});
    setReg64(ctx, 21, r);
    uint64_t t = callR(0x304A18u, {r, sx(g.ld32(static_cast<uint32_t>(raster))), 0u, 0u});
    setReg64(ctx, 19, t);
    uint32_t pair = desc + 8u;
    setReg(ctx, 5, pair);
    uint32_t v1 = g.ld32(pair);
    setReg(ctx, 3, v1);
    if (v1 != 0)
    {
        uint32_t n = 0;
        do
        {
            ++n;
            setReg(ctx, 20, n);
            setReg(ctx, 17, pair + 0xCu);
            setReg(ctx, 16, pair + 8u);
            callR(0x3083D0u, {t, sx(g.ld32(pair)), sx(g.ld32(pair + 4u))});
            pair += 8u;
        } while (n < 10u && g.ld32(pair) != 0);
    }
    const uint32_t kind = g.ld32(desc + 0x58u);
    setReg(ctx, 3, kind);
    if (kind < 7u && kind != 0)
    {
        setReg(ctx, 3, 0x6ABA90u + (kind << 2));
        setReg(ctx, 2, kind < 7u ? 1u : 0u);
        const uint64_t a = sx(g.ld32(desc + 0x5Cu)), b = sx(g.ld32(desc + 0x60u)), c = sx(g.ld32(desc + 0x64u));
        if (kind <= 2u)
            callR(0x3086D0u, {t, a, b, c});
        else if (kind <= 5u)
            callR(0x3085F8u, {t, a, b, c});
        else
            callR(0x3087A0u, {t, a, b});
    }
    else
    {
        if (kind == 0)
            setReg(ctx, 3, 0x6ABA90u);
        g.st32(sp, 0x131u);
        const uint64_t code = callR(0x24A120u, {0u});
        g.st32(sp + 4u, static_cast<uint32_t>(code));
        callR(0x24A068u, {sp});
    }
    const uint64_t r2 = callR(0x304360u, {r});
    const uint64_t t2 = callR(0x304A18u, {r2, sx(g.ld32(static_cast<uint32_t>(raster))), 0u, 0u});
    t = callR(0x308858u, {t2, sx(g.ld32(desc + 0x68u))});
    setReg64(ctx, 19, t);
    const uint32_t uv = g.ld32(desc + 0x6Cu);
    setReg(ctx, 3, uv);
    uint64_t chain = callR(0x308888u, {t, sx(g.ld32(uv)), sx(g.ld32(uv + 4u))});
    chain = callR(0x3088E8u, {t, 1u, sx(g.ld32(desc + 0x70u))});
    for (uint32_t slot = 2; slot <= 5u; ++slot)
        chain = callR(0x3088E8u, {chain, slot, sx(g.ld32(desc + 0x70u + (slot - 1u) * 4u))});
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00267a68

// ===== 0x267C98 CreateLightFromDesc (was 00267c98_CreateLightFromDesc.cpp) =====
// 0x267C98 CreateLightFromDesc(desc): makes an object with 0x249108 and copies the description's first two words
// into it (+0x2C / +0x30), then builds its light: 0x304878(object) a light, 0x307130() a frame, attached with
// 0x304B30(light, 0, frame, 0) and 0x304360; 0x304A18(that, the frame's first word, 0, 0); 0x3070A0(that, 1,
// desc+8) and (that, 2, desc+0xC); last 0x307100(that, desc+0x10). Returns the object.
// 0x50-byte frame: ra +0, s3..s0 +0x10..+0x40.
#include "ps2x_decomp.h"
namespace fn_00267c98 {
PS2X_DECOMP(0x267C98, CreateLightFromDesc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t desc = reg(ctx, 4); // s1
    Frame f(ctx, 0x50);
    uint64_t s[8]; // s0-s3
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 4; ++i)
    {
        g.st64(f.at(0x40u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x48u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const uint64_t object = fn(0x249108u); // s3
    g.st32(static_cast<uint32_t>(object) + 0x2Cu, g.ld32(desc));
    g.st32(static_cast<uint32_t>(object) + 0x30u, g.ld32(desc + 4u));
    setReg64(ctx, 4, object);
    const uint64_t light = fn(0x304878u); // s0
    const uint64_t frame = fn(0x307130u); // s2
    setReg64(ctx, 4, light);
    setReg(ctx, 5, 0);
    setReg64(ctx, 6, frame);
    setReg(ctx, 7, 0);
    setReg64(ctx, 4, fn(0x304B30u));
    const uint64_t r = fn(0x304360u);
    setReg64(ctx, 4, r);
    setReg(ctx, 5, g.ld32(static_cast<uint32_t>(frame)));
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    setReg64(ctx, 4, fn(0x304A18u));
    setReg(ctx, 5, 1);
    setReg(ctx, 6, g.ld32(desc + 8u));
    setReg64(ctx, 4, fn(0x3070A0u));
    setReg(ctx, 5, 2);
    setReg(ctx, 6, g.ld32(desc + 0xCu));
    setReg64(ctx, 4, fn(0x3070A0u));
    setReg(ctx, 5, g.ld32(desc + 0x10u));
    fn(0x307100u);
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, object);
    retVoid(ctx);
}
} // namespace fn_00267c98

// ===== 0x267D60 BeginTwoTextureMaterialPacket (was 00267d60_BeginTwoTextureMaterialPacket.cpp) =====
// 0x267D60 BeginTwoTextureMaterialPacket(mat): as 0x260770 BeginTexturedMaterialPacket, for a material with a
// two-texture effect e = *(*(mat+0x2C)+8 + 0x6B3888's offset): e+0 / e+0x40 two sources for 0x267078 (into frame
// +0 and +0x40), e+4 the first texture link t1 (else the first word of *(mat+0x2C)+8), e+0x44 the second t2,
// e+0x48 a word, e+0x68 / +0x70 / +0x78 three GS register values and e+0xC * e+0x10 a float k.
// - when the far plane (*0x730FC8 + 0x84) changed: gp-0x78F4 = it, gp-0x78F8 = 1 / (far - near (+0x80)).
// - gp-0x6F3C = 0. t1: 0x246A20(raster); 0x6B4134 = 1 unless its +0x23 low nibble is 6. t2: 0x246A20, then
//   0x246AF8(raster2, 1). t1: 0x246AF8(raster, 0). t2 again (and t1) when the raster's word at gp-0x6F04 + 0x58
//   is 0: 0x246AF8(raster2, 1) / (raster, 0).
// - t1: 0x6B3510 |= 0x10 (from gp-0x7B60, or 0x6B3510 after that call), 0x6B4138 = raster, 0x247788(raster,
//   frame+0x84, frame+0x80), 0x2477B0(raster, 0x6B34F8, t1+0x50); 0x6B34F0 = 1 when t1+0x50 bits 8-11 are 3,
//   gp-0x7B80 = 0x6B34F0 | 4 when bits 12-15 are too. Without: 0x6B4138 = 0, 0x6B3510 loses 0x10.
//   gp-0x7BA0 = (0x6B34D0, or gp-0x7BA0 when t1's bits 12-15 are not 3) | 1.
// - t2: 0x247788(raster2, frame+0x8C, frame+0x88), 0x2477B0(raster2, frame+0x90, t2+0x50); its clamp c = 1 when
//   bits 8-11 are 3, | 4 when bits 12-15 are. Both rasters' +0x14 under 9: 0x6B4138 = -1.
// - after 0x22EF58(0, 0x33): the tag {0x1000002B, 0} and 0x2B quads: UNPACK {0, 0x6C1403BC01000101}, {k, the
//   near / far pair}, then A+D: (ALPHA_1 0x8000000002, TEST_1 0x6B34D0 & 0x70000, FOGCOL 0x6B34E8, TEX0_1 frame
//   +0x80), (ALPHA_1 0x8000000048, TEST_1), the 3 quads at frame+0, (FOGCOL e+0x70, TEX0_2 frame+0x88), the
//   0x412 quad (mat+0x29 | 0x258 | (mat+0x28 & 1) << 5) << 15 | 0x30004000 in the high word), frame+0x40 /
//   +0x50, {frame+0x60, frame+0x68 | e+0x48 << 32}, the 0x5FC5F0 quad, DIRECT {0, 0x50000006 << 32}, then A+D
//   (0x43 e+0x68, CLAMP_2 c, 0x48 e+0x78 | 0x6B34D0 & 0x70000 (frame+0x98), TEX1_2 frame+0x90, 0x4F 0x6B34C0).
// - from the first GIF tag on, the 0x260770 packet (mat+0x47 unchanged), with the texture word and buffer quads.
// - after 0x22EF58(0, 5): {0x10000004, 0x50000004 << 32}, then A+D: ALPHA_1 0x6B3500, TEST_1 0x6B34D0, FOGCOL
//   0x6B34E8. Returns 1.
// 0x150-byte frame: the 0x267078 outputs +0 and +0x40, TEX0_1 +0x80 / +0x84 out, TEX0_2 +0x88 / +0x8C out, TEX1_2
// +0x90, the 0x48 value +0x98, 0x4F +0xA0, ra +0xB0, fp, s7..s0 +0xC0..+0x140.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"
namespace fn_00267d60 {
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

PS2X_DECOMP(0x267D60, BeginTwoTextureMaterialPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x150);
    const uint32_t sp = f.at(0);
    const int savedRegs[9] = {19, 21, 16, 17, 18, 20, 22, 23, 30};
    const uint32_t savedAt[9] = {0x110u, 0xF0u, 0x140u, 0x130u, 0x120u, 0x100u, 0xE0u, 0xD0u, 0xC0u};
    for (int i = 0; i < 9; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0xB0u, reg64(ctx, 31));
    setReg(ctx, 19, mat);

    // The effect and its two textures.
    const uint32_t base = g.ld32(g.ld32(mat + 0x2Cu) + 8u);
    const uint32_t e = g.ld32(base + g.ld32(0x6B3888u));
    const float k = mul_s(g.ldf(e + 0xCu), g.ldf(e + 0x10u));
    uint32_t t1 = g.ld32(e + 4u);
    if (t1 == 0)
        t1 = g.ld32(base);
    const uint32_t t2 = g.ld32(e + 0x44u);
    const uint32_t word48 = g.ld32(e + 0x48u);
    const uint64_t reg43 = g.ld64(e + 0x68u), fogcol2 = g.ld64(e + 0x70u);
    g.st64(sp + 0x98u, (g.ld64(0x6B34D0u) & 0x70000u) | g.ld64(e + 0x78u));
    g.st64(sp + 0x90u, 0);
    g.st64(sp + 0xA0u, g.ld64(0x6B34C0u));
    setReg(ctx, 4, g.ld32(e));
    setReg(ctx, 5, sp);
    setReg(ctx, 6, mat);
    setReg(ctx, 7, e);
    call(rdram, ctx, runtime, 0x267078u);
    setReg(ctx, 4, g.ld32(e + 0x40u));
    setReg(ctx, 5, sp + 0x40u);
    setReg(ctx, 6, mat);
    call(rdram, ctx, runtime, 0x267078u);

    const uint32_t cam = g.ld32(0x730FC8u);
    const float far = g.ldf(cam + 0x84u);
    if (!eq_s(far, g.ldf(gp - 0x78F4u)))
    {
        g.stf(gp - 0x78F4u, far);
        g.stf(gp - 0x78F8u, div_s(1.0f, sub_s(far, g.ldf(cam + 0x80u))));
    }
    g.st64(sp + 0x80u, 0);
    g.st64(sp + 0x88u, 0);
    g.st32(gp - 0x6F3Cu, 0);
    const auto setTexture = [&](uint32_t raster, uint32_t which) {
        setReg(ctx, 4, raster);
        setReg(ctx, 5, which);
        call(rdram, ctx, runtime, 0x246AF8u);
    };
    if (t1 != 0)
    {
        setReg(ctx, 4, g.ld32(t1));
        call(rdram, ctx, runtime, 0x246A20u);
        if ((g.ld8(g.ld32(t1) + 0x23u) & 0xFu) != 6u)
            g.st32(0x6B4134u, 1);
    }
    if (t2 != 0)
    {
        setReg(ctx, 4, g.ld32(t2));
        call(rdram, ctx, runtime, 0x246A20u);
        setTexture(g.ld32(t2), 1);
    }
    if (t1 != 0)
        setTexture(g.ld32(t1), 0);
    if (t2 != 0)
    {
        const uint32_t raster = g.ld32(t2);
        if (g.ld32(raster + g.ld32(gp - 0x6F04u) + 0x58u) == 0)
            setTexture(raster, 1);
    }
    bool testFromGp = false;
    if (t1 != 0)
    {
        const uint32_t raster = g.ld32(t1);
        uint64_t state = g.ld64(gp - 0x7B60u);
        if (g.ld32(raster + g.ld32(gp - 0x6F04u) + 0x58u) == 0)
        {
            setTexture(raster, 0);
            state = g.ld64(0x6B3510u);
        }
        g.st64(0x6B3510u, state | 0x10u);
        g.st32(0x6B4138u, g.ld32(t1));
        setReg(ctx, 4, g.ld32(t1));
        setReg(ctx, 5, sp + 0x84u);
        setReg(ctx, 6, sp + 0x80u);
        call(rdram, ctx, runtime, 0x247788u);
        setReg(ctx, 4, g.ld32(t1));
        setReg(ctx, 5, 0x6B34F8u);
        setReg(ctx, 6, g.ld8(t1 + 0x50u));
        call(rdram, ctx, runtime, 0x2477B0u);
        g.st64(0x6B34F0u, 0);
        if (((g.ld32(t1 + 0x50u) & 0xF00u) >> 8) == 3u)
            g.st64(0x6B34F0u, 1);
        if (((g.ld32(t1 + 0x50u) & 0xF000u) >> 12) == 3u)
            g.st64(gp - 0x7B80u, g.ld64(0x6B34F0u) | 4u);
        else
            testFromGp = true;
    }
    else
    {
        g.st32(0x6B4138u, 0);
        g.st64(0x6B3510u, g.ld64(0x6B3510u) & ~0x10ull);
    }
    const uint64_t test = testFromGp ? g.ld64(gp - 0x7BA0u) : g.ld64(0x6B34D0u);
    g.st64(gp - 0x7BA0u, test | 1u);
    uint64_t clamp2 = 0;
    if (t2 != 0)
    {
        setReg(ctx, 4, g.ld32(t2));
        setReg(ctx, 5, sp + 0x8Cu);
        setReg(ctx, 6, sp + 0x88u);
        call(rdram, ctx, runtime, 0x247788u);
        setReg(ctx, 4, g.ld32(t2));
        setReg(ctx, 5, sp + 0x90u);
        setReg(ctx, 6, g.ld8(t2 + 0x50u));
        call(rdram, ctx, runtime, 0x2477B0u);
        const uint32_t w = g.ld32(t2 + 0x50u);
        clamp2 = ((w & 0xF00u) >> 8) == 3u ? 1u : 0u;
        if (((w & 0xF000u) >> 12) == 3u)
            clamp2 |= 4u;
    }
    if (t1 != 0 && static_cast<int32_t>(g.ld32(g.ld32(t1) + 0x14u)) < 9 && t2 != 0 &&
        static_cast<int32_t>(g.ld32(g.ld32(t2) + 0x14u)) < 9)
        g.st32(0x6B4138u, 0xFFFFFFFFu);

    // The two-texture registers.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x33);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x1000002Bu, 0);
    const uint64_t tag2 = 0x1000000000008002ull;
    pushQuad(g, 0, 0x6C1403BC01000101ull);
    pushQuad(g, std::bit_cast<uint32_t>(k), static_cast<uint64_t>(g.ld32(gp - 0x78F4u)) << 32 | g.ld32(gp - 0x78F8u));
    pushQuad(g, 0x1000000000008004ull, 0xE);
    pushQuad(g, 0x8000000002ull, 0x42);
    pushQuad(g, g.ld64(0x6B34D0u) & 0x70000u, 0x47);
    pushQuad(g, g.ld64(0x6B34E8u), 0x3D);
    pushQuad(g, g.ld64(sp + 0x80u), 6);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, 0x8000000048ull, 0x42);
    pushQuad(g, g.ld64(0x6B34D0u) & 0x70000u, 0x47);
    pushCopy(g, sp);
    pushCopy(g, sp + 0x10u);
    pushCopy(g, sp + 0x20u);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, fogcol2, 0x3D);
    pushQuad(g, g.ld64(sp + 0x88u), 7);
    const uint32_t blendBits = (((g.ld8(mat + 0x28u) & 1u) << 5 | g.ld8(mat + 0x29u) | 0x258u) << 15) | 0x30004000u;
    pushQuad(g, static_cast<uint64_t>(blendBits) << 32, 0x412);
    pushCopy(g, sp + 0x40u);
    pushCopy(g, sp + 0x50u);
    pushQuad(g, g.ld64(sp + 0x60u), static_cast<uint64_t>(word48) << 32 | g.ld32(sp + 0x68u));
    pushCopy(g, 0x5FC5F0u);
    pushQuad(g, 0, 0x5000000600000000ull);
    pushQuad(g, 0x1000000000008005ull, 0xE);
    pushQuad(g, reg43, 0x43);
    pushQuad(g, clamp2, 9);
    pushQuad(g, g.ld64(sp + 0x98u), 0x48);
    pushQuad(g, g.ld64(sp + 0x90u), 0x15);
    pushQuad(g, g.ld64(sp + 0xA0u), 0x4F);

    // The material packet, as 0x260770.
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
    const float kc = (g.ld64(0x6B3510u) & 0x10u) ? fbits(0x3B011B50u) : fbits(0x3B808081u);
    const float r = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x44u)));
    const float gr = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x45u)));
    const float b = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x46u)));
    const float a = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x47u)));
    const float alpha = mul_s(a, fbits(0x3B011B50u));
    const float green = mul_s(gr, kc);
    const float blue = mul_s(b, kc);
    const float red = mul_s(r, kc);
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

    if (g.ld32(mat + 0x40u) != 0)
    {
        pushQuad(g, 0, 0x5000000400000000ull);
        pushQuad(g, 0x1000000000008003ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
        pushQuad(g, g.ld64(0x6B34F8u), 0x14);
        pushQuad(g, g.ld64(0x6B34F0u), 8);
    }
    else
    {
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0x5000000200000000ull);
        pushQuad(g, 0x1000000000008001ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
    }

    const uint32_t flags = g.ld8(mat + 0x28u);
    const uint32_t which = ((flags & 0x10u) | (flags & 8u)) >> 2 | (flags & 0x20u) >> 5;
    g.st8(mat + 0x2Bu, static_cast<uint8_t>(which));
    const uint32_t tex = g.ld32(g.ld32(g.ld32(mat + 4u) + 0x18u) + (which & 0xFFu) * 4u);
    if (tex != g.ld32(0x6B3554u))
    {
        pushQuad(g, static_cast<uint64_t>(tex) << 32 | 0x50000000u, 0);
        g.st32(0x6B3554u, tex);
    }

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
    // a1-t3 as the game leaves them (also at the 0x22EF58 call below when this one is not made)
    setReg(ctx, 5, buf);
    setReg(ctx, 6, 0x3000000);
    setReg(ctx, 7, 0x2000000);
    setReg(ctx, 8, 0x50000000);
    setReg(ctx, 9, counts);
    setReg(ctx, 10, 0xE);
    setReg(ctx, 11, 0);
    if (users == 1)
    {
        setReg(ctx, 4, counts);
        call(rdram, ctx, runtime, 0x22E5F8u);
    }

    // Back to one texture's registers.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 5);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x10000004u, 0x5000000400000000ull);
    pushQuad(g, 0x1000000000008003ull, 0xE);
    pushQuad(g, g.ld64(0x6B3500u), 0x42);
    pushQuad(g, g.ld64(0x6B34D0u), 0x47);
    pushQuad(g, g.ld64(0x6B34E8u), 0x3D);

    for (int i = 0; i < 9; ++i)
    {
        const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
        std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
    }
    setReg(ctx, 2, 1);
    setReg64(ctx, 31, g.ld64(sp + 0xB0u));
    retVoid(ctx);
}
} // namespace fn_00267d60

// ===== 0x2689D8 BeginEnvMapMaterialPacket (was 002689d8_BeginEnvMapMaterialPacket.cpp) =====
// 0x2689D8 BeginEnvMapMaterialPacket(mat): the two-texture setup of 0x267D60 BeginTwoTextureMaterialPacket
// without the 0x267078 parts and the fog range: base = *(mat+0x2C)+8 gives t1 = base+0 and the effect e =
// *(base + 0x6B3888's offset) gives t2 = e+0, e+0x28 (register 0x43), e+0x30 (FOGCOL_2: 0x6B34E8 when it is
// exactly 0x1000000) and e+0x38 (| 0x6B34D0 & 0x70000: register 0x48). The textures are set up as 0x267D60
// (TEX0_1 frame+0 / +4 out, TEX0_2 +8 / +0xC out, TEX1_2 +0x10).
// - after 0x22EF58(0, 0x24): the tag {0x1000001E, 0}, UNPACK {0, 0x6C0703BC01000101}, the 0x412 blend quad, then
//   A+D: (TEX0_1, FOGCOL 0x6B34E8), (TEX0_2, FOGCOL_2), DIRECT {0, 0x50000006 << 32}, A+D (0x43, CLAMP_2, 0x48,
//   TEX1_2, 0x4F 0x6B34C0).
// - from the first GIF tag on, the 0x260770 packet with the texture word and buffer quads.
// - after 0x22EF58(0, 3): {0x10000002, 0x50000002 << 32} and A+D FOGCOL 0x6B34E8. Returns 1.
// 0xC0-byte frame: TEX0_1 +0, TEX0_2 +8, TEX1_2 +0x10, ra +0x20, fp, s7..s0 +0x30..+0xB0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"
namespace fn_002689d8 {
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

PS2X_DECOMP(0x2689D8, BeginEnvMapMaterialPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    const int savedRegs[9] = {19, 21, 16, 17, 18, 20, 22, 23, 30};
    const uint32_t savedAt[9] = {0x80u, 0x60u, 0xB0u, 0xA0u, 0x90u, 0x70u, 0x50u, 0x40u, 0x30u};
    for (int i = 0; i < 9; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0x20u, reg64(ctx, 31));
    setReg(ctx, 19, mat);

    // The effect and its two textures.
    const uint32_t off = g.ld32(0x6B3888u);
    const uint64_t test0 = g.ld64(0x6B34D0u) & 0x70000u;
    const uint32_t base = g.ld32(g.ld32(mat + 0x2Cu) + 8u);
    const uint64_t fog = g.ld64(0x6B34E8u);
    const uint64_t reg4F = g.ld64(0x6B34C0u);
    const uint32_t t1 = g.ld32(base);
    const uint32_t e = g.ld32(base + off);
    uint64_t fogcol2 = g.ld64(e + 0x30u);
    const uint32_t t2 = g.ld32(e);
    const uint64_t reg43 = g.ld64(e + 0x28u);
    const uint64_t reg48 = test0 | g.ld64(e + 0x38u);
    // a1-t0 as the game leaves them for the first call
    setReg(ctx, 5, 0x70000);
    setReg64(ctx, 6, fogcol2 ^ 0x1000000u);
    setReg(ctx, 7, off);
    setReg64(ctx, 8, fog);
    if (fogcol2 == 0x1000000u)
        fogcol2 = fog;
    g.st64(sp + 0x10u, 0);
    g.st64(sp, 0);
    g.st64(sp + 8u, 0);
    g.st32(gp - 0x6F3Cu, 0);
    const auto setTexture = [&](uint32_t raster, uint32_t which) {
        setReg(ctx, 4, raster);
        setReg(ctx, 5, which);
        call(rdram, ctx, runtime, 0x246AF8u);
    };
    if (t1 != 0)
    {
        setReg(ctx, 4, g.ld32(t1));
        call(rdram, ctx, runtime, 0x246A20u);
        if ((g.ld8(g.ld32(t1) + 0x23u) & 0xFu) != 6u)
            g.st32(0x6B4134u, 1);
    }
    if (t2 != 0)
    {
        setReg(ctx, 4, g.ld32(t2));
        call(rdram, ctx, runtime, 0x246A20u);
        setTexture(g.ld32(t2), 1);
    }
    if (t1 != 0)
        setTexture(g.ld32(t1), 0);
    if (t2 != 0)
    {
        const uint32_t raster = g.ld32(t2);
        if (g.ld32(raster + g.ld32(gp - 0x6F04u) + 0x58u) == 0)
            setTexture(raster, 1);
    }
    bool testFromGp = false;
    if (t1 != 0)
    {
        const uint32_t raster = g.ld32(t1);
        uint64_t state = g.ld64(gp - 0x7B60u);
        if (g.ld32(raster + g.ld32(gp - 0x6F04u) + 0x58u) == 0)
        {
            setTexture(raster, 0);
            state = g.ld64(0x6B3510u);
        }
        g.st64(0x6B3510u, state | 0x10u);
        g.st32(0x6B4138u, g.ld32(t1));
        setReg(ctx, 4, g.ld32(t1));
        setReg(ctx, 5, sp + 4u);
        setReg(ctx, 6, sp);
        call(rdram, ctx, runtime, 0x247788u);
        setReg(ctx, 4, g.ld32(t1));
        setReg(ctx, 5, 0x6B34F8u);
        setReg(ctx, 6, g.ld8(t1 + 0x50u));
        call(rdram, ctx, runtime, 0x2477B0u);
        g.st64(0x6B34F0u, 0);
        if (((g.ld32(t1 + 0x50u) & 0xF00u) >> 8) == 3u)
            g.st64(0x6B34F0u, 1);
        if (((g.ld32(t1 + 0x50u) & 0xF000u) >> 12) == 3u)
            g.st64(gp - 0x7B80u, g.ld64(0x6B34F0u) | 4u);
        else
            testFromGp = true;
    }
    else
    {
        g.st32(0x6B4138u, 0);
        g.st64(0x6B3510u, g.ld64(0x6B3510u) & ~0x10ull);
    }
    const uint64_t test = testFromGp ? g.ld64(gp - 0x7BA0u) : g.ld64(0x6B34D0u);
    g.st64(gp - 0x7BA0u, test | 1u);
    uint64_t clamp2 = 0;
    if (t2 != 0)
    {
        setReg(ctx, 4, g.ld32(t2));
        setReg(ctx, 5, sp + 0xCu);
        setReg(ctx, 6, sp + 8u);
        call(rdram, ctx, runtime, 0x247788u);
        setReg(ctx, 4, g.ld32(t2));
        setReg(ctx, 5, sp + 0x10u);
        setReg(ctx, 6, g.ld8(t2 + 0x50u));
        call(rdram, ctx, runtime, 0x2477B0u);
        const uint32_t w = g.ld32(t2 + 0x50u);
        clamp2 = ((w & 0xF00u) >> 8) == 3u ? 1u : 0u;
        if (((w & 0xF000u) >> 12) == 3u)
            clamp2 |= 4u;
    }
    if (t1 != 0 && static_cast<int32_t>(g.ld32(g.ld32(t1) + 0x14u)) < 9 && t2 != 0 &&
        static_cast<int32_t>(g.ld32(g.ld32(t2) + 0x14u)) < 9)
        g.st32(0x6B4138u, 0xFFFFFFFFu);

    // The two-texture registers.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x24);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x1000001Eu, 0);
    const uint64_t tag2 = 0x1000000000008002ull;
    pushQuad(g, 0, 0x6C0703BC01000101ull);
    const uint32_t blendBits = (((g.ld8(mat + 0x28u) & 1u) << 5 | g.ld8(mat + 0x29u) | 0x258u) << 15) | 0x30004000u;
    pushQuad(g, static_cast<uint64_t>(blendBits) << 32, 0x412);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, g.ld64(sp), 6);
    pushQuad(g, g.ld64(0x6B34E8u), 0x3D);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, g.ld64(sp + 8u), 7);
    pushQuad(g, fogcol2, 0x3D);
    pushQuad(g, 0, 0x5000000600000000ull);
    pushQuad(g, 0x1000000000008005ull, 0xE);
    pushQuad(g, reg43, 0x43);
    pushQuad(g, clamp2, 9);
    pushQuad(g, reg48, 0x48);
    pushQuad(g, g.ld64(sp + 0x10u), 0x15);
    pushQuad(g, reg4F, 0x4F);

    // The material packet, as 0x260770.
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
    const float kc = (g.ld64(0x6B3510u) & 0x10u) ? fbits(0x3B011B50u) : fbits(0x3B808081u);
    const float r = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x44u)));
    const float gr = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x45u)));
    const float b = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x46u)));
    const float a = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x47u)));
    const float alpha = mul_s(a, fbits(0x3B011B50u));
    const float green = mul_s(gr, kc);
    const float blue = mul_s(b, kc);
    const float red = mul_s(r, kc);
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

    if (g.ld32(mat + 0x40u) != 0)
    {
        pushQuad(g, 0, 0x5000000400000000ull);
        pushQuad(g, 0x1000000000008003ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
        pushQuad(g, g.ld64(0x6B34F8u), 0x14);
        pushQuad(g, g.ld64(0x6B34F0u), 8);
    }
    else
    {
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0x5000000200000000ull);
        pushQuad(g, 0x1000000000008001ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
    }

    const uint32_t flags = g.ld8(mat + 0x28u);
    const uint32_t which = ((flags & 0x10u) | (flags & 8u)) >> 2 | (flags & 0x20u) >> 5;
    g.st8(mat + 0x2Bu, static_cast<uint8_t>(which));
    const uint32_t tex = g.ld32(g.ld32(g.ld32(mat + 4u) + 0x18u) + (which & 0xFFu) * 4u);
    if (tex != g.ld32(0x6B3554u))
    {
        pushQuad(g, static_cast<uint64_t>(tex) << 32 | 0x50000000u, 0);
        g.st32(0x6B3554u, tex);
    }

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
    // a1-t1 as the game leaves them (also at the 0x22EF58 call below when this one is not made)
    setReg(ctx, 5, buf);
    setReg(ctx, 6, 0x3000000);
    setReg(ctx, 7, 0x2000000);
    setReg(ctx, 8, 0x50000000);
    setReg(ctx, 9, counts);
    if (users == 1)
    {
        setReg(ctx, 4, counts);
        call(rdram, ctx, runtime, 0x22E5F8u);
    }

    // Back to one texture's registers.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 3);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x10000002u, 0x5000000200000000ull);
    pushQuad(g, 0x1000000000008001ull, 0xE);
    pushQuad(g, g.ld64(0x6B34E8u), 0x3D);

    for (int i = 0; i < 9; ++i)
    {
        const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
        std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
    }
    setReg(ctx, 2, 1);
    setReg64(ctx, 31, g.ld64(sp + 0x20u));
    retVoid(ctx);
}
} // namespace fn_002689d8

// ===== 0x2694A8 BeginEffectMaterialPacket (was 002694a8_BeginEffectMaterialPacket.cpp) =====
// 0x2694A8 BeginEffectMaterialPacket(mat): as 0x267D60 BeginTwoTextureMaterialPacket, for a material with an
// effect e = *(*(mat+0x2C)+8 + 0x6B3888's offset) that gives the texture-1 link t1 (the first word of
// *(mat+0x2C)+8), a second link t2 (e+0x40), two 0x40-byte blocks e+0 / e+4 (a missing one is a block in the
// frame +0: 1.0 at +0, +0x14, +0x28, 0 at the rest, +0xC |= 0x20003) and three GS values e+0x68 / +0x70 (FOGCOL;
// 0x1000000 means 0x6B34E8) / +0x78 (| 0x6B34D0 & 0x70000).
// - gp-0x6F3C = 0. t1: 0x246A20(raster); 0x6B4134 = 1 unless its +0x23 low nibble is 6. t2: 0x246A20, then
//   0x246AF8(raster2, 1). t1: 0x246AF8(raster, 0). t2 again (and t1) when the raster's word at gp-0x6F04 + 0x58
//   is 0: 0x246AF8(raster2, 1) / (raster, 0).
// - t1: 0x6B3510 |= 0x10 (from gp-0x7B60, or 0x6B3510 after that call), 0x6B4138 = raster, 0x247788(raster,
//   frame+0x44, frame+0x40), 0x2477B0(raster, 0x6B34F8, t1+0x50); 0x6B34F0 = 1 when t1+0x50 bits 8-11 are 3,
//   gp-0x7B80 = 0x6B34F0 | 4 when bits 12-15 are too. Without: 0x6B4138 = 0, 0x6B3510 loses 0x10.
//   gp-0x7BA0 = (0x6B34D0, or gp-0x7BA0 when t1's bits 12-15 are not 3) | 1.
// - t2: 0x247788(raster2, frame+0x4C, frame+0x48), 0x2477B0(raster2, frame+0x50, t2+0x50); its clamp c = 1 when
//   bits 8-11 are 3, | 4 when bits 12-15 are. Both rasters' +0x14 under 9: 0x6B4138 = -1.
// - after 0x22EF58(0, 0x27): the tag {0x10000021, 0} and 0x21 quads: UNPACK {0, 0x6C0A03BC01000101}, the blend
//   quad (as 0x267D60), A+D (TEX0_1 frame+0x40, FOGCOL 0x6B34E8), A+D (TEX0_2 frame+0x48, FOGCOL e+0x70), rows
//   0 / 1 / 3 of the two blocks side by side, DIRECT {0, 0x50000006 << 32}, A+D (0x43 e+0x68, CLAMP_2 c, 0x48
//   frame+0x58, TEX1_2 frame+0x50, 0x4F 0x6B34C0).
// - from the first GIF tag on, the 0x260770 packet (mat+0x47 unchanged), with the texture word and buffer quads.
// - after 0x22EF58(0, 3): {0x10000002, 0x50000002 << 32}, then A+D FOGCOL 0x6B34E8. Returns 1.
// 0x110-byte frame: the block +0, TEX0_1 +0x40 / +0x44 out, TEX0_2 +0x48 / +0x4C out, TEX1_2 +0x50, the 0x48 value
// +0x58, 0x4F +0x60, ra +0x70, fp, s7..s0 +0x80..+0x100.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"
namespace fn_002694a8 {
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

PS2X_DECOMP(0x2694A8, BeginEffectMaterialPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x110);
    const uint32_t sp = f.at(0);
    const int savedRegs[9] = {19, 22, 16, 17, 18, 20, 21, 23, 30};
    const uint32_t savedAt[9] = {0xD0u, 0xA0u, 0x100u, 0xF0u, 0xE0u, 0xC0u, 0xB0u, 0x90u, 0x80u};
    for (int i = 0; i < 9; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0x70u, reg64(ctx, 31));

    // The effect.
    const uint32_t offset = g.ld32(0x6B3888u);
    const uint32_t base = g.ld32(g.ld32(mat + 0x2Cu) + 8u);
    const uint32_t t1 = g.ld32(base);
    const uint32_t e = g.ld32(base + offset);
    g.st64(sp + 0x60u, g.ld64(0x6B34C0u));
    const uint64_t reg43 = g.ld64(e + 0x68u);
    uint64_t fogcol2 = g.ld64(e + 0x70u);
    const uint32_t t2 = g.ld32(e + 0x40u);
    const uint64_t changed = fogcol2 ^ 0x1000000u;
    if (changed == 0)
        fogcol2 = g.ld64(0x6B34E8u);
    g.st64(sp + 0x50u, 0);
    g.st64(sp + 0x58u, (g.ld64(0x6B34D0u) & 0x70000u) | g.ld64(e + 0x78u));
    // a1-t0 as the game leaves them for the first callee
    setReg(ctx, 5, 0x70000u);
    setReg64(ctx, 6, changed);
    setReg(ctx, 7, offset);
    setReg64(ctx, 8, g.ld64(0x6B34E8u));
    uint32_t block1 = g.ld32(e), block2 = g.ld32(e + 4u);
    if (block1 == 0 || block2 == 0)
    {
        if (block1 == 0)
            block1 = sp;
        if (block2 == 0)
            block2 = sp;
        g.stf(sp, 1.0f);
        g.stf(sp + 0x30u, 0.0f);
        g.st32(sp + 0xCu, g.ld32(sp + 0xCu) | 0x20003u);
        g.stf(sp + 0x28u, 1.0f);
        g.stf(sp + 0x14u, 1.0f);
        for (uint32_t o : {0x10u, 8u, 4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.stf(sp + o, 0.0f);
    }
    g.st64(sp + 0x40u, 0);
    g.st64(sp + 0x48u, 0);
    g.st32(gp - 0x6F3Cu, 0);

    // The two textures.
    const auto setTexture = [&](uint32_t raster, uint32_t which) {
        setReg(ctx, 4, raster);
        setReg(ctx, 5, which);
        call(rdram, ctx, runtime, 0x246AF8u);
    };
    if (t1 != 0)
    {
        setReg(ctx, 4, g.ld32(t1));
        call(rdram, ctx, runtime, 0x246A20u);
        if ((g.ld8(g.ld32(t1) + 0x23u) & 0xFu) != 6u)
            g.st32(0x6B4134u, 1);
    }
    if (t2 != 0)
    {
        setReg(ctx, 4, g.ld32(t2));
        call(rdram, ctx, runtime, 0x246A20u);
        setTexture(g.ld32(t2), 1);
    }
    if (t1 != 0)
        setTexture(g.ld32(t1), 0);
    if (t2 != 0)
    {
        const uint32_t raster = g.ld32(t2);
        if (g.ld32(raster + g.ld32(gp - 0x6F04u) + 0x58u) == 0)
            setTexture(raster, 1);
    }
    bool testFromGp = false;
    if (t1 != 0)
    {
        const uint32_t raster = g.ld32(t1);
        uint64_t state = g.ld64(gp - 0x7B60u);
        if (g.ld32(raster + g.ld32(gp - 0x6F04u) + 0x58u) == 0)
        {
            setTexture(raster, 0);
            state = g.ld64(0x6B3510u);
        }
        g.st64(0x6B3510u, state | 0x10u);
        g.st32(0x6B4138u, g.ld32(t1));
        setReg(ctx, 4, g.ld32(t1));
        setReg(ctx, 5, sp + 0x44u);
        setReg(ctx, 6, sp + 0x40u);
        call(rdram, ctx, runtime, 0x247788u);
        setReg(ctx, 4, g.ld32(t1));
        setReg(ctx, 5, 0x6B34F8u);
        setReg(ctx, 6, g.ld8(t1 + 0x50u));
        call(rdram, ctx, runtime, 0x2477B0u);
        g.st64(0x6B34F0u, 0);
        if (((g.ld32(t1 + 0x50u) & 0xF00u) >> 8) == 3u)
            g.st64(0x6B34F0u, 1);
        if (((g.ld32(t1 + 0x50u) & 0xF000u) >> 12) == 3u)
            g.st64(gp - 0x7B80u, g.ld64(0x6B34F0u) | 4u);
        else
            testFromGp = true;
    }
    else
    {
        g.st32(0x6B4138u, 0);
        g.st64(0x6B3510u, g.ld64(0x6B3510u) & ~0x10ull);
    }
    const uint64_t test = testFromGp ? g.ld64(gp - 0x7BA0u) : g.ld64(0x6B34D0u);
    g.st64(gp - 0x7BA0u, test | 1u);
    uint64_t clamp2 = 0;
    if (t2 != 0)
    {
        setReg(ctx, 4, g.ld32(t2));
        setReg(ctx, 5, sp + 0x4Cu);
        setReg(ctx, 6, sp + 0x48u);
        call(rdram, ctx, runtime, 0x247788u);
        setReg(ctx, 4, g.ld32(t2));
        setReg(ctx, 5, sp + 0x50u);
        setReg(ctx, 6, g.ld8(t2 + 0x50u));
        call(rdram, ctx, runtime, 0x2477B0u);
        const uint32_t w = g.ld32(t2 + 0x50u);
        clamp2 = ((w & 0xF00u) >> 8) == 3u ? 1u : 0u;
        if (((w & 0xF000u) >> 12) == 3u)
            clamp2 |= 4u;
    }
    if (t1 != 0 && static_cast<int32_t>(g.ld32(g.ld32(t1) + 0x14u)) < 9 && t2 != 0 &&
        static_cast<int32_t>(g.ld32(g.ld32(t2) + 0x14u)) < 9)
        g.st32(0x6B4138u, 0xFFFFFFFFu);

    // The effect's registers.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x27);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x10000021u, 0);
    const uint64_t tag2 = 0x1000000000008002ull;
    pushQuad(g, 0, 0x6C0A03BC01000101ull);
    const uint32_t blendBits = (((g.ld8(mat + 0x28u) & 1u) << 5 | g.ld8(mat + 0x29u) | 0x258u) << 15) | 0x30004000u;
    pushQuad(g, static_cast<uint64_t>(blendBits) << 32, 0x412);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, g.ld64(sp + 0x40u), 6);
    pushQuad(g, g.ld64(0x6B34E8u), 0x3D);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, g.ld64(sp + 0x48u), 7);
    pushQuad(g, fogcol2, 0x3D);
    for (uint32_t row : {0u, 0x10u, 0x30u})
        pushQuad(g, g.ld64(block1 + row), g.ld64(block2 + row));
    pushQuad(g, 0, 0x5000000600000000ull);
    pushQuad(g, 0x1000000000008005ull, 0xE);
    pushQuad(g, reg43, 0x43);
    pushQuad(g, clamp2, 9);
    pushQuad(g, g.ld64(sp + 0x58u), 0x48);
    pushQuad(g, g.ld64(sp + 0x50u), 0x15);
    pushQuad(g, g.ld64(sp + 0x60u), 0x4F);
    pushQuad(g, 0, 0x6c0103fa01000404ull);

    // The material packet, as 0x260770 from its first GIF tag on.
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
    const float kc = (g.ld64(0x6B3510u) & 0x10u) ? fbits(0x3B011B50u) : fbits(0x3B808081u);
    const float r = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x44u)));
    const float gr = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x45u)));
    const float b = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x46u)));
    const float a = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x47u)));
    const float alpha = mul_s(a, fbits(0x3B011B50u));
    const float green = mul_s(gr, kc);
    const float blue = mul_s(b, kc);
    const float red = mul_s(r, kc);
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

    if (g.ld32(mat + 0x40u) != 0)
    {
        pushQuad(g, 0, 0x5000000400000000ull);
        pushQuad(g, 0x1000000000008003ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
        pushQuad(g, g.ld64(0x6B34F8u), 0x14);
        pushQuad(g, g.ld64(0x6B34F0u), 8);
    }
    else
    {
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0x5000000200000000ull);
        pushQuad(g, 0x1000000000008001ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
    }

    const uint32_t flags = g.ld8(mat + 0x28u);
    const uint32_t which = ((flags & 0x10u) | (flags & 8u)) >> 2 | (flags & 0x20u) >> 5;
    g.st8(mat + 0x2Bu, static_cast<uint8_t>(which));
    const uint32_t tex = g.ld32(g.ld32(g.ld32(mat + 4u) + 0x18u) + (which & 0xFFu) * 4u);
    if (tex != g.ld32(0x6B3554u))
    {
        pushQuad(g, static_cast<uint64_t>(tex) << 32 | 0x50000000u, 0);
        g.st32(0x6B3554u, tex);
    }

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
    // a1-t1 as the game leaves them (also at the 0x22EF58 call below when this one is not made)
    setReg(ctx, 5, buf);
    setReg(ctx, 6, 0x3000000);
    setReg(ctx, 7, 0x2000000);
    setReg(ctx, 8, 0x50000000);
    setReg(ctx, 9, counts);
    if (users == 1)
    {
        setReg(ctx, 4, counts);
        call(rdram, ctx, runtime, 0x22E5F8u);
    }


    // Back to one texture's fog colour.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 3);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x10000002u, 0x5000000200000000ull);
    pushQuad(g, 0x1000000000008001ull, 0xE);
    pushQuad(g, g.ld64(0x6B34E8u), 0x3D);

    for (int i = 0; i < 9; ++i)
    {
        const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
        std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
    }
    setReg(ctx, 2, 1);
    setReg64(ctx, 31, g.ld64(sp + 0x70u));
    retVoid(ctx);
}
} // namespace fn_002694a8

// ===== 0x26A028 BeginFogEffectMaterialPacket (was 0026a028_BeginFogEffectMaterialPacket.cpp) =====
// 0x26A028 BeginFogEffectMaterialPacket(mat): the 0x267D60 family with one texture. The effect e = *(*(mat+0x2C)+8
// + 0x6B3888's offset): e+0 a source for 0x267078 (into the frame +0), e+4 the texture link t (else the first word
// of *(mat+0x2C)+8; it is stored at mat+0x40) and e+0xC * e+0x10 a float k.
// - 0x267078(e+0, frame, mat). When the far plane (*0x730FC8 + 0x84) changed: gp-0x78BC = it, gp-0x78C0 =
//   1 / (far - near (+0x80)).
// - t: 0x246A20(*t). Then the texture state as 0x260770 BeginTexturedMaterialPacket does it for its link
//   (gp-0x6F3C, 0x6B4134, 0x6B4138 / gp-0x7B60 / 0x246AF8, the filter 0x6B34F8, clamp 0x6B34F0, test 0x6B34D0).
// - after 0x22EF58(0, 0x21): the tag {0x1000001A, 0} and quads: UNPACK {0, 0x6C0A03BC01000101}, {k, far << 32 |
//   1 / (far - near)}, A+D (ALPHA_1 0x8000000002, TEST_1 0x6B34D0 & 0x70000), A+D (ALPHA_1 0x8000000048,
//   TEST_1), the 3 quads at frame+0.
// - from the first GIF tag on, the 0x260770 packet (mat+0x47 unchanged), with the texture word and buffer quads.
// - after 0x22EF58(0, 4): {0x10000003, 0x50000003 << 32}, then A+D: ALPHA_1 0x6B3500, TEST_1 0x6B34D0. Returns 1.
// 0x90-byte frame: the 0x267078 output +0, ra +0x40, s3..s0 +0x50..+0x80.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"
namespace fn_0026a028 {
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

PS2X_DECOMP(0x26A028, BeginFogEffectMaterialPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    const int savedRegs[4] = {18, 19, 16, 17};
    const uint32_t savedAt[4] = {0x60u, 0x50u, 0x80u, 0x70u};
    for (int i = 0; i < 4; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0x40u, reg64(ctx, 31));

    // The effect.
    const uint32_t base = g.ld32(g.ld32(mat + 0x2Cu) + 8u);
    const uint32_t e = g.ld32(base + g.ld32(0x6B3888u));
    const float k = mul_s(g.ldf(e + 0xCu), g.ldf(e + 0x10u));
    uint32_t link = g.ld32(e + 4u);
    setReg(ctx, 4, g.ld32(e));
    setReg(ctx, 5, sp);
    setReg(ctx, 6, mat);
    call(rdram, ctx, runtime, 0x267078u);
    const uint32_t cam = g.ld32(0x730FC8u);
    const float far = g.ldf(cam + 0x84u);
    if (!eq_s(far, g.ldf(gp - 0x78BCu)))
    {
        g.stf(gp - 0x78BCu, far);
        g.stf(gp - 0x78C0u, div_s(1.0f, sub_s(far, g.ldf(cam + 0x80u))));
    }
    if (link == 0)
        link = g.ld32(base);
    if (link != 0)
    {
        setReg(ctx, 4, g.ld32(link));
        call(rdram, ctx, runtime, 0x246A20u);
    }
    g.st32(mat + 0x40u, link);

    // The texture and its sampling state, as 0x260770.
    const uint32_t raster = link != 0 ? g.ld32(link) : 0u;
    g.st32(gp - 0x6F3Cu, 0);
    if (raster != 0)
    {
        const uint32_t kind = g.ld8(raster + 0x23u) & 0xFu;
        g.st32(0x6B4134u, (kind == 1u) | (kind == 5u));
    }
    bool useLinkFlag = false;
    if (raster != g.ld32(0x6B4138u))
    {
        if (raster != 0)
        {
            g.st64(gp - 0x7B60u, g.ld64(gp - 0x7B60u) | 0x10u);
            setReg(ctx, 4, raster);
            setReg(ctx, 5, 0);
            call(rdram, ctx, runtime, 0x246AF8u);
            g.st32(gp - 0x6F38u, raster);
        }
        else
        {
            g.st64(0x6B3510u, g.ld64(gp - 0x7B60u) & ~0x10ull);
            g.st32(0x6B4138u, raster);
        }
        if (link == 0)
            useLinkFlag = true;
        else
        {
            uint64_t filter = g.ld64(gp - 0x7B78u) & ~0x1E0ull;
            switch (g.ld8(link + 0x50u))
            {
            case 6: filter |= 0x160u; break;
            case 5: filter |= 0xC0u; break;
            case 4: filter |= 0x120u; break;
            case 3: filter |= 0x80u; break;
            case 2: filter |= 0x60u; break;
            default: break;
            }
            g.st64(0x6B34F8u, filter);
            g.st64(0x6B34F0u, 0);
            if (((g.ld32(link + 0x50u) & 0xF00u) >> 8) == 3u)
                g.st64(0x6B34F0u, 1);
            if (((g.ld32(link + 0x50u) & 0xF000u) >> 12) == 3u)
            {
                g.st64(0x6B34F0u, g.ld64(0x6B34F0u) | 4u);
                useLinkFlag = true;
            }
        }
    }
    const uint32_t alphaTest = useLinkFlag ? g.ld32(0x6B4134u) : g.ld32(gp - 0x6F3Cu);
    uint64_t test = g.ld64(gp - 0x7BA0u);
    if (alphaTest != 0)
        test |= 1u;
    else
        test &= ~1ull;
    g.st64(0x6B34D0u, test);

    // The fog registers.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x21);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x1000001Au, 0);
    pushQuad(g, 0, 0x6C0A03BC01000101ull);
    pushQuad(g, std::bit_cast<uint32_t>(k), static_cast<uint64_t>(g.ld32(gp - 0x78BCu)) << 32 | g.ld32(gp - 0x78C0u));
    const uint64_t tag2 = 0x1000000000008002ull;
    pushQuad(g, tag2, 0xE);
    pushQuad(g, 0x8000000002ull, 0x42);
    pushQuad(g, g.ld64(0x6B34D0u) & 0x70000u, 0x47);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, 0x8000000048ull, 0x42);
    pushQuad(g, g.ld64(0x6B34D0u) & 0x70000u, 0x47);
    pushCopy(g, sp);
    pushCopy(g, sp + 0x10u);
    pushCopy(g, sp + 0x20u);
    pushQuad(g, 0, 0x6c0103fa01000404ull);

    // The material packet, as 0x260770 from its first GIF tag on.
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
    const float kc = (g.ld64(0x6B3510u) & 0x10u) ? fbits(0x3B011B50u) : fbits(0x3B808081u);
    const float r = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x44u)));
    const float gr = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x45u)));
    const float b = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x46u)));
    const float a = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x47u)));
    const float alpha = mul_s(a, fbits(0x3B011B50u));
    const float green = mul_s(gr, kc);
    const float blue = mul_s(b, kc);
    const float red = mul_s(r, kc);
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

    if (g.ld32(mat + 0x40u) != 0)
    {
        pushQuad(g, 0, 0x5000000400000000ull);
        pushQuad(g, 0x1000000000008003ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
        pushQuad(g, g.ld64(0x6B34F8u), 0x14);
        pushQuad(g, g.ld64(0x6B34F0u), 8);
    }
    else
    {
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0x5000000200000000ull);
        pushQuad(g, 0x1000000000008001ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
    }

    const uint32_t flags = g.ld8(mat + 0x28u);
    const uint32_t which = ((flags & 0x10u) | (flags & 8u)) >> 2 | (flags & 0x20u) >> 5;
    g.st8(mat + 0x2Bu, static_cast<uint8_t>(which));
    const uint32_t tex = g.ld32(g.ld32(g.ld32(mat + 4u) + 0x18u) + (which & 0xFFu) * 4u);
    if (tex != g.ld32(0x6B3554u))
    {
        pushQuad(g, static_cast<uint64_t>(tex) << 32 | 0x50000000u, 0);
        g.st32(0x6B3554u, tex);
    }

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
    // a1-t1 as the game leaves them (also at the 0x22EF58 call below when this one is not made)
    setReg(ctx, 5, buf);
    setReg(ctx, 6, 0x3000000);
    setReg(ctx, 7, 0x2000000);
    setReg(ctx, 8, 0x50000000);
    setReg(ctx, 9, counts);
    if (users == 1)
    {
        setReg(ctx, 4, counts);
        call(rdram, ctx, runtime, 0x22E5F8u);
    }



    // Back to the plain registers.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 4);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x10000003u, 0x5000000300000000ull);
    pushQuad(g, 0x1000000000008002ull, 0xE);
    pushQuad(g, g.ld64(0x6B3500u), 0x42);
    pushQuad(g, g.ld64(0x6B34D0u), 0x47);

    for (int i = 0; i < 4; ++i)
    {
        const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
        std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
    }
    setReg(ctx, 2, 1);
    setReg64(ctx, 31, g.ld64(sp + 0x40u));
    retVoid(ctx);
}
} // namespace fn_0026a028

// ===== 0x26AA28 BeginTwoTextureFogMaterialPacket (was 0026aa28_BeginTwoTextureFogMaterialPacket.cpp) =====
// 0x26AA28 BeginTwoTextureFogMaterialPacket(mat): the 0x267D60 family. The effect e = *(*(mat+0x2C)+8 + 0x6B3888's
// offset) gives a source e+0 for 0x267078 (into the frame +0), a second texture link t2 (e+4), a word e+8 and GS
// values e+0x28 (0x43), e+0x30 (FOGCOL_2) and e+0x38 (| 0x6B34D0 & 0x70000, 0x48); the first link t1 is the first
// word of *(mat+0x2C)+8.
// - 0x267078(e+0, frame, mat), then the two textures as 0x2694A8 BeginEffectMaterialPacket (gp-0x6F3C, 0x246A20 /
//   0x246AF8, 0x6B3510, 0x6B4138, 0x247788 / 0x2477B0 into frame +0x40 / +0x44 and +0x48 / +0x4C / +0x50, the
//   filter / clamp / test words, CLAMP_2 c, 0x6B4138 = -1 for two small rasters).
// - after 0x22EF58(0, 0x28): the tag {0x10000022, 0} and quads: UNPACK {0, 0x6C0B03BC01000101}, A+D (FOGCOL_2
//   e+0x30, TEX0_2 frame+0x48), A+D (FOGCOL 0x6B34E8, TEX0_1 frame+0x40), the blend quad (as 0x267D60), frame+0 /
//   +0x10, {frame+0x20, e+8 << 32 | frame+0x28}, the 0x62C4D0 quad, DIRECT {0, 0x50000006 << 32}, A+D (0x43 e+0x28,
//   CLAMP_2 c, 0x48, TEX1_2 frame+0x50, 0x4F 0x6B34C0).
// - from the first GIF tag on, the 0x260770 packet (mat+0x47 unchanged), with the texture word and buffer quads.
// - after 0x22EF58(0, 3): {0x10000002, 0x50000002 << 32}, then A+D FOGCOL 0x6B34E8. Returns 1.
// 0x100-byte frame: the 0x267078 output +0, TEX0_1 +0x40 / +0x44 out, TEX0_2 +0x48 / +0x4C out, TEX1_2 +0x50, 0x4F
// +0x58, ra +0x60, fp, s7..s0 +0x70..+0xF0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"
namespace fn_0026aa28 {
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

PS2X_DECOMP(0x26AA28, BeginTwoTextureFogMaterialPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x100);
    const uint32_t sp = f.at(0);
    const int savedRegs[9] = {19, 20, 30, 16, 17, 18, 21, 22, 23};
    const uint32_t savedAt[9] = {0xC0u, 0xB0u, 0x70u, 0xF0u, 0xE0u, 0xD0u, 0xA0u, 0x90u, 0x80u};
    for (int i = 0; i < 9; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0x60u, reg64(ctx, 31));

    // The effect.
    const uint32_t offset = g.ld32(0x6B3888u);
    const uint64_t testBits = g.ld64(0x6B34D0u) & 0x70000u;
    const uint32_t base = g.ld32(g.ld32(mat + 0x2Cu) + 8u);
    g.st64(sp + 0x58u, g.ld64(0x6B34C0u));
    const uint32_t t1 = g.ld32(base);
    const uint32_t e = g.ld32(base + offset);
    const uint32_t word8 = g.ld32(e + 8u);
    const uint32_t t2 = g.ld32(e + 4u);
    const uint64_t reg48 = testBits | g.ld64(e + 0x38u);
    const uint64_t reg43 = g.ld64(e + 0x28u), fogcol2 = g.ld64(e + 0x30u);
    g.st64(sp + 0x50u, 0);
    setReg(ctx, 4, g.ld32(e));
    setReg(ctx, 5, sp);
    setReg(ctx, 6, mat);
    setReg64(ctx, 7, testBits);
    setReg(ctx, 8, offset);
    call(rdram, ctx, runtime, 0x267078u);
    g.st64(sp + 0x40u, 0);
    g.st64(sp + 0x48u, 0);
    g.st32(gp - 0x6F3Cu, 0);

    // The two textures.
    const auto setTexture = [&](uint32_t raster, uint32_t which) {
        setReg(ctx, 4, raster);
        setReg(ctx, 5, which);
        call(rdram, ctx, runtime, 0x246AF8u);
    };
    if (t1 != 0)
    {
        setReg(ctx, 4, g.ld32(t1));
        call(rdram, ctx, runtime, 0x246A20u);
        if ((g.ld8(g.ld32(t1) + 0x23u) & 0xFu) != 6u)
            g.st32(0x6B4134u, 1);
    }
    if (t2 != 0)
    {
        setReg(ctx, 4, g.ld32(t2));
        call(rdram, ctx, runtime, 0x246A20u);
        setTexture(g.ld32(t2), 1);
    }
    if (t1 != 0)
        setTexture(g.ld32(t1), 0);
    if (t2 != 0)
    {
        const uint32_t raster = g.ld32(t2);
        if (g.ld32(raster + g.ld32(gp - 0x6F04u) + 0x58u) == 0)
            setTexture(raster, 1);
    }
    bool testFromGp = false;
    if (t1 != 0)
    {
        const uint32_t raster = g.ld32(t1);
        uint64_t state = g.ld64(gp - 0x7B60u);
        if (g.ld32(raster + g.ld32(gp - 0x6F04u) + 0x58u) == 0)
        {
            setTexture(raster, 0);
            state = g.ld64(0x6B3510u);
        }
        g.st64(0x6B3510u, state | 0x10u);
        g.st32(0x6B4138u, g.ld32(t1));
        setReg(ctx, 4, g.ld32(t1));
        setReg(ctx, 5, sp + 0x44u);
        setReg(ctx, 6, sp + 0x40u);
        call(rdram, ctx, runtime, 0x247788u);
        setReg(ctx, 4, g.ld32(t1));
        setReg(ctx, 5, 0x6B34F8u);
        setReg(ctx, 6, g.ld8(t1 + 0x50u));
        call(rdram, ctx, runtime, 0x2477B0u);
        g.st64(0x6B34F0u, 0);
        if (((g.ld32(t1 + 0x50u) & 0xF00u) >> 8) == 3u)
            g.st64(0x6B34F0u, 1);
        if (((g.ld32(t1 + 0x50u) & 0xF000u) >> 12) == 3u)
            g.st64(gp - 0x7B80u, g.ld64(0x6B34F0u) | 4u);
        else
            testFromGp = true;
    }
    else
    {
        g.st32(0x6B4138u, 0);
        g.st64(0x6B3510u, g.ld64(0x6B3510u) & ~0x10ull);
    }
    const uint64_t test = testFromGp ? g.ld64(gp - 0x7BA0u) : g.ld64(0x6B34D0u);
    g.st64(gp - 0x7BA0u, test | 1u);
    uint64_t clamp2 = 0;
    if (t2 != 0)
    {
        setReg(ctx, 4, g.ld32(t2));
        setReg(ctx, 5, sp + 0x4Cu);
        setReg(ctx, 6, sp + 0x48u);
        call(rdram, ctx, runtime, 0x247788u);
        setReg(ctx, 4, g.ld32(t2));
        setReg(ctx, 5, sp + 0x50u);
        setReg(ctx, 6, g.ld8(t2 + 0x50u));
        call(rdram, ctx, runtime, 0x2477B0u);
        const uint32_t w = g.ld32(t2 + 0x50u);
        clamp2 = ((w & 0xF00u) >> 8) == 3u ? 1u : 0u;
        if (((w & 0xF000u) >> 12) == 3u)
            clamp2 |= 4u;
    }
    if (t1 != 0 && static_cast<int32_t>(g.ld32(g.ld32(t1) + 0x14u)) < 9 && t2 != 0 &&
        static_cast<int32_t>(g.ld32(g.ld32(t2) + 0x14u)) < 9)
        g.st32(0x6B4138u, 0xFFFFFFFFu);

    // The effect's registers.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x28);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x10000022u, 0);
    const uint64_t tag2 = 0x1000000000008002ull;
    pushQuad(g, 0, 0x6C0B03BC01000101ull);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, fogcol2, 0x3D);
    pushQuad(g, g.ld64(sp + 0x48u), 7);
    pushQuad(g, tag2, 0xE);
    pushQuad(g, g.ld64(0x6B34E8u), 0x3D);
    pushQuad(g, g.ld64(sp + 0x40u), 6);
    const uint32_t blendBits = (((g.ld8(mat + 0x28u) & 1u) << 5 | g.ld8(mat + 0x29u) | 0x258u) << 15) | 0x30004000u;
    pushQuad(g, static_cast<uint64_t>(blendBits) << 32, 0x412);
    pushCopy(g, sp);
    pushCopy(g, sp + 0x10u);
    pushQuad(g, g.ld64(sp + 0x20u), static_cast<uint64_t>(word8) << 32 | g.ld32(sp + 0x28u));
    pushCopy(g, 0x62C4D0u);
    pushQuad(g, 0, 0x5000000600000000ull);
    pushQuad(g, 0x1000000000008005ull, 0xE);
    pushQuad(g, reg43, 0x43);
    pushQuad(g, clamp2, 9);
    pushQuad(g, reg48, 0x48);
    pushQuad(g, g.ld64(sp + 0x50u), 0x15);
    pushQuad(g, g.ld64(sp + 0x58u), 0x4F);
    pushQuad(g, 0, 0x6c0103fa01000404ull);

    // The material packet, as 0x260770 from its first GIF tag on.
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
    const float kc = (g.ld64(0x6B3510u) & 0x10u) ? fbits(0x3B011B50u) : fbits(0x3B808081u);
    const float r = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x44u)));
    const float gr = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x45u)));
    const float b = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x46u)));
    const float a = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x47u)));
    const float alpha = mul_s(a, fbits(0x3B011B50u));
    const float green = mul_s(gr, kc);
    const float blue = mul_s(b, kc);
    const float red = mul_s(r, kc);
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

    if (g.ld32(mat + 0x40u) != 0)
    {
        pushQuad(g, 0, 0x5000000400000000ull);
        pushQuad(g, 0x1000000000008003ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
        pushQuad(g, g.ld64(0x6B34F8u), 0x14);
        pushQuad(g, g.ld64(0x6B34F0u), 8);
    }
    else
    {
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0x5000000200000000ull);
        pushQuad(g, 0x1000000000008001ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
    }

    const uint32_t flags = g.ld8(mat + 0x28u);
    const uint32_t which = ((flags & 0x10u) | (flags & 8u)) >> 2 | (flags & 0x20u) >> 5;
    g.st8(mat + 0x2Bu, static_cast<uint8_t>(which));
    const uint32_t tex = g.ld32(g.ld32(g.ld32(mat + 4u) + 0x18u) + (which & 0xFFu) * 4u);
    if (tex != g.ld32(0x6B3554u))
    {
        pushQuad(g, static_cast<uint64_t>(tex) << 32 | 0x50000000u, 0);
        g.st32(0x6B3554u, tex);
    }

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
    // a1-t2 as the game leaves them (also at the 0x22EF58 call below when this one is not made)
    setReg(ctx, 5, buf);
    setReg(ctx, 6, 0x3000000);
    setReg(ctx, 7, 0x2000000);
    setReg(ctx, 8, 0x50000000);
    setReg(ctx, 9, counts);
    setReg(ctx, 10, 0);
    if (users == 1)
    {
        setReg(ctx, 4, counts);
        call(rdram, ctx, runtime, 0x22E5F8u);
    }


    // Back to one texture's fog colour.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 3);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x10000002u, 0x5000000200000000ull);
    pushQuad(g, 0x1000000000008001ull, 0xE);
    pushQuad(g, g.ld64(0x6B34E8u), 0x3D);

    for (int i = 0; i < 9; ++i)
    {
        const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
        std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
    }
    setReg(ctx, 2, 1);
    setReg64(ctx, 31, g.ld64(sp + 0x60u));
    retVoid(ctx);
}
} // namespace fn_0026aa28

// ===== 0x26B540 BeginBlockEffectMaterialPacket (was 0026b540_BeginBlockEffectMaterialPacket.cpp) =====
// 0x26B540 BeginBlockEffectMaterialPacket(mat): the 0x267D60 family. The effect e = *(*(mat+0x2C)+8 + 0x6B3888's
// offset) gives a 0x40-byte block e+0 (when missing, one in the frame +0: 1.0 at +0, +0x14, +0x28, 0 at the rest,
// +0xC |= 0x20003); the texture is the material's own link mat+0x40.
// - link: 0x246A20(*link). Then the texture state as 0x260770 BeginTexturedMaterialPacket (gp-0x6F3C, 0x6B4134,
//   0x6B4138 / gp-0x7B60 / 0x246AF8, the filter 0x6B34F8, clamp 0x6B34F0, test 0x6B34D0).
// - after 0x22EF58(0, 4): UNPACK {0x10000003, 0x6C0303BC01000404} and rows 0 / 1 / 3 of the block (low halves).
// - after 0x22EF58(0, 0x12): the tag {0x1000000F, 0}, then the 0x260770 packet from its first GIF tag (mat+0x47
//   unchanged), with the texture word and buffer quads. Returns 1.
// 0x90-byte frame: the block +0, ra +0x40, s3..s0 +0x50..+0x80.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"
namespace fn_0026b540 {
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

PS2X_DECOMP(0x26B540, BeginBlockEffectMaterialPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mat = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    const int savedRegs[4] = {18, 16, 17, 19};
    const uint32_t savedAt[4] = {0x60u, 0x80u, 0x70u, 0x50u};
    for (int i = 0; i < 4; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0x40u, reg64(ctx, 31));

    // The effect's block.
    const uint32_t e = g.ld32(g.ld32(g.ld32(mat + 0x2Cu) + 8u) + g.ld32(0x6B3888u));
    uint32_t block = g.ld32(e);
    if (block == 0)
    {
        block = sp;
        g.stf(sp, 1.0f);
        g.stf(sp + 0x30u, 0.0f);
        g.st32(sp + 0xCu, g.ld32(sp + 0xCu) | 0x20003u);
        g.stf(sp + 0x28u, 1.0f);
        g.stf(sp + 0x14u, 1.0f);
        for (uint32_t o : {0x10u, 8u, 4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.stf(sp + o, 0.0f);
    }
    if (const uint32_t first = g.ld32(mat + 0x40u); first != 0)
    {
        setReg(ctx, 4, g.ld32(first));
        call(rdram, ctx, runtime, 0x246A20u);
    }
    const uint32_t link = g.ld32(mat + 0x40u);

    // The texture and its sampling state, as 0x260770.
    const uint32_t raster = link != 0 ? g.ld32(link) : 0u;
    g.st32(gp - 0x6F3Cu, 0);
    if (raster != 0)
    {
        const uint32_t kind = g.ld8(raster + 0x23u) & 0xFu;
        g.st32(0x6B4134u, (kind == 1u) | (kind == 5u));
    }
    bool useLinkFlag = false;
    if (raster != g.ld32(0x6B4138u))
    {
        if (raster != 0)
        {
            g.st64(gp - 0x7B60u, g.ld64(gp - 0x7B60u) | 0x10u);
            setReg(ctx, 4, raster);
            setReg(ctx, 5, 0);
            call(rdram, ctx, runtime, 0x246AF8u);
            g.st32(gp - 0x6F38u, raster);
        }
        else
        {
            g.st64(0x6B3510u, g.ld64(gp - 0x7B60u) & ~0x10ull);
            g.st32(0x6B4138u, raster);
        }
        if (link == 0)
            useLinkFlag = true;
        else
        {
            uint64_t filter = g.ld64(gp - 0x7B78u) & ~0x1E0ull;
            switch (g.ld8(link + 0x50u))
            {
            case 6: filter |= 0x160u; break;
            case 5: filter |= 0xC0u; break;
            case 4: filter |= 0x120u; break;
            case 3: filter |= 0x80u; break;
            case 2: filter |= 0x60u; break;
            default: break;
            }
            g.st64(0x6B34F8u, filter);
            g.st64(0x6B34F0u, 0);
            if (((g.ld32(link + 0x50u) & 0xF00u) >> 8) == 3u)
                g.st64(0x6B34F0u, 1);
            if (((g.ld32(link + 0x50u) & 0xF000u) >> 12) == 3u)
            {
                g.st64(0x6B34F0u, g.ld64(0x6B34F0u) | 4u);
                useLinkFlag = true;
            }
        }
    }
    const uint32_t alphaTest = useLinkFlag ? g.ld32(0x6B4134u) : g.ld32(gp - 0x6F3Cu);
    uint64_t test = g.ld64(gp - 0x7BA0u);
    if (alphaTest != 0)
        test |= 1u;
    else
        test &= ~1ull;
    g.st64(0x6B34D0u, test);

    // The block.
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 4);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x10000003u, 0x6C0303BC01000404ull);
    for (uint32_t row : {0u, 0x10u, 0x30u})
        pushQuad(g, g.ld64(block + row), 0);
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x12);
    call(rdram, ctx, runtime, 0x22EF58u);
    pushQuad(g, 0x1000000Fu, 0);
    pushQuad(g, 0, 0x6c0103fa01000404ull);

    // The material packet, as 0x260770 from its first GIF tag on.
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
    const float kc = (g.ld64(0x6B3510u) & 0x10u) ? fbits(0x3B011B50u) : fbits(0x3B808081u);
    const float r = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x44u)));
    const float gr = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x45u)));
    const float b = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x46u)));
    const float a = cvtsw(static_cast<int32_t>(g.ld8(mat + 0x47u)));
    const float alpha = mul_s(a, fbits(0x3B011B50u));
    const float green = mul_s(gr, kc);
    const float blue = mul_s(b, kc);
    const float red = mul_s(r, kc);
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

    if (g.ld32(mat + 0x40u) != 0)
    {
        pushQuad(g, 0, 0x5000000400000000ull);
        pushQuad(g, 0x1000000000008003ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
        pushQuad(g, g.ld64(0x6B34F8u), 0x14);
        pushQuad(g, g.ld64(0x6B34F0u), 8);
    }
    else
    {
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0);
        pushQuad(g, 0, 0x5000000200000000ull);
        pushQuad(g, 0x1000000000008001ull, 0xE);
        pushQuad(g, g.ld64(0x6B34D0u), 0x47);
    }

    const uint32_t flags = g.ld8(mat + 0x28u);
    const uint32_t which = ((flags & 0x10u) | (flags & 8u)) >> 2 | (flags & 0x20u) >> 5;
    g.st8(mat + 0x2Bu, static_cast<uint8_t>(which));
    const uint32_t tex = g.ld32(g.ld32(g.ld32(mat + 4u) + 0x18u) + (which & 0xFFu) * 4u);
    if (tex != g.ld32(0x6B3554u))
    {
        pushQuad(g, static_cast<uint64_t>(tex) << 32 | 0x50000000u, 0);
        g.st32(0x6B3554u, tex);
    }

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
    // a1-t1 as the game leaves them (also at the 0x22EF58 call below when this one is not made)
    setReg(ctx, 5, buf);
    setReg(ctx, 6, 0x3000000);
    setReg(ctx, 7, 0x2000000);
    setReg(ctx, 8, 0x50000000);
    setReg(ctx, 9, counts);
    if (users == 1)
    {
        setReg(ctx, 4, counts);
        call(rdram, ctx, runtime, 0x22E5F8u);
    }




    for (int i = 0; i < 4; ++i)
    {
        const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
        std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
    }
    setReg(ctx, 2, 1);
    setReg64(ctx, 31, g.ld64(sp + 0x40u));
    retVoid(ctx);
}
} // namespace fn_0026b540

// ===== 0x26BE20 Cos26BE20 (was 0026be20_Cos26BE20.cpp) =====
// 0x26BE20 Cos26BE20(x) (C library, cos on soft doubles in whole registers): |x| <= pi/4 is __kernel_cos(x, 0)
// (0x270880); inf / NaN give x - x (0x1F7660); else 0x26E7F8 reduces x into y[2] on the stack and n & 3 picks
// kernel_cos(y0, y1), 0 - kernel_sin(y0, y1, 1) (0x271638), 0 - kernel_cos or kernel_sin.
#include "ps2x_decomp.h"
namespace fn_0026be20 {
PS2X_DECOMP(0x26BE20, Cos26BE20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31)); // the game's saved ra (the reducer gets a pointer here)
    const uint64_t x = reg64(ctx, 4);
    const auto call64 = [&](uint32_t fn, std::initializer_list<uint64_t> args) {
        int r = 4;
        for (const uint64_t a : args)
            setReg64(ctx, r++, a);
        call(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    const int32_t ix = static_cast<int32_t>(static_cast<int64_t>(x) >> 32) & 0x7FFFFFFF;
    if (!(0x3FE921FB < ix))
    {
        call64(0x270880u, {x, 0});
        return retVoid(ctx);
    }
    if (0x7FEFFFFF < ix)
    {
        call64(0x1F7660u, {x, x});
        return retVoid(ctx);
    }
    const uint32_t y = frame.at(0);
    const uint32_t n = static_cast<uint32_t>(call64(0x26E7F8u, {x, y})) & 3u;
    setReg(ctx, 3, n);
    const uint64_t y0 = g.ld64(y), y1 = g.ld64(y + 8u);
    switch (n)
    {
    case 0:
        call64(0x270880u, {y0, y1});
        break;
    case 1:
        call64(0x1F7660u, {0, call64(0x271638u, {y0, y1, 1})});
        break;
    case 2:
        call64(0x1F7660u, {0, call64(0x270880u, {y0, y1})});
        break;
    default:
        call64(0x271638u, {y0, y1, 1});
        break;
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0026be20

// ===== 0x26BF28 Sin26BF28 (was 0026bf28_Sin26BF28.cpp) =====
// 0x26BF28 Sin26BF28(x) (C library, sin on soft doubles in whole registers): |x| <= pi/4 is __kernel_sin(x, 0, 0)
// (0x271638); inf / NaN give x - x (0x1F7660); else 0x26E7F8 reduces x into y[2] on the stack and n & 3 picks
// kernel_sin(y0, y1, 1), kernel_cos(y0, y1) (0x270880), or 0 minus one of them.
#include "ps2x_decomp.h"
namespace fn_0026bf28 {
PS2X_DECOMP(0x26BF28, Sin26BF28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31)); // the game's saved ra (the reducer gets a pointer here)
    const uint64_t x = reg64(ctx, 4);
    const auto call64 = [&](uint32_t fn, std::initializer_list<uint64_t> args) {
        int r = 4;
        for (const uint64_t a : args)
            setReg64(ctx, r++, a);
        call(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    const int32_t ix = static_cast<int32_t>(static_cast<int64_t>(x) >> 32) & 0x7FFFFFFF;
    if (!(0x3FE921FB < ix))
    {
        call64(0x271638u, {x, 0, 0});
        return retVoid(ctx);
    }
    if (0x7FEFFFFF < ix)
    {
        call64(0x1F7660u, {x, x});
        return retVoid(ctx);
    }
    const uint32_t y = frame.at(0);
    const uint32_t n = static_cast<uint32_t>(call64(0x26E7F8u, {x, y})) & 3u;
    setReg(ctx, 3, n);
    const uint64_t y0 = g.ld64(y), y1 = g.ld64(y + 8u);
    switch (n)
    {
    case 0:
        call64(0x271638u, {y0, y1, 1});
        break;
    case 1:
        call64(0x270880u, {y0, y1});
        break;
    case 2:
        call64(0x1F7660u, {0, call64(0x271638u, {y0, y1, 1})});
        break;
    default:
        call64(0x1F7660u, {0, call64(0x270880u, {y0, y1})});
        break;
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0026bf28

// ===== 0x26C020 Atanf26C020 (was 0026c020_Atanf26C020.cpp) =====
// 0x26C020 Atanf26C020(x) (C library atanf, fdlibm's s_atanf.c): |x| >= 2^34 gives +-(atanhi[3] + atanlo[3])
// (x + x for NaN); |x| < 2^-29 gives x (the "huge + x > 1" test). Otherwise |x| (0x26C488 fabsf) is reduced by
// its range (< 7/16 none, < 11/16 (2x-1)/(2+x), < 19/16 (x-1)/(x+1), < 39/16 (x-1.5)/(1+1.5x), else -1/x) and
// the odd / even halves of the 11-term polynomial (aT at 0x6ABAD0) are summed; the table (atanhi at 0x6ABAB0,
// atanlo at 0x6ABAC0) gives the offset of the range, and the sign of x comes back.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0026c020 {
PS2X_DECOMP(0x26C020, Atanf26C020, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    constexpr uint32_t kAtanHi = 0x6ABAB0u, kAtanLo = 0x6ABAC0u, kAT = 0x6ABAD0u;
    float x = ctx->f[12];
    uint32_t bits;
    std::memcpy(&bits, &x, 4);
    const int32_t hx = static_cast<int32_t>(bits);
    const int32_t ix = static_cast<int32_t>(bits & 0x7FFFFFFFu);
    // the result in f0, v0 as the path leaves it; s0 / s1 come back from the frame
    auto finish = [&](float result, uint32_t v0)
    {
        ctx->f[0] = result;
        setReg(ctx, 2, v0);
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 17, ld<uint64_t>(rdram, frame.at(0x10)));
        ctx->pc = reg(ctx, 31);
    };

    if (ix > 0x507FFFFF)
    {
        if (ix > 0x7F800000)
            return finish(add_s(x, x), 1);
        if (hx > 0)
            return finish(add_s(g.ldf(kAtanHi + 0xCu), g.ldf(kAtanLo + 0xCu)), 0x6B0000u);
        return finish(sub_s(neg_s(g.ldf(kAtanHi + 0xCu)), g.ldf(kAtanLo + 0xCu)), 0x6B0000u);
    }

    int32_t id;
    if (ix <= 0x3EDFFFFF)
    {
        id = -1;
        if (ix <= 0x30FFFFFF && lt_s(1.0f, add_s(x, fbits(0x7149F2CAu))))
            return finish(x, 0);
    }
    else
    {
        setReg64(ctx, 16, static_cast<uint32_t>(ix));
        setReg64(ctx, 17, static_cast<int64_t>(hx));
        call(rdram, ctx, runtime, 0x26C488u, {});
        x = ctx->f[0];
        if (ix <= 0x3F97FFFF)
        {
            if (ix <= 0x3F2FFFFF)
            {
                id = 0;
                x = div_s(sub_s(add_s(x, x), 1.0f), add_s(x, 2.0f));
            }
            else
            {
                id = 1;
                x = div_s(sub_s(x, 1.0f), add_s(x, 1.0f));
            }
        }
        else if (ix <= 0x401BFFFF)
        {
            id = 2;
            x = div_s(sub_s(x, 1.5f), add_s(mul_s(x, 1.5f), 1.0f));
        }
        else
        {
            id = 3;
            x = div_s(-1.0f, x);
        }
    }

    auto aT = [&](uint32_t i) { return g.ldf(kAT + 4u * i); };
    const float z = mul_s(x, x);
    const float w = mul_s(z, z);
    // the odd terms (aT0, 2, .., 10) and the even ones (aT1, 3, .., 9), interleaved as the game computes them
    float odd = add_s(aT(8), mul_s(w, aT(10)));
    float even = add_s(aT(7), mul_s(w, aT(9)));
    odd = add_s(aT(6), mul_s(w, odd));
    even = add_s(aT(5), mul_s(w, even));
    odd = add_s(aT(4), mul_s(w, odd));
    even = add_s(aT(3), mul_s(w, even));
    odd = add_s(aT(2), mul_s(w, odd));
    even = add_s(aT(1), mul_s(w, even));
    const float s1 = mul_s(z, add_s(aT(0), mul_s(w, odd)));
    const float s2 = mul_s(w, even);
    if (id < 0)
        return finish(sub_s(x, mul_s(x, add_s(s1, s2))), kAT);
    float result = sub_s(g.ldf(kAtanHi + 4u * id), sub_s(sub_s(mul_s(x, add_s(s1, s2)), g.ldf(kAtanLo + 4u * id)), x));
    if (hx < 0)
        result = neg_s(result);
    return finish(result, kAtanLo + 4u * static_cast<uint32_t>(id));
}
} // namespace fn_0026c020

// ===== 0x26C2C8 ceilf (was 0026c2c8_ceilf.cpp) =====
// 0x26C2C8 ceilf(x) (newlib s_ceilf.c, here with the EE's float add/compare): result in f0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0026c2c8 {
PS2X_DECOMP(0x26C2C8, ceilf, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const float x = farg(ctx, 0);
    const float huge = fbits(0x7149F2CAu); // 1e30
    uint32_t ix = std::bit_cast<uint32_t>(x);
    const int32_t j0 = ((static_cast<int32_t>(ix) >> 23) & 0xFF) - 0x7F;
    if (j0 < 23)
    {
        if (j0 < 0)
        {
            if (lt_s(0.0f, add_s(x, huge)))
                ix = static_cast<int32_t>(ix) < 0 ? 0x80000000u : ix != 0 ? 0x3F800000u : 0u;
        }
        else
        {
            const uint32_t i = 0x007FFFFFu >> j0;
            if ((ix & i) == 0)
            {
                ctx->f[0] = x;
                return retVoid(ctx);
            }
            if (lt_s(0.0f, add_s(x, huge)))
            {
                if (static_cast<int32_t>(ix) > 0)
                    ix += 0x00800000u >> j0;
                ix &= ~i;
            }
        }
        ctx->f[12] = fbits(ix);
        ctx->f[0] = fbits(ix);
        return retVoid(ctx);
    }
    ctx->f[0] = j0 == 0x80 ? add_s(x, x) : x; // inf or NaN : integral
    retVoid(ctx);
}
} // namespace fn_0026c2c8

// ===== 0x26C3A0 Cosf26C3A0 (was 0026c3a0_Cosf26C3A0.cpp) =====
// 0x26C3A0 Cosf26C3A0(x) (C library cosf): |x| <= pi/4 (bits 0x3F490FD8): __kernel_cosf 0x271810(x, 0).
// Inf / NaN: x - x. Otherwise n = 0x270368 __ieee754_rem_pio2f(x, y[2] on the stack) and by n & 3 the kernel
// 0x271810 cos(y0, y1) / 0x2722B8 sin(y0, y1, 1), negated where the quadrant needs it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0026c3a0 {
PS2X_DECOMP(0x26C3A0, Cosf26C3A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const float x = ctx->f[12];
    uint32_t bits;
    std::memcpy(&bits, &x, 4);
    const uint32_t ix = bits & 0x7FFFFFFFu;
    if (static_cast<int32_t>(ix) <= 0x3F490FD8)
    {
        setReg(ctx, 2, 0);
        setReg(ctx, 3, 0x7FFFFFFF);
        ctx->f[13] = 0.0f;
        call(rdram, ctx, runtime, 0x271810u, {ix});
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (static_cast<int32_t>(ix) > 0x7F7FFFFF)
    {
        setReg(ctx, 2, 1);
        setReg(ctx, 3, 0x7FFFFFFF);
        ctx->f[0] = sub_s(x, x);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t y = stackFrame.at(0);
    const uint32_t quadrant = call(rdram, ctx, runtime, 0x270368u, {y}) & 3u;
    setReg(ctx, 3, quadrant);
    setReg(ctx, 2, quadrant < 2 ? 1 : 2);
    ctx->f[12] = g.ldf(y);
    ctx->f[13] = g.ldf(y + 4u);
    switch (quadrant)
    {
    case 0: call(rdram, ctx, runtime, 0x271810u, {}); break;
    case 1: call(rdram, ctx, runtime, 0x2722B8u, {1u}); ctx->f[0] = neg_s(ctx->f[0]); break;
    case 2: call(rdram, ctx, runtime, 0x271810u, {}); ctx->f[0] = neg_s(ctx->f[0]); break;
    default: call(rdram, ctx, runtime, 0x2722B8u, {1u}); break;
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0026c3a0

// ===== 0x26C488 Fabsf26C488 (was 0026c488_Fabsf26C488.cpp) =====
// 0x26C488 Fabsf26C488(x) (C library fabsf): x with its sign bit cleared, done on the bits (v0 keeps the mask
// 0x7FFFFFFF, v1 the result bits, as the game leaves them).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0026c488 {
PS2X_DECOMP(0x26C488, Fabsf26C488, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    uint32_t bits;
    std::memcpy(&bits, &ctx->f[12], 4);
    bits &= 0x7FFFFFFFu;
    std::memcpy(&ctx->f[0], &bits, 4);
    setReg(ctx, 3, bits);
    setReg(ctx, 2, 0x7FFFFFFF);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0026c488

// ===== 0x26C4A8 floorf (was 0026c4a8_floorf.cpp) =====
// 0x26C4A8 floorf(x) (newlib s_floorf.c, here with the EE's float add/compare): result in f0. 11 call sites.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0026c4a8 {
PS2X_DECOMP(0x26C4A8, floorf, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const float x = farg(ctx, 0);
    const float huge = fbits(0x7149F2CAu); // 1e30
    uint32_t ix = std::bit_cast<uint32_t>(x);
    const int32_t j0 = ((static_cast<int32_t>(ix) >> 23) & 0xFF) - 0x7F;
    if (j0 < 23)
    {
        if (j0 < 0)
        {
            if (lt_s(0.0f, add_s(x, huge)))
            {
                if (static_cast<int32_t>(ix) >= 0)
                    ix = 0;
                else if ((ix & 0x7FFFFFFFu) != 0)
                    ix = 0xBF800000u;
            }
        }
        else
        {
            const uint32_t i = 0x007FFFFFu >> j0;
            if ((ix & i) == 0)
            {
                ctx->f[0] = x;
                return retVoid(ctx);
            }
            if (lt_s(0.0f, add_s(x, huge)))
            {
                if (static_cast<int32_t>(ix) < 0)
                    ix += 0x00800000u >> j0;
                ix &= ~i;
            }
        }
        ctx->f[12] = fbits(ix);
        ctx->f[0] = fbits(ix);
        return retVoid(ctx);
    }
    ctx->f[0] = j0 == 0x80 ? add_s(x, x) : x; // inf or NaN : integral
    retVoid(ctx);
}
} // namespace fn_0026c4a8

// ===== 0x26C590 Sinf26C590 (was 0026c590_Sinf26C590.cpp) =====
// 0x26C590 Sinf26C590(x) (C library sinf): |x| <= pi/4 (bits 0x3F490FD8): __kernel_sinf 0x2722B8(x, 0, 0).
// Inf / NaN: x - x. Otherwise n = 0x270368 __ieee754_rem_pio2f(x, y[2] on the stack) and by n & 3 the kernel
// 0x271810 cos(y0, y1) / 0x2722B8 sin(y0, y1, 1), negated where the quadrant needs it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0026c590 {
PS2X_DECOMP(0x26C590, Sinf26C590, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const float x = ctx->f[12];
    uint32_t bits;
    std::memcpy(&bits, &x, 4);
    const uint32_t ix = bits & 0x7FFFFFFFu;
    if (static_cast<int32_t>(ix) <= 0x3F490FD8)
    {
        setReg(ctx, 2, 0);
        setReg(ctx, 3, 0x7FFFFFFF);
        ctx->f[13] = 0.0f;
        call(rdram, ctx, runtime, 0x2722B8u, {0u});
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (static_cast<int32_t>(ix) > 0x7F7FFFFF)
    {
        setReg(ctx, 2, 1);
        setReg(ctx, 3, 0x7FFFFFFF);
        ctx->f[0] = sub_s(x, x);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t y = stackFrame.at(0);
    const uint32_t quadrant = call(rdram, ctx, runtime, 0x270368u, {y}) & 3u;
    setReg(ctx, 3, quadrant);
    setReg(ctx, 2, quadrant < 2 ? 1 : 2);
    ctx->f[12] = g.ldf(y);
    ctx->f[13] = g.ldf(y + 4u);
    switch (quadrant)
    {
    case 0: call(rdram, ctx, runtime, 0x2722B8u, {1u}); break;
    case 1: call(rdram, ctx, runtime, 0x271810u, {}); break;
    case 2: call(rdram, ctx, runtime, 0x2722B8u, {1u}); ctx->f[0] = neg_s(ctx->f[0]); break;
    default: call(rdram, ctx, runtime, 0x271810u, {}); ctx->f[0] = neg_s(ctx->f[0]); break;
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0026c590

// ===== 0x26C680 TanF (was 0026c680_TanF.cpp) =====
// 0x26C680 TanF(x) (C library tanf, f12 -> f0): |x| <= pi/4 goes straight to the kernel 0x2723C0(x, 0, 1); Inf or
// NaN returns x - x; otherwise reduces x with 0x270368 (rem_pio2f, two floats on the stack) and calls the kernel
// with them and 1 - 2 * (n & 1).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include <cstring>
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0026c680 {
PS2X_DECOMP(0x26C680, TanF, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const float x = ctx->f[12];
    uint32_t bits;
    std::memcpy(&bits, &x, 4);
    const int32_t ix = static_cast<int32_t>(bits & 0x7FFFFFFFu);
    setReg(ctx, 3, 0x7FFFFFFF);
    if (ix <= 0x3F490FDA)
    {
        setReg(ctx, 2, 0);
        ctx->f[13] = 0.0f;
        call(rdram, ctx, runtime, 0x2723C0u, {1});
    }
    else if (ix > 0x7F7FFFFF)
    {
        setReg(ctx, 2, 1);
        setReg(ctx, 4, static_cast<uint32_t>(ix));
        ctx->f[0] = sub_s(x, x);
    }
    else
    {
        const uint32_t y = stackFrame.at(0);
        const uint32_t n = call(rdram, ctx, runtime, 0x270368u, {y});
        setReg(ctx, 2, (n & 1) << 1);
        ctx->f[12] = g.ldf(y);
        ctx->f[13] = g.ldf(y + 4);
        call(rdram, ctx, runtime, 0x2723C0u, {1 - ((n & 1) << 1)});
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0026c680

// ===== 0x26C708 Log26C708 (was 0026c708_Log26C708.cpp) =====
// 0x26C708 Log26C708(x) (C library log wrapper, newlib's w_log.c; doubles in 64-bit registers, soft float):
// z = 0x26D5E0 __ieee754_log(x). With _LIB_VERSION (0x6ACB58) _IEEE_ (-1), x NaN (0x272890 isnan) or x > 0
// (0x1F7BF0 compare with 0) z is the result. Else an exception {name "log" (0x6ABB20), arg1 = arg2 = x, err 0,
// retval -HUGE (0x6ABB28) for _SVID_ (0), else 0 - HUGE_VAL (0x1F7660 with the infinity at 0x6ACB50)}: x == 0
// is SING (2: errno = ERANGE (34) under _POSIX_), x < 0 DOMAIN (1: errno = EDOM (33) under _POSIX_); otherwise
// EDOM when 0x2728C8 matherr gives 0. A non-zero err goes to errno (0x312268); the result is retval.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0026c708 {
PS2X_DECOMP(0x26C708, Log26C708, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 19));
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 18));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x80), reg64(ctx, 31));
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 20));
    constexpr uint32_t kLibVersion = 0x6ACB58u, kName = 0x6ABB20u, kMinusHuge = 0x6ABB28u, kHugeVal = 0x6ACB50u;
    constexpr int32_t kIeee = -1, kSvid = 0, kPosix = 2;
    constexpr uint32_t kDomain = 1, kSing = 2, kEdom = 33, kErange = 34;
    const uint64_t x = reg64(ctx, 4);
    auto finish = [&](uint64_t result)
    {
        setReg64(ctx, 2, result);
        static const uint32_t kAt[5] = {0x30, 0x40, 0x50, 0x60, 0x70};
        for (int i = 0; i < 5; ++i)
            setReg64(ctx, 16 + i, ld<uint64_t>(rdram, frame.at(kAt[i])));
        ctx->pc = reg(ctx, 31);
    };
    // a double argument in a register pair's 64-bit register
    auto callD = [&](uint32_t fn, uint64_t a0, uint64_t a1, bool twoArgs)
    {
        setReg64(ctx, 4, a0);
        if (twoArgs)
            setReg64(ctx, 5, a1);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };

    const uint64_t z = callD(0x26D5E0u, x, 0, false);
    const int32_t version = static_cast<int32_t>(g.ld32(kLibVersion));
    if (version == kIeee)
        return finish(z);
    if (callD(0x272890u, x, 0, false) != 0)
        return finish(z);
    if (static_cast<int32_t>(callD(0x1F7BF0u, x, 0, true)) > 0)
        return finish(z);

    // struct exception on the stack: type, name, arg1, arg2, retval (doubles at +8 / +0x10 / +0x18), err
    const uint32_t exc = frame.at(0);
    g.st32(exc + 0x20u, 0);
    st<uint64_t>(rdram, exc + 8u, x);
    g.st32(exc + 4u, kName);
    st<uint64_t>(rdram, exc + 0x10u, x);
    if (version == kSvid)
        st<uint64_t>(rdram, exc + 0x18u, ld<uint64_t>(rdram, kMinusHuge));
    else
        st<uint64_t>(rdram, exc + 0x18u, callD(0x1F7660u, 0, ld<uint64_t>(rdram, kHugeVal), true));
    if (callD(0x1F7BF0u, x, 0, true) == 0)
    {
        g.st32(exc, kSing);
        if (static_cast<int32_t>(g.ld32(kLibVersion)) == kPosix)
            g.st32(call(rdram, ctx, runtime, 0x312268u, {}), kErange);
        else if (call(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0)
            g.st32(call(rdram, ctx, runtime, 0x312268u, {}), kEdom);
    }
    else
    {
        g.st32(exc, kDomain);
        if (static_cast<int32_t>(g.ld32(kLibVersion)) == kPosix || call(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0)
            g.st32(call(rdram, ctx, runtime, 0x312268u, {}), kEdom);
    }
    if (g.ld32(exc + 0x20u) != 0)
        g.st32(call(rdram, ctx, runtime, 0x312268u, {}), g.ld32(exc + 0x20u));
    finish(ld<uint64_t>(rdram, exc + 0x18u));
}
} // namespace fn_0026c708

// ===== 0x26C850 Pow26C850 (was 0026c850_Pow26C850.cpp) =====
// 0x26C850 Pow26C850(x, y) (C library pow wrapper, newlib's w_pow.c; doubles in 64-bit registers, soft float):
// z = 0x26DAD0 __ieee754_pow(x, y), given back for _LIB_VERSION (0x6ACB58) _IEEE_ (-1), y NaN (0x272890 isnan) and
// every case not below. A struct exception on the stack {type, name "pow" (0x6ABB30), arg1 = x, arg2 = y,
// retval, err 0} is raised for: pow(NaN, 0) (DOMAIN, retval x, 1.0 under _POSIX_), pow(0, 0) (DOMAIN, 1.0 unless
// _SVID_), 0 to a finite negative power (DOMAIN, 0 for _SVID_ else -HUGE_VAL), a NaN result from finite x, y
// (DOMAIN, 0 or the NaN at 0x6ABB38), an infinite one (OVERFLOW: +-HUGE (0x6ABB40 / 0x6ABB48) for _SVID_ else
// +-HUGE_VAL (0x6ACB50), negative when x < 0 and y / 2 is not whole (0x2728F0 rint)) and a 0 one (UNDERFLOW, 0).
// errno (0x312268) gets EDOM (33) / ERANGE (34) under _POSIX_ or when 0x2728C8 matherr gives 0 (pow(NaN, 0) and
// pow(0, 0) only take the matherr route); a non-zero err goes to errno; the result is retval. 0x272698 is finite,
// 0x1F7BF0 the double compare, 0x1F76C8 / 0x1F7660 multiply / subtract.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0026c850 {
PS2X_DECOMP(0x26C850, Pow26C850, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    static const uint32_t kAt[6] = {0x30, 0x40, 0x50, 0x60, 0x70, 0x80}; // s0-s5
    for (int i = 0; i < 6; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, 16 + i));
    st<uint64_t>(rdram, frame.at(0x90), reg64(ctx, 31));
    constexpr uint32_t kLibVersion = 0x6ACB58u, kName = 0x6ABB30u, kHugeVal = 0x6ACB50u;
    constexpr int32_t kIeee = -1, kSvid = 0, kPosix = 2;
    constexpr uint32_t kDomain = 1, kOverflow = 3, kUnderflow = 4, kEdom = 33, kErange = 34;
    constexpr uint64_t kOne = 0x3FF0000000000000ull, kHalf = 0x3FE0000000000000ull;
    const uint64_t x = reg64(ctx, 4), y = reg64(ctx, 5);
    auto finish = [&](uint64_t result)
    {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 6; ++i)
            setReg64(ctx, 16 + i, ld<uint64_t>(rdram, frame.at(kAt[i])));
        ctx->pc = reg(ctx, 31);
    };
    auto dcall = [&](uint32_t fn, uint64_t a, uint64_t b)
    {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    auto test = [&](uint32_t fn, uint64_t a) // isnan / finite / rint: one double
    {
        setReg64(ctx, 4, a);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    auto cmp = [&](uint64_t a, uint64_t b) { return static_cast<int32_t>(dcall(0x1F7BF0u, a, b)); };
    const uint32_t exc = frame.at(0); // type, name, arg1, arg2, retval (doubles at +8 / +0x10 / +0x18), err (+0x20)
    auto raise = [&](uint32_t type)
    {
        g.st32(exc, type);
        g.st32(exc + 4u, kName);
        st<uint64_t>(rdram, exc + 8u, x);
        st<uint64_t>(rdram, exc + 0x10u, y);
        g.st32(exc + 0x20u, 0);
    };
    auto retval = [&](uint64_t v) { st<uint64_t>(rdram, exc + 0x18u, v); };
    auto setErrno = [&](uint32_t value) { g.st32(call(rdram, ctx, runtime, 0x312268u, {}), value); };
    auto matherrFailed = [&]() { return call(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0; };
    auto posixNow = [&]() { return static_cast<int32_t>(g.ld32(kLibVersion)) == kPosix; };
    auto end = [&]()
    {
        if (g.ld32(exc + 0x20u) != 0)
            setErrno(g.ld32(exc + 0x20u));
        finish(ld<uint64_t>(rdram, exc + 0x18u));
    };

    const uint64_t z = dcall(0x26DAD0u, x, y);
    const int32_t version = static_cast<int32_t>(g.ld32(kLibVersion));
    if (version == kIeee || test(0x272890u, y) != 0)
        return finish(z);
    if (test(0x272890u, x) != 0) // pow(NaN, y)
    {
        if (cmp(y, 0) != 0)
            return finish(z);
        raise(kDomain);
        retval(x);
        if (version == kPosix)
            retval(kOne);
        else if (matherrFailed())
            setErrno(kEdom);
        return end();
    }
    if (cmp(x, 0) == 0)
    {
        if (cmp(y, 0) == 0) // pow(0, 0)
        {
            raise(kDomain);
            retval(0);
            if (version != kSvid)
                retval(kOne);
            else if (matherrFailed())
                setErrno(kEdom);
            return end();
        }
        if (test(0x272698u, y) == 0 || cmp(y, 0) >= 0)
            return finish(z);
        raise(kDomain); // 0 to a negative power
        retval(version == kSvid ? 0ull : dcall(0x1F7660u, 0, ld<uint64_t>(rdram, kHugeVal)));
        if (posixNow() || matherrFailed())
            setErrno(kEdom);
        return end();
    }

    if (test(0x272698u, z) == 0 && test(0x272698u, x) != 0 && test(0x272698u, y) != 0)
    {
        if (test(0x272890u, z) != 0) // a negative to a non-whole power
        {
            raise(kDomain);
            retval(version == kSvid ? 0ull : ld<uint64_t>(rdram, 0x6ABB38u));
            if (posixNow() || matherrFailed())
                setErrno(kEdom);
            return end();
        }
        raise(kOverflow);
        const uint64_t huge = version == kSvid ? ld<uint64_t>(rdram, 0x6ABB40u) : ld<uint64_t>(rdram, kHugeVal);
        retval(huge);
        const uint64_t half = dcall(0x1F76C8u, y, kHalf); // y *= 0.5
        if (cmp(x, 0) < 0 && cmp(test(0x2728F0u, half), half) != 0)
            retval(version == kSvid ? ld<uint64_t>(rdram, 0x6ABB48u) : dcall(0x1F7660u, 0, huge));
        if (posixNow() || matherrFailed())
            setErrno(kErange);
        return end();
    }

    if (cmp(z, 0) != 0 || test(0x272698u, x) == 0 || test(0x272698u, y) == 0)
        return finish(z);
    raise(kUnderflow);
    retval(0);
    if (posixNow() || matherrFailed())
        setErrno(kErange);
    end();
}
} // namespace fn_0026c850

// ===== 0x26CC80 Acosf26CC80 (was 0026cc80_Acosf26CC80.cpp) =====
// 0x26CC80 Acosf26CC80(x) (C library acosf, the SVID / X/Open error wrapper): r = 0x26F020 __ieee754_acosf(x). Unless
// _LIB_VERSION (0x6ACB58) is -1 (IEEE), x is not NaN (0x272CD0 isnanf) and |x| > 1 (0x26C488 fabsf): fills a
// struct exception on the stack {type 1 = DOMAIN, name 0x6ABB50 "acosf", arg1 = arg2 = (double)x (0x1F8150),
// retval 0.0, err 0}; for _LIB_VERSION 2 (POSIX), or when 0x2728C8 matherr(&exc) returns 0, errno (0x312268
// __errno) = 33 (EDOM); a non-zero exc.err is then stored to errno too. Returns (float)exc.retval (0x1F7E60).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0026cc80 {
PS2X_DECOMP(0x26CC80, Acosf26CC80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    g.st64(stackFrame.at(0x30), reg64(ctx, 16)); // the game's save of s0 (inside the exception's 64 bytes)
    const float x = ctx->f[12];
    call(rdram, ctx, runtime, 0x26F020u, {});
    const float r = ctx->f[0];
    const uint32_t version = g.ld32(0x6ACB58u);
    setReg(ctx, 2, 0x6B0000);
    setReg64(ctx, 3, ~0ull);
    if (version == 0xFFFFFFFFu)
    {
        ctx->f[0] = r;
        return retVoid(ctx);
    }
    ctx->f[12] = x;
    if (call(rdram, ctx, runtime, 0x272CD0u, {}) != 0)
    {
        ctx->f[0] = r;
        return retVoid(ctx);
    }
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x26C488u, {});
    ctx->f[1] = fbits(0x3F800000u);
    setReg(ctx, 2, 0x6B0000);
    if (!lt_s(1.0f, ctx->f[0]))
    {
        ctx->f[0] = r;
        return retVoid(ctx);
    }
    const uint32_t exc = stackFrame.at(0);
    g.st32(exc, 1);
    g.st32(exc + 4u, 0x6ABB50u);
    g.st32(exc + 0x20u, 0);
    setReg(ctx, 3, 1);
    setReg(ctx, 2, 0x6ABB50);
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x1F8150u, {});
    const uint64_t dx = reg64(ctx, 2);
    g.st64(exc + 8u, dx);
    g.st64(exc + 0x18u, 0);
    g.st64(exc + 0x10u, dx);
    setReg(ctx, 3, 2);
    bool edom = version == 2;
    if (!edom)
        edom = call(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0;
    if (edom)
    {
        const uint32_t errnoAt = call(rdram, ctx, runtime, 0x312268u, {});
        setReg(ctx, 3, 0x21);
        g.st32(errnoAt, 0x21);
    }
    if (g.ld32(exc + 0x20u) != 0)
    {
        const uint32_t errnoAt = call(rdram, ctx, runtime, 0x312268u, {});
        const uint32_t err = g.ld32(exc + 0x20u);
        setReg(ctx, 3, err);
        g.st32(errnoAt, err);
    }
    setReg64(ctx, 4, g.ld64(exc + 0x18u));
    call(rdram, ctx, runtime, 0x1F7E60u, {});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0026cc80

// ===== 0x26CD80 Asinf26CD80 (was 0026cd80_Asinf26CD80.cpp) =====
// 0x26CD80 Asinf26CD80(x) (C library asinf, the SVID / X/Open error wrapper): r = 0x26F450 __ieee754_asinf(x). Unless
// _LIB_VERSION (0x6ACB58) is -1 (IEEE), x is not NaN (0x272CD0 isnanf) and |x| > 1 (0x26C488 fabsf): fills a
// struct exception on the stack {type 1 = DOMAIN, name 0x6ABB58 "asinf", arg1 = arg2 = (double)x (0x1F8150),
// retval 0.0, err 0}; for _LIB_VERSION 2 (POSIX), or when 0x2728C8 matherr(&exc) returns 0, errno (0x312268
// __errno) = 33 (EDOM); a non-zero exc.err is then stored to errno too. Returns (float)exc.retval (0x1F7E60).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0026cd80 {
PS2X_DECOMP(0x26CD80, Asinf26CD80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    g.st64(stackFrame.at(0x30), reg64(ctx, 16)); // the game's save of s0 (inside the exception's 64 bytes)
    const float x = ctx->f[12];
    call(rdram, ctx, runtime, 0x26F450u, {});
    const float r = ctx->f[0];
    const uint32_t version = g.ld32(0x6ACB58u);
    setReg(ctx, 2, 0x6B0000);
    setReg64(ctx, 3, ~0ull);
    if (version == 0xFFFFFFFFu)
    {
        ctx->f[0] = r;
        return retVoid(ctx);
    }
    ctx->f[12] = x;
    if (call(rdram, ctx, runtime, 0x272CD0u, {}) != 0)
    {
        ctx->f[0] = r;
        return retVoid(ctx);
    }
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x26C488u, {});
    ctx->f[1] = fbits(0x3F800000u);
    setReg(ctx, 2, 0x6B0000);
    if (!lt_s(1.0f, ctx->f[0]))
    {
        ctx->f[0] = r;
        return retVoid(ctx);
    }
    const uint32_t exc = stackFrame.at(0);
    g.st32(exc, 1);
    g.st32(exc + 4u, 0x6ABB58u);
    g.st32(exc + 0x20u, 0);
    setReg(ctx, 3, 1);
    setReg(ctx, 2, 0x6ABB58);
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x1F8150u, {});
    const uint64_t dx = reg64(ctx, 2);
    g.st64(exc + 8u, dx);
    g.st64(exc + 0x18u, 0);
    g.st64(exc + 0x10u, dx);
    setReg(ctx, 3, 2);
    bool edom = version == 2;
    if (!edom)
        edom = call(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0;
    if (edom)
    {
        const uint32_t errnoAt = call(rdram, ctx, runtime, 0x312268u, {});
        setReg(ctx, 3, 0x21);
        g.st32(errnoAt, 0x21);
    }
    if (g.ld32(exc + 0x20u) != 0)
    {
        const uint32_t errnoAt = call(rdram, ctx, runtime, 0x312268u, {});
        const uint32_t err = g.ld32(exc + 0x20u);
        setReg(ctx, 3, err);
        g.st32(errnoAt, err);
    }
    setReg64(ctx, 4, g.ld64(exc + 0x18u));
    call(rdram, ctx, runtime, 0x1F7E60u, {});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0026cd80

// ===== 0x26CE80 Atan2f26CE80 (was 0026ce80_Atan2f26CE80.cpp) =====
// 0x26CE80 Atan2f26CE80(y, x) (C library atan2f wrapper, newlib's wf_atan2.c): z = 0x26F7F0 __ieee754_atan2f(y, x).
// With _LIB_VERSION (0x6ACB58) _IEEE_ (-1), x or y NaN (0x272CD0 isnanf), or x / y not both 0, z is the result.
// Else a DOMAIN exception {type 1, name "atan2f" (0x6ABB60), arg1 = y, arg2 = x as doubles (0x1F8150), retval 0,
// err 0} is raised: errno = EDOM (33, through 0x312268) under _POSIX_ (2) or when 0x2728C8 matherr gives 0; a
// non-zero err goes to errno; the result is retval as a float (0x1F7E60).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0026ce80 {
PS2X_DECOMP(0x26CE80, Atan2f26CE80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    g.stf(frame.at(0x58), ctx->f[21]);
    g.stf(frame.at(0x50), ctx->f[20]);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 16));
    g.stf(frame.at(0x60), ctx->f[22]);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    constexpr uint32_t kLibVersion = 0x6ACB58u, kName = 0x6ABB60u;
    constexpr int32_t kIeee = -1, kPosix = 2;
    constexpr uint32_t kEdom = 33;
    const float y = ctx->f[12], x = ctx->f[13];
    auto finish = [&](float result)
    {
        ctx->f[0] = result;
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0x30)));
        ctx->pc = reg(ctx, 31);
    };

    call(rdram, ctx, runtime, 0x26F7F0u, {});
    const float z = ctx->f[0];
    const int32_t version = static_cast<int32_t>(g.ld32(kLibVersion));
    setReg(ctx, 2, 0x6B0000u);
    if (version == kIeee)
        return finish(z);
    ctx->f[12] = x;
    if (call(rdram, ctx, runtime, 0x272CD0u, {}) != 0)
        return finish(z);
    ctx->f[12] = y;
    if (call(rdram, ctx, runtime, 0x272CD0u, {}) != 0)
        return finish(z);
    if (!eq_s(x, 0.0f) || !eq_s(y, 0.0f))
        return finish(z);

    // struct exception on the stack: type, name, arg1, arg2, retval (doubles at +8 / +0x10 / +0x18), err
    const uint32_t exc = frame.at(0);
    ctx->f[12] = y;
    call(rdram, ctx, runtime, 0x1F8150u, {});
    st<uint64_t>(rdram, exc + 8u, reg64(ctx, 2));
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x1F8150u, {});
    st<uint64_t>(rdram, exc + 0x10u, reg64(ctx, 2));
    st<uint64_t>(rdram, exc + 0x18u, 0);
    g.st32(exc, 1);
    g.st32(exc + 4u, kName);
    g.st32(exc + 0x20u, 0);
    if (version == kPosix || call(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0)
        g.st32(call(rdram, ctx, runtime, 0x312268u, {}), kEdom);
    if (g.ld32(exc + 0x20u) != 0)
        g.st32(call(rdram, ctx, runtime, 0x312268u, {}), g.ld32(exc + 0x20u));
    setReg64(ctx, 4, ld<uint64_t>(rdram, exc + 0x18u));
    call(rdram, ctx, runtime, 0x1F7E60u, {});
    finish(ctx->f[0]);
}
} // namespace fn_0026ce80

// ===== 0x26CFB0 Powf26CFB0 (was 0026cfb0_Powf26CFB0.cpp) =====
// 0x26CFB0 Powf26CFB0(x, y) (C library powf wrapper, newlib's wf_pow.c): z = 0x26FAD8 __ieee754_powf(x, y), given
// back for _LIB_VERSION (0x6ACB58) _IEEE_ (-1), y NaN (0x272CD0 isnanf) and every case not below. A struct
// exception on the stack {type, name "powf" (0x6ABB78), arg1 = x, arg2 = y as doubles (0x1F8150), retval, err 0}
// is raised for: powf(NaN, 0) (DOMAIN, retval x, 1.0 under _POSIX_), powf(0, 0) (DOMAIN, 1.0 unless _SVID_),
// 0 to a finite negative power (DOMAIN, 0 for _SVID_ else -HUGE_VAL), a NaN result from finite x, y (DOMAIN, 0 or
// the NaN at 0x6ABB80), an infinite one (OVERFLOW: +-HUGE (0x6ABB88 / 0x6ABB90) for _SVID_ else +-HUGE_VAL (0x6ACB50),
// negative when x < 0 and y / 2 (made in double) is not whole (0x2728F0 rint)) and a 0 one (UNDERFLOW, 0). errno
// (0x312268) gets EDOM (33) / ERANGE (34) under _POSIX_ or when 0x2728C8 matherr gives 0 (but powf(NaN, 0) and
// powf(0, 0) only take the matherr route); a non-zero err goes to errno; the result is retval as a float (0x1F7E60).
// 0x272CA8 is finitef. v0 is left as each path leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0026cfb0 {
PS2X_DECOMP(0x26CFB0, Powf26CFB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    g.stf(frame.at(0x98), ctx->f[23]);
    g.stf(frame.at(0x80), ctx->f[20]);
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 19));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 16));
    g.stf(frame.at(0x88), ctx->f[21]);
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 18));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 17));
    g.stf(frame.at(0x90), ctx->f[22]);
    constexpr uint32_t kLibVersion = 0x6ACB58u, kName = 0x6ABB78u, kHugeVal = 0x6ACB50u;
    constexpr int32_t kIeee = -1, kSvid = 0, kPosix = 2;
    constexpr uint32_t kDomain = 1, kOverflow = 3, kUnderflow = 4, kEdom = 33, kErange = 34;
    constexpr uint64_t kOne = 0x3FF0000000000000ull, kHalf = 0x3FE0000000000000ull;
    const float x = ctx->f[12], y = ctx->f[13];
    auto finish = [&](float result)
    {
        ctx->f[0] = result;
        static const uint32_t kAt[4] = {0x30, 0x40, 0x50, 0x60};
        for (int i = 0; i < 4; ++i)
            setReg64(ctx, 16 + i, ld<uint64_t>(rdram, frame.at(kAt[i])));
        ctx->pc = reg(ctx, 31);
    };
    auto fcall = [&](uint32_t fn, float a) // a float in f12; gives v0
    {
        ctx->f[12] = a;
        return call(rdram, ctx, runtime, fn, {});
    };
    auto toDouble = [&](float a)
    {
        fcall(0x1F8150u, a);
        return reg64(ctx, 2);
    };
    auto dcall = [&](uint32_t fn, uint64_t a, uint64_t b)
    {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    const uint32_t exc = frame.at(0); // type, name, arg1, arg2, retval (doubles at +8 / +0x10 / +0x18), err (+0x20)
    auto raise = [&](uint32_t type)
    {
        g.st32(exc, type);
        g.st32(exc + 4u, kName);
        g.st32(exc + 0x20u, 0);
        st<uint64_t>(rdram, exc + 8u, toDouble(x));
        st<uint64_t>(rdram, exc + 0x10u, toDouble(y));
    };
    auto setErrno = [&](uint32_t value) { g.st32(call(rdram, ctx, runtime, 0x312268u, {}), value); };
    auto matherrFailed = [&]() { return call(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0; };
    auto end = [&]()
    {
        if (g.ld32(exc + 0x20u) != 0)
            setErrno(g.ld32(exc + 0x20u));
        setReg64(ctx, 4, ld<uint64_t>(rdram, exc + 0x18u));
        call(rdram, ctx, runtime, 0x1F7E60u, {});
        finish(ctx->f[0]);
    };

    ctx->f[12] = x;
    ctx->f[13] = y;
    call(rdram, ctx, runtime, 0x26FAD8u, {});
    const float z = ctx->f[0];
    const int32_t version = static_cast<int32_t>(g.ld32(kLibVersion));
    if (version == kIeee)
    {
        setReg(ctx, 2, static_cast<uint32_t>(kIeee));
        return finish(z);
    }
    if (fcall(0x272CD0u, y) != 0)
        return finish(z);

    if (fcall(0x272CD0u, x) != 0) // powf(NaN, y)
    {
        if (!eq_s(y, 0.0f))
        {
            setReg(ctx, 2, 0x6B0000u);
            return finish(z);
        }
        raise(kDomain);
        st<uint64_t>(rdram, exc + 0x18u, toDouble(x));
        if (version == kPosix)
            st<uint64_t>(rdram, exc + 0x18u, kOne);
        else if (matherrFailed())
            setErrno(kEdom);
        return end();
    }

    if (eq_s(x, 0.0f))
    {
        if (eq_s(y, 0.0f)) // powf(0, 0)
        {
            raise(kDomain);
            st<uint64_t>(rdram, exc + 0x18u, 0);
            if (version != kSvid)
                st<uint64_t>(rdram, exc + 0x18u, kOne);
            else if (matherrFailed())
                setErrno(kEdom);
            return end();
        }
        if (fcall(0x272CA8u, y) == 0)
            return finish(z);
        if (!lt_s(y, 0.0f))
        {
            setReg(ctx, 2, 0x6B0000u);
            return finish(z);
        }
        raise(kDomain); // 0 to a negative power
        st<uint64_t>(rdram, exc + 0x18u, version == kSvid ? 0ull : dcall(0x1F7660u, 0, ld<uint64_t>(rdram, kHugeVal)));
        if (static_cast<int32_t>(g.ld32(kLibVersion)) == kPosix || matherrFailed())
            setErrno(kEdom);
        return end();
    }

    uint32_t last = fcall(0x272CA8u, z);
    if (last == 0 && (last = fcall(0x272CA8u, x)) != 0 && (last = fcall(0x272CA8u, y)) != 0)
    {
        if (fcall(0x272CD0u, z) != 0) // a negative to a non-whole power
        {
            raise(kDomain);
            st<uint64_t>(rdram, exc + 0x18u, version == kSvid ? 0ull : ld<uint64_t>(rdram, 0x6ABB80u));
            if (static_cast<int32_t>(g.ld32(kLibVersion)) == kPosix || matherrFailed())
                setErrno(kEdom);
            return end();
        }
        raise(kOverflow);
        const uint64_t huge = version == kSvid ? ld<uint64_t>(rdram, 0x6ABB88u) : ld<uint64_t>(rdram, kHugeVal);
        st<uint64_t>(rdram, exc + 0x18u, huge);
        // y *= 0.5 (in double), then rint(y) != y for x < 0 makes it negative
        setReg64(ctx, 4, dcall(0x1F76C8u, toDouble(y), kHalf));
        call(rdram, ctx, runtime, 0x1F7E60u, {});
        const float half = ctx->f[0];
        if (static_cast<int32_t>(dcall(0x1F7BF0u, toDouble(x), 0)) < 0)
        {
            setReg64(ctx, 4, toDouble(half));
            call(rdram, ctx, runtime, 0x2728F0u, {});
            const uint64_t whole = reg64(ctx, 2);
            if (dcall(0x1F7BF0u, whole, toDouble(half)) != 0)
                st<uint64_t>(rdram, exc + 0x18u, version == kSvid ? ld<uint64_t>(rdram, 0x6ABB90u) : dcall(0x1F7660u, 0, huge));
        }
        if (static_cast<int32_t>(g.ld32(kLibVersion)) == kPosix || matherrFailed())
            setErrno(kErange);
        return end();
    }

    setReg(ctx, 2, last);
    if (!eq_s(z, 0.0f))
        return finish(z);
    if (fcall(0x272CA8u, x) == 0)
        return finish(z);
    const bool yFinite = fcall(0x272CA8u, y) != 0;
    setReg(ctx, 2, 0x6B0000u);
    if (!yFinite)
        return finish(z);
    raise(kUnderflow);
    st<uint64_t>(rdram, exc + 0x18u, 0);
    if (static_cast<int32_t>(g.ld32(kLibVersion)) == kPosix || matherrFailed())
        setErrno(kErange);
    end();
}
} // namespace fn_0026cfb0

// ===== 0x26D4B8 Sqrtf26D4B8 (was 0026d4b8_Sqrtf26D4B8.cpp) =====
// 0x26D4B8 Sqrtf26D4B8(x) (C library sqrtf wrapper, newlib's wf_sqrt.c): z = 0x270748 __ieee754_sqrtf(x).
// With _LIB_VERSION (0x6ACB58) _IEEE_ (-1), x NaN (0x272CD0 isnanf) or x not below 0, z is the result. Else a
// DOMAIN exception {type 1, name "sqrtf" (0x6ABB98), arg1 = arg2 = x as a double (0x1F8150), retval 0 for
// _SVID_ (0) or the NaN at 0x6ABBA0, err 0} is raised: errno = EDOM (33, through 0x312268) under _POSIX_ (2) or
// when 0x2728C8 matherr gives 0; a non-zero err goes to errno; the result is retval as a float (0x1F7E60).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0026d4b8 {
PS2X_DECOMP(0x26D4B8, Sqrtf26D4B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    g.stf(frame.at(0x60), ctx->f[20]);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 16));
    g.stf(frame.at(0x68), ctx->f[21]);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    constexpr uint32_t kLibVersion = 0x6ACB58u, kName = 0x6ABB98u, kNaN = 0x6ABBA0u;
    constexpr int32_t kIeee = -1, kSvid = 0, kPosix = 2;
    constexpr uint32_t kEdom = 33;
    const float x = ctx->f[12];
    auto finish = [&](float result)
    {
        ctx->f[0] = result;
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0x30)));
        setReg64(ctx, 17, ld<uint64_t>(rdram, frame.at(0x40)));
        ctx->pc = reg(ctx, 31);
    };

    call(rdram, ctx, runtime, 0x270748u, {});
    const float z = ctx->f[0];
    const int32_t version = static_cast<int32_t>(g.ld32(kLibVersion));
    if (version == kIeee)
    {
        setReg(ctx, 2, static_cast<uint32_t>(kIeee));
        return finish(z);
    }
    ctx->f[12] = x;
    if (call(rdram, ctx, runtime, 0x272CD0u, {}) != 0)
        return finish(z);
    if (!lt_s(x, 0.0f))
    {
        setReg(ctx, 2, 0x6B0000u);
        return finish(z);
    }

    // struct exception on the stack: type, name, arg1, arg2, retval (doubles at +8 / +0x10 / +0x18), err
    const uint32_t exc = frame.at(0);
    g.st32(exc, 1);
    g.st32(exc + 4u, kName);
    ctx->f[12] = x;
    g.st32(exc + 0x20u, 0);
    call(rdram, ctx, runtime, 0x1F8150u, {});
    const uint64_t asDouble = reg64(ctx, 2);
    st<uint64_t>(rdram, exc + 8u, asDouble);
    st<uint64_t>(rdram, exc + 0x10u, asDouble);
    st<uint64_t>(rdram, exc + 0x18u, version == kSvid ? 0ull : ld<uint64_t>(rdram, kNaN));
    if (static_cast<int32_t>(g.ld32(kLibVersion)) == kPosix || call(rdram, ctx, runtime, 0x2728C8u, {exc}) == 0)
        g.st32(call(rdram, ctx, runtime, 0x312268u, {}), kEdom);
    if (g.ld32(exc + 0x20u) != 0)
        g.st32(call(rdram, ctx, runtime, 0x312268u, {}), g.ld32(exc + 0x20u));
    setReg64(ctx, 4, ld<uint64_t>(rdram, exc + 0x18u));
    call(rdram, ctx, runtime, 0x1F7E60u, {});
    finish(ctx->f[0]);
}
} // namespace fn_0026d4b8

// ===== 0x26D5E0 LogCore26D5E0 (was 0026d5e0_LogCore26D5E0.cpp) =====
// 0x26D5E0 LogCore26D5E0(x) (C library __ieee754_log, fdlibm's e_log.c; the double in a0, every operation through
// the soft-float helpers 0x1F76C8 multiply, 0x1F7608 add, 0x1F7660 subtract, 0x1F7970 divide, 0x1F7BF0 compare,
// 0x1F7C40 int to double): +-0 gives -Inf (the constant at 0x6ABF90), a negative (x - x) / 0, Inf / NaN x + x;
// subnormals are scaled by 2^54. x = 2^k * (1 + f) with sqrt(2)/2 < 1 + f < sqrt(2); |f| < 2^-20 uses the short
// series, else s = f / (2 + f) and the Lg1..Lg7 polynomial (constants 0x6ABF98..0x6AC010), with k * ln2 in hi
// and lo parts. The operations are done in the game's order and grouping.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0026d5e0 {
PS2X_DECOMP(0x26D5E0, LogCore26D5E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0xA0);
    static const uint32_t kAt[9] = {0x00, 0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80}; // s0-s7, fp
    for (int i = 0; i < 8; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, 16 + i));
    st<uint64_t>(rdram, frame.at(0x80), reg64(ctx, 30));
    st<uint64_t>(rdram, frame.at(0x90), reg64(ctx, 31));
    auto finish = [&](uint64_t result)
    {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 8; ++i)
            setReg64(ctx, 16 + i, ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 30, ld<uint64_t>(rdram, frame.at(0x80)));
        ctx->pc = reg(ctx, 31);
    };
    auto op = [&](uint32_t fn, uint64_t a, uint64_t b)
    {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    auto mul = [&](uint64_t a, uint64_t b) { return op(0x1F76C8u, a, b); };
    auto add = [&](uint64_t a, uint64_t b) { return op(0x1F7608u, a, b); };
    auto sub = [&](uint64_t a, uint64_t b) { return op(0x1F7660u, a, b); };
    auto div = [&](uint64_t a, uint64_t b) { return op(0x1F7970u, a, b); };
    auto toDouble = [&](int32_t k)
    {
        setReg64(ctx, 4, static_cast<int64_t>(k));
        call(rdram, ctx, runtime, 0x1F7C40u, {});
        return reg64(ctx, 2);
    };
    auto c = [&](uint32_t at) { return ld<uint64_t>(rdram, at); };
    constexpr uint64_t kOne = 0x3FF0000000000000ull, kHalf = 0x3FE0000000000000ull, kTwo = 0x4000000000000000ull;
    constexpr uint64_t kTwo54 = 0x4350000000000000ull;
    constexpr uint32_t kMinusInf = 0x6ABF90u, kThird = 0x6ABFA8u;

    uint64_t x = reg64(ctx, 4);
    int32_t hx = static_cast<int32_t>(x >> 32);
    const uint32_t lx = static_cast<uint32_t>(x);
    int32_t k = 0;
    if (hx < 0x00100000)
    {
        if (((static_cast<uint32_t>(hx) & 0x7FFFFFFFu) | lx) == 0)
            return finish(c(kMinusInf)); // -two54 / zero
        if (hx < 0)
            return finish(div(sub(x, x), 0)); // (x - x) / zero
        k = -54;
        x = mul(x, kTwo54);
        hx = static_cast<int32_t>(x >> 32);
    }
    if (hx > 0x7FEFFFFF)
        return finish(add(x, x));
    k += (hx >> 20) - 1023;
    hx &= 0x000FFFFF;
    const int32_t i = (hx + 0x95F64) & 0x100000;
    x = (x & 0xFFFFFFFFull) | (static_cast<uint64_t>(static_cast<uint32_t>(hx | (i ^ 0x3FF00000))) << 32);
    k += i >> 20;
    const uint64_t f = sub(x, kOne);

    if ((0x000FFFFF & (2 + hx)) < 3) // |f| < 2^-20
    {
        if (static_cast<int32_t>(op(0x1F7BF0u, f, 0)) == 0)
        {
            if (k == 0)
                return finish(0);
            const uint64_t dk = toDouble(k);
            const uint64_t hi = mul(dk, c(0x6ABF98u));
            return finish(add(hi, mul(dk, c(0x6ABFA0u))));
        }
        const uint64_t ff = mul(f, f);
        const uint64_t R = mul(ff, sub(kHalf, mul(f, c(kThird))));
        if (k == 0)
            return finish(sub(f, R));
        const uint64_t dk = toDouble(k);
        const uint64_t hi = mul(dk, c(0x6ABFB0u));
        return finish(sub(hi, sub(sub(R, mul(dk, c(0x6ABFB8u))), f)));
    }

    const uint64_t s = div(f, add(f, kTwo));
    const uint64_t dk = toDouble(k);
    const uint64_t z = mul(s, s);
    int32_t ii = hx - 0x6147A;
    const uint64_t w = mul(z, z);
    const int32_t j = 0x6B851 - hx;
    // t1 = w * (Lg2 + w * (Lg4 + w * Lg6)), then R = z * (Lg1 + w * (Lg3 + w * (Lg5 + w * Lg7))) + t1
    const uint64_t t1 = mul(w, add(mul(w, add(mul(w, c(0x6ABFC0u)), c(0x6ABFC8u))), c(0x6ABFD0u)));
    ii |= j;
    const uint64_t odd = mul(w, add(mul(w, add(mul(w, c(0x6ABFD8u)), c(0x6ABFE0u))), c(0x6ABFE8u)));
    const uint64_t R = add(mul(z, add(odd, c(0x6ABFF0u))), t1);
    if (ii > 0)
    {
        const uint64_t hfsq = mul(mul(f, kHalf), f);
        if (k == 0)
            return finish(sub(f, sub(hfsq, mul(s, add(hfsq, R)))));
        const uint64_t hi = mul(dk, c(0x6ABFF8u));
        const uint64_t sr = mul(s, add(hfsq, R));
        return finish(sub(hi, sub(sub(hfsq, add(sr, mul(dk, c(0x6AC000u)))), f)));
    }
    if (k == 0)
        return finish(sub(f, mul(s, sub(f, R))));
    const uint64_t hi = mul(dk, c(0x6AC008u));
    const uint64_t sr = mul(s, sub(f, R));
    finish(sub(hi, sub(sub(sr, mul(dk, c(0x6AC010u))), f)));
}
} // namespace fn_0026d5e0

// ===== 0x26DAD0 Pow (was 0026dad0_Pow.cpp) =====
// 0x26DAD0 Pow(x, y): pow, the double-precision fdlibm __ieee754_pow, in software floating point (x in a0, y in
// a1, the result in v0; add / sub / mul / div 0x1F7608 / 0x1F7660 / 0x1F76C8 / 0x1F7970, compare 0x1F7BF0, int to
// double 0x1F7C40). Special cases first (y zero, NaNs, y = +-inf, +-1, 2, 0.5 -> sqrt 0x26ED18, x = 0 / inf / 1
// with |x| from fabs 0x272660, negative x with a non-integer y). Then log2(|x|) in extra precision: for
// |y| > 2^31 a short series in x - 1 (overflow / underflow return the constant at 0x6AC120 (huge * huge, folded
// by the compiler) or 0), else the table split (bp / dp_h / dp_l at 0x6AC018 / 0x6AC028 / 0x6AC038, subnormals
// scaled by 2^53). y * log2|x| is split into n + frac with overflow (s * huge * huge) and underflow
// (s * tiny * tiny) checks, 2^frac from the exp polynomial and the result scaled by 2^n (scalbn 0x272AF0 when
// the exponent underflows). s is -1 for a negative x to an odd integer power. The constants are read from
// 0x6AC120.. as the original does.
// 0xD0-byte frame: y +0, s +8, a temporary +0x10, yisint +0x18, n +0x1C, x's sign +0x20, s0 +0x30, s1..s7
// +0x40..+0xA0, fp +0xB0, ra +0xC0.
#include "ps2x_decomp.h"
namespace fn_0026dad0 {
PS2X_DECOMP(0x26DAD0, Pow, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto hi = [](uint64_t d) { return static_cast<int32_t>(d >> 32); };
    const auto lo = [](uint64_t d) { return static_cast<int32_t>(static_cast<uint32_t>(d)); };
    const auto withHi = [](uint64_t d, uint32_t h) { return (d & 0xFFFFFFFFull) | static_cast<uint64_t>(h) << 32; };
    constexpr uint64_t kHiMask = 0xFFFFFFFF00000000ull; // the low word cleared
    constexpr uint64_t one = 0x3FF0000000000000ull, two = 0x4000000000000000ull, half = 0x3FE0000000000000ull;
    constexpr uint64_t quarter = 0x3FD0000000000000ull, three = 0x4008000000000000ull, two53 = 0x4340000000000000ull;
    const uint64_t x = reg64(ctx, 4), y = reg64(ctx, 5);
    Frame f(ctx, 0xD0);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2]; // s0-s7, fp
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    g.st64(sp + 0x50u, s[4]);
    g.st64(sp, y);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0xC0u, ra);
    g.st64(sp + 0xB0u, fpSave[0]);
    for (int i = 7; i >= 3; --i)
        g.st64(sp + 0x30u + 0x10u * i, s[2 * i]); // s7..s3
    g.st64(sp + 0x40u, s[2]);
    g.st64(sp + 0x30u, s[0]);
    const auto fn = [&](uint32_t target, uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, target);
        return reg64(ctx, 2);
    };
    const auto add = [&](uint64_t a, uint64_t b) { return fn(0x1F7608u, a, b); };
    const auto sub = [&](uint64_t a, uint64_t b) { return fn(0x1F7660u, a, b); };
    const auto mul = [&](uint64_t a, uint64_t b) { return fn(0x1F76C8u, a, b); };
    const auto div = [&](uint64_t a, uint64_t b) { return fn(0x1F7970u, a, b); };
    const auto K = [&](uint32_t addr) { return g.ld64(addr); };
    const auto result = [&]() -> uint64_t {
        const int32_t hx = hi(x), lx = lo(x), hy = hi(y), ly = lo(y);
        const int32_t ix = hx & 0x7FFFFFFF, iy = hy & 0x7FFFFFFF;
        if ((iy | ly) == 0)
            return one;
        if (ix > 0x7FF00000 || (ix == 0x7FF00000 && lx != 0) || iy > 0x7FF00000 || (iy == 0x7FF00000 && ly != 0))
            return add(x, y); // NaN
        // yisint: 0 y not an integer, 1 odd, 2 even (only worked out for a negative x)
        int32_t yisint = 0;
        g.st32(sp + 0x18u, 0);
        if (hx < 0)
        {
            if (iy > 0x433FFFFF)
                g.st32(sp + 0x18u, yisint = 2);
            else if (iy > 0x3FEFFFFF)
            {
                const int32_t k = (iy >> 20) - 0x3FF;
                if (k > 20)
                {
                    const uint32_t shift = static_cast<uint32_t>(52 - k) & 31u;
                    const uint32_t j = static_cast<uint32_t>(ly) >> shift;
                    if ((j << shift) == static_cast<uint32_t>(ly))
                        g.st32(sp + 0x18u, yisint = 2 - static_cast<int32_t>(j & 1u));
                }
                else if (ly == 0)
                {
                    const uint32_t shift = static_cast<uint32_t>(20 - k) & 31u;
                    const int32_t j = iy >> shift;
                    if (static_cast<int32_t>(static_cast<uint32_t>(j) << shift) == iy)
                        g.st32(sp + 0x18u, yisint = 2 - (j & 1));
                }
            }
        }
        if (ly == 0) // special values of y
        {
            if (iy == 0x7FF00000) // +-inf
            {
                if (((ix - 0x3FF00000) | lx) == 0)
                    return sub(y, y); // (-1)^inf is NaN
                if (ix > 0x3FEFFFFF)
                    return hy < 0 ? 0 : y; // |x| > 1
                return hy < 0 ? sub(0, y) : 0;
            }
            if (iy == 0x3FF00000) // +-1
                return hy < 0 ? div(one, x) : x;
            if (hy == 0x40000000)
                return mul(x, x);
            if (hy == 0x3FE00000 && hx >= 0)
                return fn(0x26ED18u, x, y); // sqrt(x)
        }
        const uint64_t ax = fn(0x272660u, x, y); // fabs(x)
        // special values of x
        if (lx == 0 && (ix == 0x7FF00000 || ix == 0 || ix == 0x3FF00000))
        {
            uint64_t z = ax;
            if (hy < 0)
                z = div(one, z);
            if (hx >= 0)
                return z;
            if (((ix - 0x3FF00000) | yisint) == 0)
            {
                const uint64_t d = sub(z, z);
                return div(d, d); // (-1)^non-int is NaN
            }
            if (yisint == 1)
                return sub(0, z);
            return z;
        }
        const uint32_t sign = static_cast<uint32_t>(hx) >> 31;
        setReg64(ctx, 5, sx(static_cast<uint32_t>(yisint)));
        g.st32(sp + 0x20u, sign);
        if (((sign - 1u) | static_cast<uint32_t>(yisint)) == 0)
        {
            const uint64_t d = sub(x, x);
            return div(d, d); // negative x to a non-integer power
        }
        uint64_t t1, t2;
        if (iy > 0x41E00000) // |y| > 2^31
        {
            if (iy > 0x43F00000) // |y| > 2^64: overflow or underflow
            {
                if (ix <= 0x3FEFFFFF)
                    return hy < 0 ? K(0x6AC120u) : 0;
                return hy > 0 ? K(0x6AC120u) : 0;
            }
            if (ix <= 0x3FEFFFFE)
                return hy < 0 ? K(0x6AC120u) : 0;
            if (ix > 0x3FF00000)
                return hy > 0 ? K(0x6AC120u) : 0;
            // |1 - x| tiny: log(x) from a short series in t = x - 1
            const uint64_t t = sub(x, one);
            const uint64_t w = mul(t, t);
            const uint64_t u = mul(w, sub(half, mul(t, sub(K(0x6AC138u), mul(t, quarter)))));
            const uint64_t uh = mul(t, K(0x6AC140u)); // ivln2_h
            g.st64(sp + 0x10u, uh);
            const uint64_t ul = mul(t, K(0x6AC148u)); // ivln2_l
            const uint64_t v = sub(ul, mul(u, K(0x6AC150u))); // ivln2
            t1 = add(g.ld64(sp + 0x10u), v) & kHiMask;
            t2 = sub(v, sub(t1, g.ld64(sp + 0x10u)));
        }
        else
        {
            int32_t n = 0;
            g.st32(sp + 0x1Cu, 0);
            uint64_t a = ax;
            int32_t hiA = ix;
            if (ix <= 0xFFFFF) // subnormal x: scaled by 2^53
            {
                g.st32(sp + 0x1Cu, static_cast<uint32_t>(-53));
                a = mul(a, two53);
                hiA = hi(a);
            }
            n = static_cast<int32_t>(g.ld32(sp + 0x1Cu));
            const int32_t j = hiA & 0xFFFFF;
            n += -0x3FF + (hiA >> 20);
            int32_t ixn = j | 0x3FF00000; // x normalised into [1, 2)
            g.st32(sp + 0x1Cu, static_cast<uint32_t>(n));
            uint32_t k;
            if (j <= 0x3988E) // |x| < sqrt(3/2)
                k = 0;
            else if (j < 0xBB67A) // |x| < sqrt(3)
                k = 1;
            else
            {
                k = 0;
                ixn += static_cast<int32_t>(0xFFF00000u);
                g.st32(sp + 0x1Cu, g.ld32(sp + 0x1Cu) + 1u);
            }
            a = withHi(a, static_cast<uint32_t>(ixn));
            // compute ss = s_h + s_l = (x - 1) / (x + 1) or (x - 1.5) / (x + 1.5)
            const uint64_t bp = K(0x6AC018u + k * 8u);
            const uint64_t u = sub(a, bp);
            g.st64(sp + 0x10u, u);
            const uint64_t v = div(one, add(a, bp));
            const uint64_t ss = mul(g.ld64(sp + 0x10u), v);
            g.st64(sp + 8u, ss);
            const uint64_t sh = ss & kHiMask;
            // t_h = ax + bp[k] high
            const uint32_t th32 = ((static_cast<uint32_t>(ixn >> 1) | 0x20000000u) + ((k << 18) + 0x80000u));
            const uint64_t th = static_cast<uint64_t>(th32) << 32;
            const uint64_t tl = sub(a, sub(th, bp));
            const uint64_t sl0 = sub(g.ld64(sp + 0x10u), mul(sh, th));
            const uint64_t sl = mul(v, sub(sl0, mul(sh, tl)));
            // log(ax)
            const uint64_t s2 = mul(g.ld64(sp + 8u), g.ld64(sp + 8u));
            const uint64_t s4 = mul(s2, s2);
            uint64_t r = mul(s2, K(0x6AC158u));
            for (uint32_t c = 0x6AC160u; c <= 0x6AC178u; c += 8u) // L5..L2
                r = mul(s2, add(r, K(c)));
            r = mul(s4, add(r, K(0x6AC180u))); // L1
            r = add(r, mul(sl, add(sh, g.ld64(sp + 8u))));
            const uint64_t sh2 = mul(sh, sh);
            const uint64_t thn = add(add(sh2, three), r) & kHiMask;
            const uint64_t tln = sub(r, sub(sub(thn, three), sh2));
            // u + v = ss * (1 + ...)
            const uint64_t uu = mul(sh, thn);
            g.st64(sp + 0x10u, uu);
            const uint64_t vv0 = mul(sl, thn);
            const uint64_t vv = add(vv0, mul(tln, g.ld64(sp + 8u)));
            // 2 / (3 log2) * (ss + ...)
            const uint64_t ph = add(g.ld64(sp + 0x10u), vv) & kHiMask;
            const uint64_t pl = sub(vv, sub(ph, g.ld64(sp + 0x10u)));
            const uint64_t zh = mul(ph, K(0x6AC188u)); // cp_h
            const uint64_t zl0 = mul(ph, K(0x6AC190u)); // cp_l
            const uint64_t dpl = K(0x6AC038u + k * 8u);
            const uint64_t zl = add(add(zl0, mul(pl, K(0x6AC198u))), dpl); // cp, dp_l
            // log2(ax) = (ss + ..) * 2 / (3 log2) = n + dp_h + z_h + z_l
            setReg64(ctx, 4, sx(g.ld32(sp + 0x1Cu))); // (double)n (a1 is what the last call left)
            call(rdram, ctx, runtime, 0x1F7C40u);
            const uint64_t t = reg64(ctx, 2);
            const uint64_t dph = K(0x6AC028u + k * 8u);
            t1 = add(add(add(zh, zl), dph), t) & kHiMask;
            t2 = sub(zl, sub(sub(sub(t1, t), dph), zh));
        }
        // s (the sign of the result): -1 for a negative x to an odd integer power
        const uint32_t signBit = g.ld32(sp + 0x20u);
        const uint32_t odd = g.ld32(sp + 0x18u);
        setReg64(ctx, 4, sx(odd));
        setReg64(ctx, 5, one);
        g.st64(sp + 8u, one);
        if (((signBit - 1u) | (odd - 1u)) == 0)
            g.st64(sp + 8u, 0xBFF0000000000000ull);
        // split y into y1 + y2 and compute (y1 + y2) * (t1 + t2)
        const uint64_t yy = g.ld64(sp);
        const uint64_t y1 = yy & kHiMask;
        const uint64_t pl0 = mul(sub(yy, y1), t1);
        const uint64_t pl = add(pl0, mul(g.ld64(sp), t2));
        const uint64_t ph = mul(y1, t1);
        uint64_t z = add(pl, ph);
        int32_t j = hi(z);
        const int32_t i = lo(z);
        const auto overflow = [&](uint32_t c) { // s * huge * huge, or s * tiny * tiny
            const uint64_t h = K(c);
            return mul(mul(g.ld64(sp + 8u), h), h);
        };
        if (j > 0x408FFFFF) // z >= 1024
        {
            if (((j - 0x40900000) | i) != 0)
                return overflow(0x6AC128u);
            const uint64_t pv = add(pl, K(0x6AC1A0u)); // ovt
            if (static_cast<int64_t>(fn(0x1F7BF0u, pv, sub(z, ph))) > 0)
                return overflow(0x6AC128u);
        }
        else if ((j & 0x7FFFFFFF) > 0x4090CBFF) // z <= -1075
        {
            if (((j + 0x3F6F3400) | i) != 0)
                return overflow(0x6AC130u);
            const uint64_t d = sub(z, ph);
            const bool above = static_cast<int64_t>(fn(0x1F7BF0u, pl, d)) > 0;
            setReg64(ctx, 6, sx(0x7FFF0000u));
            if (!above)
                return overflow(0x6AC130u);
        }
        // 2^(p_h + p_l)
        setReg64(ctx, 6, sx(0x7FFFFFFFu));
        g.st32(sp + 0x1Cu, 0);
        const int32_t ia = j & 0x7FFFFFFF;
        uint64_t phn = ph;
        if (ia > 0x3FE00000) // |z| > 0.5: n = [z + 0.5]
        {
            const uint32_t m = static_cast<uint32_t>(j) + (0x00100000u >> (static_cast<uint32_t>((ia >> 20) - 0x3FE) & 31u));
            g.st32(sp + 0x1Cu, m);
            const int32_t k = static_cast<int32_t>((m & 0x7FFFFFFFu) >> 20) - 0x3FF;
            const uint32_t mm = g.ld32(sp + 0x1Cu);
            const uint64_t tt = static_cast<uint64_t>(mm & ~(0xFFFFFu >> (static_cast<uint32_t>(k) & 31u))) << 32;
            uint32_t nn = ((mm & 0xFFFFFu) | 0x00100000u) >> (static_cast<uint32_t>(20 - k) & 31u);
            g.st32(sp + 0x1Cu, nn);
            if (j < 0)
                nn = 0u - nn;
            g.st32(sp + 0x1Cu, nn);
            phn = sub(ph, tt);
        }
        const uint64_t t = add(pl, phn) & kHiMask;
        const uint64_t uu = mul(t, K(0x6AC1A8u)); // lg2_h
        g.st64(sp + 0x10u, uu);
        const uint64_t vv0 = mul(sub(pl, sub(t, phn)), K(0x6AC1B0u)); // lg2
        const uint64_t vv = add(vv0, mul(t, K(0x6AC1B8u))); // lg2_l
        z = add(g.ld64(sp + 0x10u), vv);
        const uint64_t w = sub(vv, sub(z, g.ld64(sp + 0x10u)));
        const uint64_t tz = mul(z, z);
        uint64_t p = mul(tz, K(0x6AC1C0u));
        for (uint32_t c = 0x6AC1C8u; c <= 0x6AC1E0u; c += 8u)
            p = mul(tz, add(p, K(c)));
        const uint64_t tt1 = sub(z, p);
        const uint64_t r0 = mul(z, tt1);
        const uint64_t r = div(r0, sub(tt1, two));
        z = sub(one, sub(sub(r, add(w, mul(z, w))), z));
        j = static_cast<int32_t>(static_cast<uint32_t>(hi(z)) + (g.ld32(sp + 0x1Cu) << 20));
        if ((j >> 20) <= 0)
            z = fn(0x272AF0u, z, sx(g.ld32(sp + 0x1Cu))); // scalbn(z, n): subnormal output
        else
            z = withHi(z, static_cast<uint32_t>(j));
        return mul(g.ld64(sp + 8u), z);
    }();
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_0026dad0

// ===== 0x26E7F8 RemPio2Core26E7F8 (was 0026e7f8_RemPio2Core26E7F8.cpp) =====
// 0x26E7F8 RemPio2Core26E7F8(x, y) (C library __ieee754_rem_pio2, fdlibm's e_rem_pio2.c; doubles in 64-bit
// registers, soft float): x reduced by multiples of pi/2, the remainder as y[0] + y[1], the multiple's low bits
// given back. |x| <= pi/4 needs nothing; |x| < 3pi/4 is +-1 with pi/2 in two or three parts (pio2_1.., constants
// at 0x6AC3C0..0x6AC3F8); up to 2^19 pi/2 n = (int)(|x| 2/pi + 0.5) with one to three rounds of the 33-bit pieces
// (0x6AC408..0x6AC430, the npio2_hw table at 0x6AC2F0); Inf / NaN give x - x; larger x is split into three 24-bit
// pieces for 0x270AD0 __kernel_rem_pio2 (two_over_pi at 0x6AC1E8). A negative x negates y as 0 - y.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0026e7f8 {
PS2X_DECOMP(0x26E7F8, RemPio2Core26E7F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xD0);
    static const uint32_t kAt[8] = {0x30, 0x40, 0x50, 0x60, 0x70, 0x80, 0x90, 0xA0}; // s0-s7
    for (int i = 0; i < 8; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, 16 + i));
    st<uint64_t>(rdram, frame.at(0xB0), reg64(ctx, 30));
    st<uint64_t>(rdram, frame.at(0xC0), reg64(ctx, 31));
    auto finish = [&](int32_t n)
    {
        setReg(ctx, 2, static_cast<uint32_t>(n));
        for (int i = 0; i < 8; ++i)
            setReg64(ctx, 16 + i, ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 30, ld<uint64_t>(rdram, frame.at(0xB0)));
        ctx->pc = reg(ctx, 31);
    };
    auto op = [&](uint32_t fn, uint64_t a, uint64_t b)
    {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    auto one = [&](uint32_t fn, uint64_t a)
    {
        setReg64(ctx, 4, a);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    auto mul = [&](uint64_t a, uint64_t b) { return op(0x1F76C8u, a, b); };
    auto add = [&](uint64_t a, uint64_t b) { return op(0x1F7608u, a, b); };
    auto sub = [&](uint64_t a, uint64_t b) { return op(0x1F7660u, a, b); };
    auto toInt = [&](uint64_t a) { return static_cast<int32_t>(one(0x1F7CF8u, a)); };
    auto toDouble = [&](int32_t k) { return one(0x1F7C40u, static_cast<uint64_t>(static_cast<int64_t>(k))); };
    auto c = [&](uint32_t at) { return ld<uint64_t>(rdram, at); };
    auto exponent = [](uint64_t d) { return static_cast<int32_t>((d >> 52) & 0x7FFu); };
    constexpr uint64_t kHalf = 0x3FE0000000000000ull, kTwo24 = 0x4170000000000000ull;

    const uint64_t x = reg64(ctx, 4);
    const uint32_t y = reg(ctx, 5);
    const int32_t hx = static_cast<int32_t>(x >> 32);
    const int32_t ix = hx & 0x7FFFFFFF;
    auto store = [&](uint64_t y0, uint64_t y1)
    {
        st<uint64_t>(rdram, y, y0);
        st<uint64_t>(rdram, y + 8u, y1);
    };

    if (ix <= 0x3FE921FB) // |x| <= pi/4
    {
        store(x, 0);
        return finish(0);
    }
    if (ix < 0x4002D97C) // |x| < 3pi/4: n = +-1
    {
        const bool positive = hx > 0;
        const uint32_t k = positive ? 0x6AC3C0u : 0x6AC3E0u; // pio2_1, pio2_1t, pio2_2, pio2_2t
        auto step = [&](uint64_t a, uint64_t b) { return positive ? sub(a, b) : add(a, b); };
        uint64_t z = step(x, c(k));
        uint64_t tail = c(k + 8u);
        if (ix == 0x3FF921FB) // near pi/2: 33 + 33 + 53 bits of pi
        {
            z = step(z, c(k + 0x10u));
            tail = c(k + 0x18u);
        }
        const uint64_t y0 = step(z, tail);
        st<uint64_t>(rdram, y, y0);
        st<uint64_t>(rdram, y + 8u, step(sub(z, y0), tail));
        return finish(positive ? 1 : -1);
    }

    if (ix <= 0x413921FB) // |x| <= 2^19 pi/2
    {
        const uint64_t t = one(0x272660u, x); // fabs
        const int32_t n = toInt(add(mul(t, c(0x6AC400u)), kHalf));
        const uint64_t fn = toDouble(n);
        uint64_t r = sub(t, mul(fn, c(0x6AC408u)));
        uint64_t w = mul(fn, c(0x6AC410u));
        uint64_t y0;
        if (n < 32 && ix != static_cast<int32_t>(g.ld32(0x6AC2F0u + 4u * static_cast<uint32_t>(n - 1))))
        {
            y0 = sub(r, w);
            st<uint64_t>(rdram, y, y0);
        }
        else
        {
            const int32_t j = ix >> 20;
            y0 = sub(r, w);
            st<uint64_t>(rdram, y, y0);
            // more rounds with the next 33-bit pieces of pi/2 while bits cancel
            auto round = [&](uint32_t piece, uint32_t pieceTail)
            {
                const uint64_t told = r;
                w = mul(fn, c(piece));
                r = sub(told, w);
                const uint64_t tailPart = mul(fn, c(pieceTail));
                w = sub(tailPart, sub(sub(told, r), w));
                y0 = sub(r, w);
                st<uint64_t>(rdram, y, y0);
            };
            if (j - exponent(y0) > 16)
            {
                round(0x6AC418u, 0x6AC420u);
                if (j - exponent(y0) > 49)
                    round(0x6AC428u, 0x6AC430u);
            }
        }
        const uint64_t y1 = sub(sub(r, y0), w);
        st<uint64_t>(rdram, y + 8u, y1);
        if (hx >= 0)
            return finish(n);
        st<uint64_t>(rdram, y, sub(0, y0));
        st<uint64_t>(rdram, y + 8u, sub(0, y1));
        return finish(-n);
    }

    if (ix > 0x7FEFFFFF) // Inf / NaN
    {
        const uint64_t d = sub(x, x);
        store(d, d);
        return finish(0);
    }
    // z = |x| scaled to 2^23..2^24 (e0 = ilogb(x) - 23), split into three 24-bit pieces
    const int32_t e0 = (ix >> 20) - 1046;
    uint64_t z = (x & 0xFFFFFFFFull) | (static_cast<uint64_t>(static_cast<uint32_t>(ix - (e0 << 20))) << 32);
    const uint32_t tx = frame.at(0);
    for (uint32_t i = 0; i < 2u; ++i)
    {
        const uint64_t piece = toDouble(toInt(z));
        st<uint64_t>(rdram, tx + 8u * i, piece);
        z = mul(sub(z, piece), kTwo24);
    }
    st<uint64_t>(rdram, tx + 0x10u, z);
    uint32_t nx = 3;
    while (static_cast<int32_t>(op(0x1F7BF0u, ld<uint64_t>(rdram, tx + 8u * (nx - 1u)), 0)) == 0)
        --nx; // skip zero pieces
    const int32_t n = static_cast<int32_t>(
        call(rdram, ctx, runtime, 0x270AD0u, {tx, y, static_cast<uint32_t>(e0), nx, 2u, 0x6AC1E8u}));
    if (hx >= 0)
        return finish(n);
    st<uint64_t>(rdram, y, sub(0, ld<uint64_t>(rdram, y)));
    st<uint64_t>(rdram, y + 8u, sub(0, ld<uint64_t>(rdram, y + 8u)));
    finish(-n);
}
} // namespace fn_0026e7f8

// ===== 0x26ED18 SqrtCore26ED18 (was 0026ed18_SqrtCore26ED18.cpp) =====
// 0x26ED18 SqrtCore26ED18(x) (C library __ieee754_sqrt, fdlibm's e_sqrt.c; the double in a0, soft float): Inf /
// NaN give x * x + x (0x1F76C8 multiply, 0x1F7608 add), +-0 gives x, a negative (x - x) / (x - x) (0x1F7660
// subtract, 0x1F7970 divide). Otherwise the square root bit by bit: subnormals normalised, 22 + 32 result bits
// from the high and low words, then the rounding step (two 0x1F7BF0 compares of 1.0 with 1.0, as the compiler
// folded "one - tiny" / "one + tiny"), the exponent halved back in.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0026ed18 {
PS2X_DECOMP(0x26ED18, SqrtCore26ED18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x80);
    static const uint32_t kAt[6] = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60}; // s0-s5
    for (int i = 0; i < 6; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, 16 + i));
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));
    auto finish = [&](uint64_t result)
    {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 6; ++i)
            setReg64(ctx, 16 + i, ld<uint64_t>(rdram, frame.at(kAt[i])));
        ctx->pc = reg(ctx, 31);
    };
    auto callD = [&](uint32_t fn, uint64_t a, uint64_t b)
    {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    constexpr uint32_t kSign = 0x80000000u;
    const uint64_t x = reg64(ctx, 4);
    int32_t ix0 = static_cast<int32_t>(x >> 32);
    uint32_t ix1 = static_cast<uint32_t>(x);

    if ((ix0 & 0x7FF00000) == 0x7FF00000)
        return finish(callD(0x1F7608u, callD(0x1F76C8u, x, x), x));
    if (ix0 <= 0)
    {
        if (((static_cast<uint32_t>(ix0) & 0x7FFFFFFFu) | ix1) == 0)
            return finish(x);
        if (ix0 < 0)
        {
            const uint64_t d = callD(0x1F7660u, x, x);
            return finish(callD(0x1F7970u, d, d));
        }
    }

    int32_t m = ix0 >> 20;
    if (m == 0) // subnormal
    {
        while (ix0 == 0)
        {
            m -= 21;
            ix0 |= static_cast<int32_t>(ix1 >> 11);
            ix1 <<= 21;
        }
        int32_t i = 0;
        while ((ix0 & 0x00100000) == 0)
        {
            ix0 <<= 1;
            ++i;
        }
        m -= i - 1;
        // srlv / sllv use the low 5 bits: with i == 0 this ors ix1 in whole (the C's ix1 >> 32)
        ix0 |= static_cast<int32_t>(ix1 >> ((32 - i) & 31));
        ix1 <<= (i & 31);
    }
    m -= 1023;
    ix0 = (ix0 & 0x000FFFFF) | 0x00100000;
    auto shiftUp = [&]()
    {
        ix0 += ix0 + static_cast<int32_t>((ix1 & kSign) >> 31);
        ix1 += ix1;
    };
    if (m & 1)
        shiftUp();
    m >>= 1;
    shiftUp();

    int32_t q = 0, s0 = 0;
    uint32_t q1 = 0, s1 = 0;
    for (int32_t r = 0x00200000; r != 0; r = static_cast<int32_t>(static_cast<uint32_t>(r) >> 1))
    {
        const int32_t t = s0 + r;
        if (t <= ix0)
        {
            s0 = t + r;
            ix0 -= t;
            q += r;
        }
        shiftUp();
    }
    for (uint32_t r = kSign; r != 0; r >>= 1)
    {
        const uint32_t t1 = s1 + r;
        const int32_t t = s0;
        if (t < ix0 || (t == ix0 && t1 <= ix1))
        {
            s1 = t1 + r;
            if ((t1 & kSign) == kSign && (s1 & kSign) == 0)
                s0 += 1;
            ix0 -= t;
            if (ix1 < t1)
                ix0 -= 1;
            ix1 -= t1;
            q1 += r;
        }
        shiftUp();
    }

    if ((static_cast<uint32_t>(ix0) | ix1) != 0)
    {
        constexpr uint64_t kOne = 0x3FF0000000000000ull;
        setReg64(ctx, 16, kOne);
        if (static_cast<int32_t>(callD(0x1F7BF0u, kOne, kOne)) >= 0) // z = one - tiny; z >= one
        {
            if (q1 == 0xFFFFFFFFu)
            {
                q1 = 0;
                q += 1;
            }
            else if (static_cast<int32_t>(callD(0x1F7BF0u, kOne, kOne)) > 0) // z = one + tiny; z > one
            {
                if (q1 == 0xFFFFFFFEu)
                    q += 1;
                q1 += 2;
            }
            else
                q1 += (q1 & 1u);
        }
    }
    int32_t hi = (q >> 1) + 0x3FE00000;
    uint32_t lo = q1 >> 1;
    if ((q & 1) == 1)
        lo |= kSign;
    hi += static_cast<int32_t>(static_cast<uint32_t>(m) << 20);
    finish((static_cast<uint64_t>(static_cast<uint32_t>(hi)) << 32) | lo);
}
} // namespace fn_0026ed18

// ===== 0x26F020 AcosfCore26F020 (was 0026f020_AcosfCore26F020.cpp) =====
// 0x26F020 AcosfCore26F020(x) (C library __ieee754_acosf, fdlibm's e_acosf.c): |x| == 1 gives 0 or pi, |x| > 1 (or
// NaN) (x - x) / (x - x); |x| <= 2^-57 gives pi/2; |x| < 0.5 pio2_hi - (x - (pio2_lo - x * r)) with r = p(z) / q(z),
// z = x^2; x <= -0.5 pi - 2 (s + r s - pio2_lo); x >= 0.5 2 (df + r s + c) with s = sqrtf((1 - x) / 2) (0x270748)
// and df its high bits. v0 is left as each path leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0026f020 {
PS2X_DECOMP(0x26F020, AcosfCore26F020, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    g.stf(frame.at(0x20), ctx->f[22]);
    g.stf(frame.at(0x18), ctx->f[21]);
    g.stf(frame.at(0x10), ctx->f[20]);
    const float x = ctx->f[12];
    uint32_t bits;
    std::memcpy(&bits, &x, 4);
    const int32_t hx = static_cast<int32_t>(bits);
    const int32_t ix = hx & 0x7FFFFFFF;
    const float pi = fbits(0x40490FDAu), pio2Hi = fbits(0x3FC90FDAu), pio2Lo = fbits(0x33A22168u);
    const float pS0 = fbits(0x3E2AAAABu), pS1 = fbits(0xBEA6B090u), pS2 = fbits(0x3E4E0AA8u), pS3 = fbits(0xBD241146u);
    const float pS4 = fbits(0x3A4F7F04u), pS5 = fbits(0x3811EF08u);
    const float qS1 = fbits(0xC019D139u), qS2 = fbits(0x4001572Du), qS3 = fbits(0xBF303361u), qS4 = fbits(0x3D9DC62Eu);
    auto finish = [&](float result, uint32_t v0)
    {
        ctx->f[0] = result;
        setReg(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    // r = p(z) / q(z), the rational approximation, in the game's order
    auto ratio = [&](float z)
    {
        float f = add_s(mul_s(z, pS5), pS4);
        f = add_s(mul_s(z, f), pS3);
        f = add_s(mul_s(z, f), pS2);
        f = add_s(mul_s(z, f), pS1);
        f = add_s(mul_s(z, f), pS0);
        const float p = mul_s(z, f);
        float d = add_s(mul_s(z, qS4), qS3);
        d = add_s(mul_s(z, d), qS2);
        d = add_s(mul_s(z, d), qS1);
        const float q = add_s(mul_s(z, d), 1.0f);
        return div_s(p, q);
    };
    auto sqrtf = [&](float z)
    {
        ctx->f[12] = z;
        call(rdram, ctx, runtime, 0x270748u, {});
        return ctx->f[0];
    };

    if (ix == 0x3F800000)
        return finish(hx > 0 ? 0.0f : fbits(0x40490FDBu), 0x7FFFFFFFu);
    if (ix > 0x3F800000)
    {
        const float d = sub_s(x, x);
        return finish(div_s(d, d), 1);
    }
    if (ix < 0x3F000000)
    {
        if (ix <= 0x23000000)
            return finish(fbits(0x3FC90FDBu), 0);
        const float r = ratio(mul_s(x, x));
        return finish(sub_s(pio2Hi, sub_s(x, sub_s(pio2Lo, mul_s(x, r)))), 1);
    }
    if (hx < 0)
    {
        const float z = mul_s(add_s(x, 1.0f), 0.5f);
        const float r = ratio(z);
        const float s = sqrtf(z); // v0 as sqrtf leaves it
        const float w = sub_s(mul_s(r, s), pio2Lo);
        const float h = add_s(s, w);
        ctx->f[0] = sub_s(pi, add_s(h, h));
        ctx->pc = reg(ctx, 31);
        return;
    }
    const float z = mul_s(sub_s(1.0f, x), 0.5f);
    const float s = sqrtf(z);
    uint32_t sbits;
    std::memcpy(&sbits, &s, 4);
    const float df = fbits(sbits & 0xFFFFF000u);
    const float c = div_s(sub_s(z, mul_s(df, df)), add_s(s, df));
    const float r = ratio(z);
    const float h = add_s(df, add_s(mul_s(r, s), c));
    finish(add_s(h, h), 0xFFFFF000u);
}
} // namespace fn_0026f020

// ===== 0x26F450 AsinfCore26F450 (was 0026f450_AsinfCore26F450.cpp) =====
// 0x26F450 AsinfCore26F450(x) (C library __ieee754_asinf, fdlibm's e_asinf.c): |x| == 1 gives x * pio2_hi +
// x * pio2_lo, |x| > 1 (or NaN) (x - x) / (x - x); |x| < 2^-27 gives x; |x| < 0.5 x + x * p(t) / q(t) with t = x^2;
// else t = (1 - |x|) / 2, s = sqrtf(t) (0x270748, |x| from 0x26C488) and the two near-1 / middle formulas, the
// sign of x put back. v0 is left as each path leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0026f450 {
PS2X_DECOMP(0x26F450, AsinfCore26F450, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    g.stf(frame.at(0x40), ctx->f[22]);
    g.stf(frame.at(0x38), ctx->f[21]);
    g.stf(frame.at(0x30), ctx->f[20]);
    const float x = ctx->f[12];
    uint32_t bits;
    std::memcpy(&bits, &x, 4);
    const int32_t hx = static_cast<int32_t>(bits);
    const int32_t ix = hx & 0x7FFFFFFF;
    const float pio2Hi = fbits(0x3FC90FDAu), pio2Lo = fbits(0x33A22168u), pio4Hi = fbits(0x3F490FDBu);
    const float pS0 = fbits(0x3E2AAAABu), pS1 = fbits(0xBEA6B090u), pS2 = fbits(0x3E4E0AA8u), pS3 = fbits(0xBD241146u);
    const float pS4 = fbits(0x3A4F7F04u), pS5 = fbits(0x3811EF08u);
    const float qS1 = fbits(0xC019D139u), qS2 = fbits(0x4001572Du), qS3 = fbits(0xBF303361u), qS4 = fbits(0x3D9DC62Eu);
    auto finish = [&](float result, uint32_t v0)
    {
        ctx->f[0] = result;
        setReg(ctx, 2, v0);
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 17, ld<uint64_t>(rdram, frame.at(0x10)));
        ctx->pc = reg(ctx, 31);
    };
    // p(t) and q(t) of the rational approximation, in the game's order
    auto p = [&](float t)
    {
        float f = add_s(mul_s(t, pS5), pS4);
        f = add_s(mul_s(t, f), pS3);
        f = add_s(mul_s(t, f), pS2);
        f = add_s(mul_s(t, f), pS1);
        f = add_s(mul_s(t, f), pS0);
        return mul_s(t, f);
    };
    auto q = [&](float t)
    {
        float f = add_s(mul_s(t, qS4), qS3);
        f = add_s(mul_s(t, f), qS2);
        f = add_s(mul_s(t, f), qS1);
        return add_s(mul_s(t, f), 1.0f);
    };

    if (ix == 0x3F800000)
        return finish(add_s(mul_s(x, pio2Hi), mul_s(x, pio2Lo)), 0x7FFFFFFFu);
    if (ix > 0x3F800000)
    {
        const float d = sub_s(x, x);
        return finish(div_s(d, d), 1);
    }
    if (ix < 0x3F000000)
    {
        float t = ctx->f[20]; // (the caller's f20: t = x * x is only made for |x| >= 2^-27)
        const bool notTiny = ix > 0x31FFFFFF;
        if (notTiny)
            t = mul_s(x, x);
        else if (lt_s(1.0f, add_s(x, fbits(0x7149F2CAu))))
            return finish(x, 0);
        return finish(add_s(x, mul_s(x, div_s(p(t), q(t)))), notTiny ? 1u : 0u);
    }

    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x26C488u, {});
    const float w = sub_s(1.0f, ctx->f[0]);
    const float t = mul_s(w, 0.5f);
    const float pt = p(t), qt = q(t);
    ctx->f[12] = t;
    call(rdram, ctx, runtime, 0x270748u, {});
    const float s = ctx->f[0];
    float result;
    uint32_t v0;
    if (ix > 0x3F799999)
    {
        const float r = div_s(pt, qt);
        const float sw = add_s(s, mul_s(s, r));
        result = sub_s(pio2Hi, sub_s(add_s(sw, sw), pio2Lo));
        v0 = 1;
    }
    else
    {
        uint32_t sbits;
        std::memcpy(&sbits, &s, 4);
        const float wHi = fbits(sbits & 0xFFFFF000u);
        const float c = div_s(sub_s(t, mul_s(wHi, wHi)), add_s(s, wHi));
        const float r = div_s(pt, qt);
        const float pp = sub_s(mul_s(add_s(s, s), r), sub_s(pio2Lo, add_s(c, c)));
        const float qq = sub_s(pio4Hi, add_s(wHi, wHi));
        result = sub_s(pio4Hi, sub_s(pp, qq));
        v0 = 0xFFFFF000u;
    }
    finish(hx > 0 ? result : neg_s(result), v0);
}
} // namespace fn_0026f450

// ===== 0x26F7F0 Atan2fCore26F7F0 (was 0026f7f0_Atan2fCore26F7F0.cpp) =====
// 0x26F7F0 Atan2fCore26F7F0(y, x) (C library __ieee754_atan2f, fdlibm's e_atan2f.c): NaN in gives x + y; x == 1
// gives atanf(y) (0x26C020). By m = sign of y | 2 * sign of x: y == 0 gives y, pi or -pi; x == 0 gives +-pi/2;
// x infinite gives +-pi/4, +-3pi/4 (y infinite too), or 0, -0 (the word at 0x6AC450), pi, -pi; y infinite
// gives +-pi/2. Else z = atanf(|y / x|) (0 when x < 0 and the exponents differ by more than 60, pi/2 + a little
// when y's is more than 60 above) and the quadrant fix-up with pi_lo. v0 is left as each path leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0026f7f0 {
PS2X_DECOMP(0x26F7F0, Atan2fCore26F7F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    const float y = ctx->f[12], x = ctx->f[13];
    uint32_t xbits, ybits;
    std::memcpy(&xbits, &x, 4);
    std::memcpy(&ybits, &y, 4);
    const int32_t hx = static_cast<int32_t>(xbits), hy = static_cast<int32_t>(ybits);
    const int32_t ix = hx & 0x7FFFFFFF, iy = hy & 0x7FFFFFFF;
    constexpr int32_t kInf = 0x7F800000;
    constexpr uint32_t kPi = 0x40490FDAu, kMinusPi = 0xC0490FDAu, kHalfPi = 0x3FC90FDBu, kMinusHalfPi = 0xBFC90FDBu;
    constexpr uint32_t kPiLo = 0x34222168u;
    // the result in f0 and v0 as the path leaves it; s0 comes back from the frame
    auto finish = [&](float result, uint32_t v0)
    {
        ctx->f[0] = result;
        setReg(ctx, 2, v0);
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
        ctx->pc = reg(ctx, 31);
    };

    if (ix > kInf)
        return finish(add_s(x, y), 1);
    if (iy > kInf)
        return finish(add_s(x, y), 0x3F800000u);
    if (hx == 0x3F800000)
    {
        ctx->f[12] = y;
        const uint32_t v0 = call(rdram, ctx, runtime, 0x26C020u, {});
        return finish(ctx->f[0], v0);
    }
    const uint32_t m = (static_cast<uint32_t>(hy) >> 31) | ((static_cast<uint32_t>(hx >> 30)) & 2u);
    setReg(ctx, 16, m);

    if (iy == 0)
    {
        if (m == 2)
            return finish(fbits(kPi), 1);
        if (m < 2)
            return finish(y, 3);
        return finish(fbits(kMinusPi), 3);
    }
    if (ix == 0)
        return finish(fbits(hy >= 0 ? kHalfPi : kMinusHalfPi), 0x7F800000u);
    if (ix == kInf)
    {
        if (iy == kInf)
        {
            switch (m)
            {
            case 0: return finish(fbits(0x3F490FDBu), 0x7F800000u);
            case 1: return finish(fbits(0xBF490FDBu), 1);
            case 2: return finish(fbits(0x4016CBE4u), 3);
            default: return finish(fbits(0xC016CBE4u), 0x7F800000u);
            }
        }
        switch (m)
        {
        case 0: return finish(0.0f, 0x7F800000u);
        case 1: return finish(g.ldf(0x6AC450u), 0x6B0000u);
        case 2: return finish(fbits(kPi), 3);
        default: return finish(fbits(kMinusPi), 0x7F800000u);
        }
    }
    if (iy == kInf)
        return finish(fbits(hy >= 0 ? kHalfPi : kMinusHalfPi), static_cast<uint32_t>(iy - ix));

    const int32_t k = (iy - ix) >> 23;
    uint32_t zbits;
    if (k > 60)
        zbits = 0x3FC90FDCu; // pi/2 + 0.5 * pi_lo
    else if (hx < 0 && k < -60)
        zbits = 0;
    else
    {
        ctx->f[12] = div_s(y, x);
        call(rdram, ctx, runtime, 0x26C488u, {});
        ctx->f[12] = ctx->f[0];
        call(rdram, ctx, runtime, 0x26C020u, {});
        std::memcpy(&zbits, &ctx->f[0], 4);
    }
    const float z = fbits(zbits);
    switch (m)
    {
    case 0: return finish(z, 1);
    case 1: return finish(fbits(zbits ^ 0x80000000u), 0x80000000u);
    case 2: return finish(sub_s(fbits(kPi), sub_s(z, fbits(kPiLo))), 2);
    default: return finish(sub_s(sub_s(z, fbits(kPiLo)), fbits(kPi)), 2);
    }
}
} // namespace fn_0026f7f0

// ===== 0x26FAD8 PowF (was 0026fad8_PowF.cpp) =====
// 0x26FAD8 PowF(x, y): powf, the single-precision fdlibm __ieee754_powf (f12, f13 -> f0). Special cases first (y
// zero, NaNs, y = +-inf, +-1, 2, 0.5 -> sqrtf 0x270748, x = 0 / inf / 1, negative x with a non-integer y). Then
// log2(|x|) in extra precision: near 1 or for |y| > 2^27 a short series in |x| - 1 (overflow / underflow return
// the constant at 0x6AC4EC (huge * huge, folded by the compiler) or 0), else the table split (bp / dp_h / dp_l at
// 0x6AC468 / 0x6AC470 / 0x6AC478, |x| from fabsf 0x26C488, subnormals scaled by 2^24). y * log2|x| is split
// into n + frac with overflow (s * huge * huge) and underflow (s * tiny * tiny) checks, 2^frac from the exp
// polynomial and the result scaled by 2^n (with scalbnf 0x272CF8 when the exponent underflows). s is -1 for a
// negative x to an odd integer power. Returns in f0 only (v0 is whatever the original leaves, not compared).
// 0x70-byte frame: s0..s4 +0..+0x40 (8 bytes each), ra +0x50, f20 +0x60, f21 +0x68.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0026fad8 {
PS2X_DECOMP(0x26FAD8, PowF, ps2x_decomp::Calls | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto bitsOf = [](float v) { return std::bit_cast<uint32_t>(v); };
    const auto trunc12 = [&](float v) { return fbits(bitsOf(v) & 0xFFFFF000u); }; // low 12 bits cleared
    const float x = ctx->f[12], y = ctx->f[13];
    Frame f(ctx, 0x70);
    uint64_t s[10]; // s0-s4, 16 bytes each
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 5; ++i)
        g.st64(f.at(0x10u * i), s[2 * i]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x50u), ra);
    g.stf(f.at(0x60u), ctx->f[20]);
    g.stf(f.at(0x68u), ctx->f[21]);
    const float f20 = ctx->f[20], f21 = ctx->f[21];
    const auto finish = [&](float result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        ctx->f[20] = f20;
        ctx->f[21] = f21;
        ctx->f[0] = result;
        retVoid(ctx);
    };
    const auto callF = [&](uint32_t target) { call(rdram, ctx, runtime, target); return ctx->f[0]; };
    const int32_t hx = static_cast<int32_t>(bitsOf(x)), hy = static_cast<int32_t>(bitsOf(y));
    const int32_t ix = hx & 0x7FFFFFFF, iy = hy & 0x7FFFFFFF;
    if (iy == 0)
        return finish(1.0f);
    if (ix > 0x7F800000 || iy > 0x7F800000) // NaN
        return finish(add_s(x, y));
    // yisint: 0 y not an integer, 1 odd, 2 even (only worked out for a negative x)
    int32_t yisint = 0;
    if (hx < 0)
    {
        if (iy > 0x4B7FFFFF)
            yisint = 2;
        else if (iy > 0x3F7FFFFF)
        {
            const int32_t shift = 0x96 - (iy >> 23);
            const int32_t j = iy >> (shift & 31);
            setReg64(ctx, 5, sx(static_cast<uint32_t>(j)));
            if ((j << (shift & 31)) == iy)
                yisint = 2 - (j & 1);
        }
    }
    if (iy == 0x7F800000) // y is +-inf
    {
        if (ix == 0x3F800000)
            return finish(sub_s(y, y));
        if (ix > 0x3F800000)
            return finish(hy >= 0 ? y : 0.0f);
        return finish(hy < 0 ? neg_s(y) : 0.0f);
    }
    if (iy == 0x3F800000)
        return finish(hy >= 0 ? x : div_s(1.0f, x));
    if (hy == 0x40000000)
        return finish(mul_s(x, x));
    if (hy == 0x3F000000 && hx >= 0)
    {
        ctx->f[12] = x;
        return finish(callF(0x270748u)); // sqrtf
    }
    ctx->f[12] = x;
    float ax = callF(0x26C488u); // fabsf
    ctx->f[12] = ax;
    if (ix == 0x7F800000 || ix == 0 || ix == 0x3F800000)
    {
        if (ix == 0x3F800000)
            setReg(ctx, 10, static_cast<uint32_t>(hx) >> 31);
        float z = ax;
        if (hy < 0)
            z = div_s(1.0f, z);
        ctx->f[13] = z;
        if (hx < 0)
        {
            if (((ix - 0x3F800000) | yisint) == 0)
            {
                const float d = sub_s(z, z);
                z = div_s(d, d); // (-1)^non-integer is NaN
            }
            else if (yisint == 1)
                z = neg_s(z);
        }
        return finish(z);
    }
    setReg(ctx, 6, 0x3F800000u);
    const uint32_t sign = static_cast<uint32_t>(hx) >> 31; // t2
    setReg(ctx, 10, sign);
    if (((static_cast<int32_t>(sign) - 1) | yisint) == 0) // negative x to a non-integer power
    {
        const float d = sub_s(x, x);
        return finish(div_s(d, d));
    }
    float t1, t2; // log2|x| = t1 + t2
    if (iy > 0x4D000000) // |y| > 2^27
    {
        const float huge2 = g.ldf(0x6AC4ECu);
        if (ix <= 0x3F7FFFF7)
            return finish(hy < 0 ? huge2 : 0.0f);
        if (ix > 0x3F800007)
            return finish(hy > 0 ? huge2 : 0.0f);
        // |x| - 1 is tiny: log2(x) = t - t^2/2 + t^3/3 - t^4/4 over ln 2
        const float t = sub_s(ax, 1.0f);
        const float w = mul_s(mul_s(t, t), sub_s(0.5f, mul_s(t, sub_s(fbits(0x3EAAAAABu), mul_s(t, 0.25f)))));
        const float u = mul_s(t, fbits(0x3FB8AA00u)); // ivln2_h
        const float v = sub_s(mul_s(t, fbits(0x36ECA570u)), mul_s(w, fbits(0x3FB8AA3Bu)));
        t1 = trunc12(add_s(u, v));
        t2 = sub_s(v, sub_s(t1, u));
    }
    else
    {
        int32_t n = 0; // t1
        int32_t bits = ix; // s0
        if (ix <= 0x7FFFFF) // subnormal
        {
            ax = mul_s(ax, fbits(0x4B800000u));
            n = -24;
            bits = static_cast<int32_t>(bitsOf(ax));
        }
        const int32_t j = bits & 0x7FFFFF;
        n += (bits >> 23) - 0x7F;
        bits = j | 0x3F800000;
        int32_t k; // t0
        if (j <= 0x1CC471)
            k = 0;
        else if (j <= 0x5DB3D6)
            k = 1;
        else
        {
            k = 0;
            ++n;
            bits -= 0x800000;
        }
        setReg64(ctx, 8, sx(static_cast<uint32_t>(k)));
        ax = fbits(static_cast<uint32_t>(bits));
        const float bp = g.ldf(0x6AC468u + k * 4u), dp_h = g.ldf(0x6AC470u + k * 4u), dp_l = g.ldf(0x6AC478u + k * 4u);
        // s = (x - bp) / (x + bp), split s_h + s_l
        const float u0 = sub_s(ax, bp);
        const float v0 = div_s(1.0f, add_s(ax, bp));
        const float ss = mul_s(u0, v0);
        const float s_h = trunc12(ss);
        float t_h = fbits(static_cast<uint32_t>(((bits >> 1) | 0x20000000) + 0x00040000 + (k << 21)));
        float t_l = sub_s(ax, sub_s(t_h, bp));
        const float s_l = mul_s(v0, sub_s(sub_s(u0, mul_s(s_h, t_h)), mul_s(s_h, t_l)));
        // log(x) = 2s + 2/3 s^3 + ...
        float s2 = mul_s(ss, ss);
        float r = mul_s(s2, fbits(0x3E53F142u));
        r = mul_s(s2, add_s(r, fbits(0x3E6C3255u)));
        r = mul_s(s2, add_s(r, fbits(0x3E8BA305u)));
        r = mul_s(s2, add_s(r, fbits(0x3EAAAAABu)));
        r = mul_s(s2, add_s(r, fbits(0x3EDB6DB7u)));
        r = mul_s(mul_s(s2, s2), add_s(r, fbits(0x3F19999Au)));
        r = add_s(r, mul_s(s_l, add_s(s_h, ss)));
        s2 = mul_s(s_h, s_h);
        t_h = trunc12(add_s(add_s(s2, 3.0f), r));
        t_l = sub_s(r, sub_s(sub_s(t_h, 3.0f), s2));
        // u + v = s (1 + ...)
        const float u = mul_s(s_h, t_h);
        const float v = add_s(mul_s(s_l, t_h), mul_s(t_l, ss));
        const float p_h = trunc12(add_s(u, v));
        const float p_l = sub_s(v, sub_s(p_h, u));
        const float z_h = mul_s(p_h, fbits(0x3F763800u)); // cp_h
        const float z_l = add_s(add_s(mul_s(p_h, fbits(0x369DC3A0u)), mul_s(p_l, fbits(0x3F76384Fu))), dp_l);
        const float t = cvtsw(n);
        t1 = trunc12(add_s(add_s(add_s(z_h, z_l), dp_h), t));
        t2 = sub_s(z_l, sub_s(sub_s(sub_s(t1, t), dp_h), z_h));
    }
    // s: -1 for a negative x to an odd power
    const float sgn = ((static_cast<int32_t>(sign) - 1) | (yisint - 1)) == 0 ? -1.0f : 1.0f;
    // y * log2|x| = p_h + p_l
    const float y1 = trunc12(y);
    float p_l = add_s(mul_s(sub_s(y, y1), t1), mul_s(y, t2));
    float p_h = mul_s(y1, t1);
    float z = add_s(p_l, p_h);
    const int32_t j = static_cast<int32_t>(bitsOf(z));
    uint32_t zbits = static_cast<uint32_t>(j); // a3
    const float huge = fbits(0x7149F2CAu), tiny = fbits(0x0DA24260u);
    if (j > 0x43000000)
        return finish(mul_s(mul_s(sgn, huge), huge));
    if (j == 0x43000000 && lt_s(sub_s(z, p_h), add_s(p_l, fbits(0x3338AA3Cu))))
        return finish(mul_s(mul_s(sgn, huge), huge));
    if ((j & 0x7FFFFFFF) > 0x43160000)
        return finish(mul_s(mul_s(sgn, tiny), tiny));
    if (j == static_cast<int32_t>(0xC3160000u) && le_s(p_l, sub_s(z, p_h)))
        return finish(mul_s(mul_s(sgn, tiny), tiny));
    // n = the integer part (rounded), p_h keeps the fraction
    const int32_t i = j & 0x7FFFFFFF;
    int32_t n = 0;
    if (i > 0x3F000000)
    {
        n = j + (0x800000 >> (((i >> 23) - 0x7E) & 31));
        const int32_t k = ((n & 0x7FFFFFFF) >> 23) - 0x7F;
        setReg64(ctx, 8, sx(static_cast<uint32_t>(k)));
        const float t = fbits(static_cast<uint32_t>(n & ~(0x7FFFFF >> (k & 31))));
        n = ((n & 0x7FFFFF) | 0x800000) >> ((0x17 - k) & 31);
        if (j < 0)
            n = -n;
        p_h = sub_s(p_h, t);
        zbits = bitsOf(add_s(p_l, p_h));
    }
    // 2^(p_l + p_h)
    const float t = fbits(zbits & 0xFFFFF000u);
    const float u = mul_s(t, fbits(0x3F317200u)); // lg2_h
    const float v = add_s(mul_s(sub_s(p_l, sub_s(t, p_h)), fbits(0x3F317218u)), mul_s(t, fbits(0x35BFBE8Cu)));
    z = add_s(u, v);
    const float w = sub_s(v, sub_s(z, u));
    const float tt = mul_s(z, z);
    float poly = mul_s(tt, fbits(0x3331BB4Cu));
    poly = mul_s(tt, add_s(poly, fbits(0xB5DDEA0Eu)));
    poly = mul_s(tt, add_s(poly, fbits(0x388AB355u)));
    poly = mul_s(tt, add_s(poly, fbits(0xBB360B61u)));
    poly = mul_s(tt, add_s(poly, fbits(0x3E2AAAABu)));
    const float tt1 = sub_s(z, poly);
    const float r = sub_s(div_s(mul_s(z, tt1), sub_s(tt1, 2.0f)), add_s(w, mul_s(z, w)));
    z = sub_s(1.0f, sub_s(r, z));
    const int32_t zj = static_cast<int32_t>(bitsOf(z) + (static_cast<uint32_t>(n) << 23));
    if ((zj >> 23) <= 0) // the exponent underflows: scalbnf
    {
        setReg64(ctx, 4, sx(static_cast<uint32_t>(n)));
        setReg64(ctx, 5, sx(static_cast<uint32_t>(zj)));
        setReg(ctx, 6, 0x7FFFFFFFu);
        setReg64(ctx, 7, sx(zbits));
        setReg64(ctx, 9, sx(static_cast<uint32_t>(n)));
        ctx->f[12] = z;
        ctx->f[13] = z;
        ctx->f[14] = v;
        ctx->f[15] = u;
        z = callF(0x272CF8u);
    }
    else
        z = fbits(static_cast<uint32_t>(zj));
    finish(mul_s(sgn, z));
}
} // namespace fn_0026fad8

// ===== 0x270368 RemPio2f (was 00270368_RemPio2f.cpp) =====
// 0x270368 RemPio2f(x f12, y) (C library, fdlibm __ieee754_rem_pio2f): x - n * pi/2 as y[0] + y[1], returns n.
// |x| <= pi/4: y = {x, 0}, 0. Up to 3pi/4: one step of pi/2 (pio2_1 + pio2_1t, or pio2_2 + pio2_2t when x is close
// to pi/2), +-1. Up to 2^7 * pi/2: n = (int)(|x| * 2/pi + 0.5) and up to three Cody-Waite steps (pio2_1 / 2 / 3 with
// their tails), stopping early when n < 32 and the top of |x| is not npio2_hw[n - 1] (0x6AC808) or when the
// exponent drop allows; negative x negates y and n. Inf / NaN: y = {x - x, x - x}, 0. Larger: |x| split into three
// 8-bit-scaled floats on the stack, trailing zeros dropped, and 0x271968 (__kernel_rem_pio2f, prec 2, ipio2 at
// 0x6AC4F0) does the rest.
// PS2RECOMP-QUIRK: float adds / subtracts / multiplies and cvt.w.s / cvt.s.w (PS2 rules), f0-f6 as in the game.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00270368 {
PS2X_DECOMP(0x270368, RemPio2f, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // tx[3] at +0
    const uint32_t y = arg(ctx, 0);
    const uint32_t hx = std::bit_cast<uint32_t>(ctx->f[12]), ix = hx & 0x7FFFFFFFu;
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    // the game's prologue saves (sd into its frame) and epilogue loads: callees can see them
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x20, 17}, {0x40, 31}, {0x30, 18}, {0x10, 16}};
    for (const auto &r : kSaved)
    {
        uint64_t v;
        std::memcpy(&v, &ctx->r[r.n], 8);
        g.st64(stackFrame.at(r.offset), v);
    }
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
        {
            const uint64_t v = g.ld64(stackFrame.at(r.offset));
            std::memcpy(&ctx->r[r.n], &v, 8);
        }
        return ret(ctx, value);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &x = ctx->f[12];
    constexpr uint32_t kPio2_1 = 0x3FC90F80u, kPio2_1t = 0x37354443u, kPio2_2 = 0x37354400u, kPio2_2t = 0x2E85A308u;
    constexpr uint32_t kPio2_3 = 0x2E85A300u, kPio2_3t = 0x248D3132u, kInvPio2 = 0x3F22F984u;
    setReg(ctx, 16, ix);
    setReg(ctx, 17, y);
    setReg(ctx, 18, hx);
    const bool negative = static_cast<int32_t>(hx) < 0;

    if (ix <= 0x3F490FD8u)
    {
        stf(y, x);
        g.st32(y + 4u, 0);
        return finish(0);
    }
    if (ix <= 0x4016CBE3u)
    {
        const bool closeToPio2 = (ix & 0xFFFFFFF0u) == 0x3FC90FD0u;
        f0 = fbits(kPio2_1);
        if (static_cast<int32_t>(hx) > 0)
        {
            x = sub_s(x, f0);
            if (!closeToPio2)
            {
                f2 = fbits(kPio2_1t);
                f1 = sub_s(x, f2);
            }
            else
            {
                f0 = fbits(kPio2_2);
                f2 = fbits(kPio2_2t);
                x = sub_s(x, f0);
                f1 = sub_s(x, f2);
            }
            f0 = sub_s(x, f1);
            stf(y, f1);
            f0 = sub_s(f0, f2);
            stf(y + 4u, f0);
            return finish(1);
        }
        x = add_s(x, f0);
        if (!closeToPio2)
        {
            f2 = fbits(kPio2_1t);
            f1 = add_s(x, f2);
        }
        else
        {
            f0 = fbits(kPio2_2);
            f2 = fbits(kPio2_2t);
            x = add_s(x, f0);
            f1 = add_s(x, f2);
        }
        f0 = sub_s(x, f1);
        stf(y, f1);
        f0 = add_s(f0, f2);
        stf(y + 4u, f0);
        return finish(0xFFFFFFFFu);
    }

    uint32_t n;
    if (ix <= 0x43490F80u)
    {
        call(rdram, ctx, runtime, 0x26C488u, {}); // fabsf(x)
        f1 = fbits(kInvPio2);
        f5 = f0; // t
        f2 = 0.5f;
        f1 = mul_s(f5, f1);
        f0 = fbits(kPio2_1);
        f3 = fbits(kPio2_1t);
        f1 = add_s(f1, f2);
        const int32_t in = cvtws(f1);
        f2 = std::bit_cast<float>(in);
        n = static_cast<uint32_t>(in);
        f6 = cvtsw(in); // fn
        f0 = mul_s(f6, f0);
        f3 = mul_s(f6, f3); // w
        f4 = sub_s(f5, f0); // r
        f0 = sub_s(f4, f3);
        bool done = false;
        if (in < 32 && (ix & 0xFFFFFF00u) != g.ld32(0x6AC808u + (n - 1u) * 4u))
        {
            stf(y, f0);
            f1 = ldf(y);
            done = true;
        }
        if (!done)
        {
            const uint32_t j = ix >> 23;
            stf(y, f0);
            if (static_cast<int32_t>(j - ((g.ld32(y) >> 23) & 0xFFu)) < 9)
                f1 = ldf(y);
            else
            {
                f0 = fbits(kPio2_2);
                f5 = f4;
                f1 = fbits(kPio2_2t);
                f3 = mul_s(f6, f0);
                f1 = mul_s(f6, f1);
                f4 = sub_s(f4, f3);
                f0 = sub_s(f5, f4);
                f0 = sub_s(f0, f3);
                f3 = sub_s(f1, f0);
                f2 = sub_s(f4, f3);
                stf(y, f2);
                if (static_cast<int32_t>(j - ((g.ld32(y) >> 23) & 0xFFu)) < 25)
                    f1 = ldf(y);
                else
                {
                    f0 = fbits(kPio2_3);
                    f5 = f4;
                    f2 = fbits(kPio2_3t);
                    f3 = mul_s(f6, f0);
                    f2 = mul_s(f6, f2);
                    f4 = sub_s(f4, f3);
                    f0 = sub_s(f5, f4);
                    f0 = sub_s(f0, f3);
                    f3 = sub_s(f2, f0);
                    f1 = sub_s(f4, f3);
                    stf(y, f1);
                    f1 = ldf(y);
                }
            }
        }
        f0 = sub_s(f4, f1);
        f0 = sub_s(f0, f3);
        stf(y + 4u, f0);
        if (!negative)
            return finish(n);
        f1 = neg_s(f1);
        f0 = neg_s(f0);
        stf(y, f1);
        stf(y + 4u, f0);
        return finish(0u - n);
    }
    if (ix > 0x7F7FFFFFu)
    {
        f0 = sub_s(x, x);
        stf(y, f0);
        stf(y + 4u, f0);
        return finish(0);
    }

    // large: three 8-bit-scaled pieces of |x| scaled down by 2^e0
    const uint32_t e0 = (ix >> 23) - 0x86u;
    const uint32_t scaled = ix - (e0 << 23);
    setReg(ctx, 16, scaled);
    const uint32_t tx = stackFrame.at(0);
    x = std::bit_cast<float>(scaled);
    f2 = 256.0f;
    for (uint32_t i = 0; i < 2u; ++i)
    {
        f0 = cvtsw(cvtws(x));
        f1 = sub_s(x, f0);
        stf(tx + i * 4u, f0);
        x = mul_s(f1, f2);
    }
    f1 = 0.0f;
    stf(tx + 8u, x);
    uint32_t nx = 3;
    if (eq_s(x, f1))
    {
        nx = 2;
        while (eq_s(ldf(tx + (nx - 1u) * 4u), f1))
            --nx;
    }
    n = call(rdram, ctx, runtime, 0x271968u, {tx, y, e0, nx, 2, 0x6AC4F0u});
    if (!negative)
        return finish(n);
    f1 = neg_s(ldf(y));
    f0 = neg_s(ldf(y + 4u));
    stf(y, f1);
    stf(y + 4u, f0);
    return finish(0u - n);
}
} // namespace fn_00270368

// ===== 0x270748 Sqrtf270748 (was 00270748_Sqrtf270748.cpp) =====
// 0x270748 Sqrtf270748(x) (newlib e_sqrtf / __ieee754_sqrtf): square root worked out bit by bit on the IEEE bits.
// Inf and NaN give x * x + x, +-0 itself, a negative number (x - x) / (x - x), a denormal is normalized first. The
// result is rounded to nearest by the last bit test, as fdlibm does it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
// Here that is for the special cases' x * x + x and (x - x) / (x - x).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00270748 {
PS2X_DECOMP(0x270748, Sqrtf270748, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const float x = farg(ctx, 0);
    int32_t ix = static_cast<int32_t>(asBits(x));
    if ((static_cast<uint32_t>(ix) & 0x7F800000u) == 0x7F800000u) // Inf or NaN
    {
        ctx->f[0] = add_s(mul_s(x, x), x);
        return ret(ctx, 0x7F800000u);
    }
    if (ix <= 0)
    {
        const uint32_t magnitude = static_cast<uint32_t>(ix) & 0x7FFFFFFFu;
        ctx->f[0] = x;
        if (magnitude != 0) // negative: NaN
        {
            const float zero = sub_s(x, x);
            ctx->f[0] = div_s(zero, zero);
        }
        return ret(ctx, magnitude);
    }
    int32_t m = ix >> 23;
    if (m == 0) // denormal
    {
        int32_t i = 0;
        do
        {
            ix <<= 1;
            ++i;
        } while ((ix & 0x800000) == 0);
        m = 1 - i;
    }
    m -= 127;
    ix = static_cast<int32_t>((static_cast<uint32_t>(ix) & 0x7FFFFFu) | 0x800000u);
    ix = static_cast<int32_t>(static_cast<uint32_t>(ix) << (m & 1)); // odd exponent: double the fraction
    m >>= 1;
    ix = static_cast<int32_t>(static_cast<uint32_t>(ix) << 1);
    int32_t q = 0, s = 0;
    for (uint32_t r = 0x1000000u; r != 0; r >>= 1)
    {
        const int32_t t = s + static_cast<int32_t>(r);
        if (!(ix < t))
        {
            s = t + static_cast<int32_t>(r);
            ix -= t;
            q += static_cast<int32_t>(r);
        }
        ix = static_cast<int32_t>(static_cast<uint32_t>(ix) << 1);
    }
    if (ix != 0)
        q += q & 1;
    const uint32_t bits = static_cast<uint32_t>((q >> 1) + 0x3F000000 + (m << 23));
    ctx->f[0] = asFloat(bits);
    return ret(ctx, bits);
}
} // namespace fn_00270748

// ===== 0x270880 KernelCos (was 00270880_KernelCos.cpp) =====
// 0x270880 KernelCos(x, y) (newlib __kernel_cos, doubles in a0 / a1, soft-float): fdlibm's k_cos.c, cos(x + y) for
// |x| <= pi/4 with y the tail of x. Done as the game does it with the soft-float helpers: multiply 0x1F76C8, add
// 0x1F7608, subtract 0x1F7660, double -> int 0x1F7CF8. The polynomial constants C6 .. C1 are at 0x6AC8E8.
// Returns the double in v0.
#include "ps2x_decomp.h"
namespace fn_00270880 {
PS2X_DECOMP(0x270880, KernelCos, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4), y = reg64(ctx, 5);
    constexpr uint64_t kOne = 0x3FF0000000000000ull, kHalf = 0x3FE0000000000000ull;
    constexpr uint64_t kQuarterPlus = 0x3FD2000000000000ull; // 0.28125
    constexpr uint32_t kConstants = 0x6AC8E8u;              // C6, C5, C4, C3, C2, C1
    const int32_t ix = static_cast<int32_t>(static_cast<uint32_t>(x >> 32) & 0x7FFFFFFFu);

    auto op = [&](uint32_t fn, uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    auto mul = [&](uint64_t a, uint64_t b) { return op(0x1F76C8u, a, b); };
    auto add = [&](uint64_t a, uint64_t b) { return op(0x1F7608u, a, b); };
    auto sub = [&](uint64_t a, uint64_t b) { return op(0x1F7660u, a, b); };
    auto done = [&](uint64_t value) {
        setReg64(ctx, 2, value);
        ctx->pc = reg(ctx, 31);
    };

    if (ix < 0x3E400000)
    {
        setReg64(ctx, 4, x); // (int)x == 0: tiny x, cos = 1
        if (call(rdram, ctx, runtime, 0x1F7CF8u) == 0)
            return done(kOne);
    }
    const uint64_t z = mul(x, x);
    // r = z * (C1 + z * (C2 + z * (C3 + z * (C4 + z * (C5 + z * C6)))))
    uint64_t t = mul(z, g.ld64(kConstants));
    for (uint32_t i = 1; i < 6; ++i)
    {
        t = add(t, g.ld64(kConstants + 8u * i));
        t = mul(z, t);
    }
    const uint64_t r = t;

    if (ix < 0x3FD33333) // |x| < 0.3: 1 - (z / 2 - (z * r - x * y))
    {
        const uint64_t halfZ = mul(z, kHalf);
        const uint64_t zr = mul(z, r);
        return done(sub(kOne, sub(halfZ, sub(zr, mul(x, y)))));
    }
    const uint64_t qx = ix > 0x3FE90000 ? kQuarterPlus : static_cast<uint64_t>(static_cast<uint32_t>(ix - 0x00200000)) << 32;
    const uint64_t hz = sub(mul(z, kHalf), qx);
    const uint64_t a = sub(kOne, qx);
    const uint64_t zr = mul(z, r);
    return done(sub(a, sub(hz, sub(zr, mul(x, y)))));
}
} // namespace fn_00270880

// ===== 0x270AD0 KernelRemPio2 (was 00270ad0_KernelRemPio2.cpp) =====
// 0x270AD0 KernelRemPio2(x, y, e0, nx, prec, ipio2) (C library, fdlibm __kernel_rem_pio2, double): the
// large-argument part of RemPio2Core (0x26E7F8). x[0..nx-1] are 24-bit pieces of the argument scaled down by 2^e0;
// ipio2 is the 2/pi integer table (two_over_pi, 0x6AC1E8). Every double operation goes through the soft-float
// library: 0x1F7608 add, 0x1F7660 subtract, 0x1F76C8 multiply, 0x1F7BF0 compare, 0x1F7C40 int to double,
// 0x1F7CF8 double to int, 0x272AF0 scalbn, 0x2726B8 floor.
// jk = init_jk[prec] (0x6AC918: 2, 3, 4, 6), jv = (e0 - 3) / 24 (at least 0), q0 = e0 - 24 (jv + 1). f[] gets
// the table entries as doubles, q[i] the products; then the "recompute" step splits q[jz] into 24-bit iq[] words,
// scales by 2^q0, takes n = z mod 8, works out ih from the top word (or z >= 0.5 when q0 < 0), complements iq[]
// when ih > 0 (n + 1, z = 1 - z and the 2^q0 carry when ih is 2), takes more terms when z is 0 and the low words
// are 0, drops zero words, scales q[] back, sums with PIo2 (0x6AC928) into fq[] and folds fq[] into y by prec
// (0: one double, 1 / 2: two, 3: three after two compensated passes; others: none). ih != 0 negates y (0 - y).
// Returns n & 7.
// The scratch arrays live in the game's stack frame (iq at +0, f at +0x50, fq at +0xF0, q at +0x190), so reads
// past what was written see the same memory the game sees; n & 7 is kept at +0x258 like the game.
#include "ps2x_decomp.h"
namespace fn_00270ad0 {
PS2X_DECOMP(0x270AD0, KernelRemPio2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x310);
    constexpr uint32_t kInitJk = 0x6AC918u, kPIo2 = 0x6AC928u;
    constexpr uint32_t kAdd = 0x1F7608u, kSub = 0x1F7660u, kMul = 0x1F76C8u, kCompare = 0x1F7BF0u,
                       kFromInt = 0x1F7C40u, kToInt = 0x1F7CF8u, kScalbn = 0x272AF0u, kFloor = 0x2726B8u;
    constexpr uint64_t kZero = 0, kOne = 0x3FF0000000000000ull, kHalf = 0x3FE0000000000000ull;
    constexpr uint64_t kEighth = 0x3FC0000000000000ull, kEight = 0x4020000000000000ull;
    constexpr uint64_t kTwo24 = 0x4170000000000000ull, kTwon24 = 0x3E70000000000000ull;
    const uint32_t x = arg(ctx, 0), y = arg(ctx, 1);
    const int32_t e0 = static_cast<int32_t>(arg(ctx, 2)), nx = static_cast<int32_t>(arg(ctx, 3));
    const int32_t prec = static_cast<int32_t>(reg(ctx, 8));
    const uint32_t ipio2 = reg(ctx, 9);

    // the soft-float calls (doubles in whole 64-bit registers)
    auto op = [&](uint32_t fn, uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    auto add = [&](uint64_t a, uint64_t b) { return op(kAdd, a, b); };
    auto sub = [&](uint64_t a, uint64_t b) { return op(kSub, a, b); };
    auto mul = [&](uint64_t a, uint64_t b) { return op(kMul, a, b); };
    auto compare = [&](uint64_t a, uint64_t b) { return static_cast<int32_t>(op(kCompare, a, b)); };
    auto fromInt = [&](int32_t v) {
        call(rdram, ctx, runtime, kFromInt, {static_cast<uint32_t>(v)});
        return reg64(ctx, 2);
    };
    auto toInt = [&](uint64_t v) {
        setReg64(ctx, 4, v);
        return static_cast<int32_t>(call(rdram, ctx, runtime, kToInt, {}));
    };
    auto scalbn = [&](uint64_t v, int32_t n) {
        setReg64(ctx, 4, v);
        setReg(ctx, 5, static_cast<uint32_t>(n));
        call(rdram, ctx, runtime, kScalbn, {});
        return reg64(ctx, 2);
    };
    auto floorOf = [&](uint64_t v) {
        setReg64(ctx, 4, v);
        call(rdram, ctx, runtime, kFloor, {});
        return reg64(ctx, 2);
    };

    // the stack arrays
    const uint32_t iqBase = stackFrame.at(0), fBase = stackFrame.at(0x50), fqBase = stackFrame.at(0xF0),
                   qBase = stackFrame.at(0x190);
    auto word = [](uint32_t base, int32_t i) { return base + static_cast<uint32_t>(i) * 4u; };
    auto dbl = [](uint32_t base, int32_t i) { return base + static_cast<uint32_t>(i) * 8u; };
    auto iq = [&](int32_t i) { return static_cast<int32_t>(g.ld32(word(iqBase, i))); };
    auto setIq = [&](int32_t i, int32_t v) { g.st32(word(iqBase, i), static_cast<uint32_t>(v)); };
    auto q = [&](int32_t i) { return g.ld64(dbl(qBase, i)); };
    auto fq = [&](int32_t i) { return g.ld64(dbl(fqBase, i)); };
    const uint32_t nOut = stackFrame.at(0x258);

    const int32_t jx = nx - 1;
    // q[i] = sum over j of x[j] * f[jx + i - j]
    auto product = [&](int32_t i) {
        uint64_t fw = kZero;
        for (int32_t j = 0; j <= jx; ++j)
            fw = add(fw, mul(g.ld64(dbl(x, j)), g.ld64(dbl(fBase, jx + i - j))));
        g.st64(dbl(qBase, i), fw);
    };

    const int32_t jk = static_cast<int32_t>(g.ld32(kInitJk + static_cast<uint32_t>(prec) * 4u));
    int32_t jv = (e0 - 3) / 24;
    if (jv < 0)
        jv = 0;
    int32_t q0 = e0 - 24 * (jv + 1);

    // f[0 .. jx + jk] from ipio2[jv - jx ..], 0 before the table
    for (int32_t i = 0, j = jv - jx; i <= jx + jk; ++i, ++j)
        g.st64(dbl(fBase, i), j < 0 ? kZero : fromInt(static_cast<int32_t>(g.ld32(word(ipio2, j)))));
    if (jk >= 0)
        for (int32_t i = 0; i <= jk; ++i)
            product(i);

    int32_t jz = jk, n, ih;
    uint64_t z;
    for (;;) // recompute
    {
        z = q(jz);
        for (int32_t i = 0, j = jz; j > 0; ++i, --j)
        {
            const uint64_t fw = fromInt(toInt(mul(z, kTwon24)));
            setIq(i, toInt(sub(z, mul(fw, kTwo24))));
            z = add(q(j - 1), fw);
        }
        z = scalbn(z, q0);
        z = sub(z, mul(floorOf(mul(z, kEighth)), kEight));
        n = toInt(z);
        z = sub(z, fromInt(n));
        if (q0 > 0)
        {
            const uint32_t shift = static_cast<uint32_t>(24 - q0) & 31u;
            int32_t top = iq(jz - 1);
            const int32_t i = top >> shift;
            n += i;
            top -= static_cast<int32_t>(static_cast<uint32_t>(i) << shift);
            setIq(jz - 1, top);
            ih = top >> (static_cast<uint32_t>(23 - q0) & 31u);
        }
        else if (q0 == 0)
            ih = iq(jz - 1) >> 23;
        else
            ih = compare(z, kHalf) < 0 ? 0 : 2;

        if (ih > 0) // q > 0.5
        {
            n += 1;
            bool carry = false;
            for (int32_t i = 0; i < jz; ++i)
            {
                const int32_t j = iq(i);
                if (!carry)
                {
                    if (j != 0)
                    {
                        carry = true;
                        setIq(i, 0x1000000 - j);
                    }
                }
                else
                    setIq(i, 0xFFFFFF - j);
            }
            if (q0 == 1)
                setIq(jz - 1, iq(jz - 1) & 0x7FFFFF);
            else if (q0 == 2)
                setIq(jz - 1, iq(jz - 1) & 0x3FFFFF);
            if (ih == 2)
            {
                z = sub(kOne, z);
                if (carry)
                    z = sub(z, scalbn(kOne, q0));
            }
        }

        if (compare(z, kZero) != 0)
            break;
        int32_t j = 0;
        for (int32_t i = jz - 1; i >= jk; --i)
            j |= iq(i);
        if (j != 0)
            break;
        // need more terms
        int32_t k = 1;
        while (iq(jk - k) == 0)
            ++k;
        for (int32_t i = jz + 1; i <= jz + k; ++i)
        {
            g.st64(dbl(fBase, jx + i), fromInt(static_cast<int32_t>(g.ld32(word(ipio2, jv + i)))));
            product(i);
        }
        jz += k;
    }

    // chop off zero terms
    if (compare(z, kZero) == 0)
    {
        jz -= 1;
        q0 -= 24;
        while (iq(jz) == 0)
        {
            jz -= 1;
            q0 -= 24;
        }
        g.st32(nOut, static_cast<uint32_t>(n) & 7u);
    }
    else
    {
        z = scalbn(z, -q0);
        g.st32(nOut, static_cast<uint32_t>(n) & 7u);
        if (compare(z, kTwo24) >= 0)
        {
            q0 += 24;
            const uint64_t fw = fromInt(toInt(mul(z, kTwon24)));
            setIq(jz, toInt(sub(z, mul(fw, kTwo24))));
            jz += 1;
            setIq(jz, toInt(fw));
        }
        else
            setIq(jz, toInt(z));
    }

    // q[jz .. 0] = iq * 2^q0, 2^(q0 - 24), ...
    uint64_t fw = scalbn(kOne, q0);
    for (int32_t i = jz; i >= 0; --i)
    {
        g.st64(dbl(qBase, i), mul(fw, fromInt(iq(i))));
        fw = mul(fw, kTwon24);
    }
    // fq[jz - i] = sum over k of PIo2[k] * q[i + k]
    for (int32_t i = jz; i >= 0; --i)
    {
        fw = kZero;
        if (jk >= 0)
            for (int32_t k = 0;;)
            {
                fw = add(fw, mul(g.ld64(kPIo2 + static_cast<uint32_t>(k) * 8u), q(i + k)));
                ++k;
                if (jk < k || jz - i < k)
                    break;
            }
        g.st64(dbl(fqBase, jz - i), fw);
    }

    // fold fq into y
    if (prec == 0)
    {
        fw = kZero;
        for (int32_t i = jz; i >= 0; --i)
            fw = add(fw, fq(i));
        g.st64(y, fw);
        if (ih != 0)
            g.st64(y, sub(kZero, fw));
    }
    else if (prec == 1 || prec == 2)
    {
        fw = kZero;
        const uint64_t first = fq(0);
        for (int32_t i = jz; i >= 0; --i)
            fw = add(fw, fq(i));
        g.st64(y, fw);
        if (ih != 0)
            g.st64(y, sub(kZero, fw));
        fw = sub(first, fw);
        for (int32_t i = 1; i <= jz; ++i)
            fw = add(fw, fq(i));
        g.st64(y + 8u, fw);
        if (ih != 0)
            g.st64(y + 8u, sub(kZero, fw));
    }
    else if (prec == 3)
    {
        auto fold = [&](int32_t i) {
            const uint64_t high = fq(i), low = fq(i - 1);
            const uint64_t sum = add(low, high);
            g.st64(dbl(fqBase, i), add(high, sub(low, sum)));
            g.st64(dbl(fqBase, i - 1), sum);
        };
        for (int32_t i = jz; i > 0; --i)
            fold(i);
        for (int32_t i = jz; i > 1; --i)
            fold(i);
        fw = kZero;
        const uint64_t first = fq(0), second = fq(1);
        for (int32_t i = jz; i >= 2; --i)
            fw = add(fw, fq(i));
        if (ih == 0)
        {
            g.st64(y + 0x10u, fw);
            g.st64(y, first);
            g.st64(y + 8u, second);
        }
        else
        {
            g.st64(y, sub(kZero, first));
            g.st64(y + 8u, sub(kZero, second));
            g.st64(y + 0x10u, sub(kZero, fw));
        }
    }
    return ret(ctx, g.ld32(nOut));
}
} // namespace fn_00270ad0

// ===== 0x271638 KernelSin271638 (was 00271638_KernelSin271638.cpp) =====
// 0x271638 KernelSin271638(x, y, iy) (C library, __kernel_sin on soft doubles): x and y are doubles in whole
// registers, the arithmetic is the soft-float library (0x1F76C8 multiply, 0x1F7608 add, 0x1F7660 subtract,
// 0x1F7CF8 to int). |x| < 2^-27 returns x when it truncates to 0. Else with z = x*x, v = z*x and
// r = S2 + z*(S3 + z*(S4 + z*(S5 + z*S6))) (constants at 0x6AC9C0..0x6AC9E0):
// iy == 0: x + v*(S1 + z*r) (S1 at 0x6AC9E8); else x - ((z*(y/2 - v*r) - y) - v*S1') (S1' at 0x6AC9F0).
#include "ps2x_decomp.h"
namespace fn_00271638 {
PS2X_DECOMP(0x271638, KernelSin271638, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint64_t x = reg64(ctx, 4), y = reg64(ctx, 5);
    const uint32_t iy = arg(ctx, 2);
    const auto op = [&](uint32_t fn, uint64_t a, uint64_t b) { // a soft-double library call on whole registers
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    const auto mul = [&](uint64_t a, uint64_t b) { return op(0x1F76C8u, a, b); };
    const auto add = [&](uint64_t a, uint64_t b) { return op(0x1F7608u, a, b); };
    const auto sub = [&](uint64_t a, uint64_t b) { return op(0x1F7660u, a, b); };
    const auto k = [&](uint32_t at) { return g.ld64(at); };
    const int32_t hx = static_cast<int32_t>(static_cast<int64_t>(x) >> 32) & 0x7FFFFFFF;
    if (!(0x3E3FFFFF < hx))
    {
        setReg64(ctx, 4, x);
        call(rdram, ctx, runtime, 0x1F7CF8u);
        if (reg64(ctx, 2) == 0)
        {
            setReg64(ctx, 2, x);
            return retVoid(ctx);
        }
    }
    const uint64_t z = mul(x, x);
    const uint64_t v = mul(z, x);
    uint64_t r = add(mul(z, k(0x6AC9C0u)), k(0x6AC9C8u));
    r = add(mul(z, r), k(0x6AC9D0u));
    r = add(mul(z, r), k(0x6AC9D8u));
    r = add(mul(z, r), k(0x6AC9E0u));
    uint64_t result;
    if (iy == 0)
    {
        const uint64_t t = add(mul(z, r), k(0x6AC9E8u));
        result = add(x, mul(v, t));
    }
    else
    {
        const uint64_t half = mul(y, 0x3FE0000000000000ull);
        const uint64_t inner = sub(half, mul(v, r));
        const uint64_t outer = sub(mul(z, inner), y);
        result = sub(x, sub(outer, mul(v, k(0x6AC9F0u))));
    }
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00271638

// ===== 0x271810 __kernel_cosf (was 00271810___kernel_cosf.cpp) =====
// 0x271810 __kernel_cosf(x, y) (newlib kf_cos.c, with the EE's float math): cos on [-pi/4, pi/4], x in f12, tail
// y in f13. Result in f0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00271810 {
PS2X_DECOMP(0x271810, __kernel_cosf, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const float x = farg(ctx, 0), y = farg(ctx, 1), one = 1.0f, half = 0.5f;
    const uint32_t ix = std::bit_cast<uint32_t>(x) & 0x7FFFFFFFu;
    if (ix < 0x32000000u && cvtws(x) == 0) // |x| < 2^-27 and (int)x == 0
    {
        ctx->f[0] = one;
        return retVoid(ctx);
    }
    const float C1 = fbits(0x3D2AAAABu), C2 = fbits(0xBAB60B61u), C3 = fbits(0x37D00D01u),
                C4 = fbits(0xB493F27Cu), C5 = fbits(0x310F74F6u), C6 = fbits(0xAD47D74Eu);
    const float z = mul_s(x, x);
    float p = add_s(mul_s(z, C6), C5);
    p = add_s(mul_s(z, p), C4);
    p = add_s(mul_s(z, p), C3);
    p = add_s(mul_s(z, p), C2);
    p = add_s(mul_s(z, p), C1);
    const float r = mul_s(z, p);
    if (ix < 0x3E99999Au) // |x| < 0.3
    {
        ctx->f[0] = sub_s(one, sub_s(mul_s(z, half), sub_s(mul_s(z, r), mul_s(x, y))));
        return retVoid(ctx);
    }
    const float qx = fbits(ix > 0x3F480000u ? 0x3E900000u : ix - 0x01000000u); // 0.28125 above 0.78125, else x/4
    const float hz = sub_s(mul_s(z, half), qx), a = sub_s(one, qx);
    ctx->f[0] = sub_s(a, sub_s(hz, sub_s(mul_s(z, r), mul_s(x, y))));
    retVoid(ctx);
}
} // namespace fn_00271810

// ===== 0x271968 KernelRemPio2f (was 00271968_KernelRemPio2f.cpp) =====
// 0x271968 KernelRemPio2f(x, y, e0, nx, prec, ipio2) (C library, fdlibm __kernel_rem_pio2f): the large-argument
// part of RemPio2f. x[0..nx-1] are 8-bit pieces of the argument scaled down by 2^e0; ipio2 is the 2/pi integer table
// (0x6AC4F0). jk = init_jk[prec] (0x6AC9F8: 4, 7, 9, 0), jv = (e0 - 3) / 8 (at least 0), q0 = e0 - 8 (jv + 1).
// f[] gets the table entries as floats, q[i] the products; then the "recompute" step splits q[jz] into 8-bit iq[]
// words, scales by 2^q0 (0x272CF8 scalbnf), takes n = z mod 8 (0x26C4A8 floorf), works out ih from the top word
// (or 0.5 when q0 < 0), complements iq[] when ih > 0 (n + 1, z = 1 - z and the 2^q0 carry when ih is 2), takes more
// terms when z is 0 and the low words are 0, drops zero words, scales q[] back, sums with PIo2 (0x6ACA08) into fq[]
// and folds fq[] into y by prec (0: one float, 1 / 2: two, 3: three after two compensated passes; others: none).
// ih != 0 negates y. Returns n & 7.
// The scratch arrays live in the game's stack frame (iq at +0, f at +0x50, fq at +0xA0, q at +0xF0), so reads past
// what was written (fq[1] when jz is 0 at prec 3, iq[-1] when jz is 0, iq[jk - k] below the frame when looking for
// more terms at prec 3) see the same memory the game sees; z is kept in f20 for the same reason.
// PS2RECOMP-QUIRK: float adds / subtracts / multiplies, cvt.w.s / cvt.s.w (PS2 rules), f0 at exit as in the game.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00271968 {
PS2X_DECOMP(0x271968, KernelRemPio2f, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x210);
    constexpr uint32_t kInitJk = 0x6AC9F8u, kPIo2 = 0x6ACA08u;
    constexpr uint32_t kScalbnf = 0x272CF8u, kFloorf = 0x26C4A8u;
    const uint32_t x = arg(ctx, 0), y = arg(ctx, 1);
    const int32_t e0 = static_cast<int32_t>(arg(ctx, 2)), nx = static_cast<int32_t>(arg(ctx, 3));
    const int32_t prec = static_cast<int32_t>(reg(ctx, 8));
    const uint32_t ipio2 = reg(ctx, 9);
    float &f0 = ctx->f[0];
    const float twon8 = 1.0f / 256.0f, two8 = 256.0f;

    // the stack arrays
    const uint32_t iqBase = stackFrame.at(0), fBase = stackFrame.at(0x50), fqBase = stackFrame.at(0xA0),
                   qBase = stackFrame.at(0xF0);
    auto element = [](uint32_t base, int32_t i) { return base + static_cast<uint32_t>(i) * 4u; };
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto iq = [&](int32_t i) { return static_cast<int32_t>(g.ld32(element(iqBase, i))); };
    auto setIq = [&](int32_t i, int32_t v) { g.st32(element(iqBase, i), static_cast<uint32_t>(v)); };
    auto fArr = [&](int32_t i) { return ldf(element(fBase, i)); };
    auto q = [&](int32_t i) { return ldf(element(qBase, i)); };
    auto fq = [&](int32_t i) { return ldf(element(fqBase, i)); };
    auto xAt = [&](int32_t j) { return ldf(element(x, j)); };
    auto scalbnf = [&](float value, int32_t exponent) {
        ctx->f[12] = value;
        call(rdram, ctx, runtime, kScalbnf, {static_cast<uint32_t>(exponent)});
        return f0;
    };
    // q[i] = sum over j of x[j] * f[jx + i - j]
    const int32_t jx = nx - 1;
    auto product = [&](int32_t i) {
        float fw = 0.0f;
        for (int32_t j = 0; j <= jx; ++j)
        {
            f0 = mul_s(xAt(j), fArr(jx + i - j));
            fw = add_s(fw, f0);
        }
        stf(element(qBase, i), fw);
    };

    const int32_t jk = static_cast<int32_t>(g.ld32(kInitJk + static_cast<uint32_t>(prec) * 4u));
    const int32_t jp = jk;
    int32_t jv = (e0 - 3 > -1 ? e0 - 3 : e0 + 4) >> 3;
    if (jv < 0)
        jv = 0;
    int32_t q0 = e0 - 8 * (jv + 1);
    // the game keeps these in its frame
    g.st32(stackFrame.at(0x140), x);
    g.st32(stackFrame.at(0x144), static_cast<uint32_t>(prec));
    g.st32(stackFrame.at(0x148), ipio2);
    g.st32(stackFrame.at(0x150), prec < 3 ? 1u : 0u);
    g.st32(stackFrame.at(0x154), jk < 0 ? 1u : 0u);

    // f[0 .. jx + jk] from ipio2[jv - jx ..], 0 before the table
    for (int32_t i = 0, j = jv - jx; i <= jx + jk; ++i, ++j)
    {
        if (j < 0)
            g.st32(element(fBase, i), 0);
        else
        {
            f0 = cvtsw(static_cast<int32_t>(g.ld32(element(ipio2, j))));
            stf(element(fBase, i), f0);
        }
    }
    if (jk >= 0)
        for (int32_t i = 0; i <= jk; ++i)
            product(i);

    int32_t jz = jk, n, ih;
    // z lives in f20 like in the game (saved at +0x200, put back at the end): scalbnf saves f20 in its own frame,
    // right below the iq words this function can read past
    stf(stackFrame.at(0x200), ctx->f[20]);
    float &z = ctx->f[20];
    for (;;) // recompute
    {
        z = q(jz);
        for (int32_t i = 0, j = jz; j > 0; ++i, --j)
        {
            f0 = mul_s(z, twon8);
            const float fw = cvtsw(cvtws(f0));
            f0 = sub_s(z, mul_s(fw, two8));
            z = add_s(q(j - 1), fw);
            setIq(i, cvtws(f0));
        }
        z = scalbnf(z, q0);
        ih = 0;
        g.st32(stackFrame.at(0x14C), 0);
        ctx->f[12] = mul_s(z, 0.125f);
        call(rdram, ctx, runtime, kFloorf, {});
        f0 = mul_s(f0, 8.0f);
        z = sub_s(z, f0);
        n = cvtws(z);
        f0 = cvtsw(n);
        z = sub_s(z, f0);
        if (q0 > 0)
        {
            const uint32_t shift = static_cast<uint32_t>(8 - q0) & 31u;
            int32_t top = iq(jz - 1);
            const int32_t i = top >> shift;
            n += i;
            top -= static_cast<int32_t>(static_cast<uint32_t>(i) << shift);
            ih = top >> (static_cast<uint32_t>(7 - q0) & 31u);
            setIq(jz - 1, top);
        }
        else if (q0 == 0)
            ih = iq(jz - 1) >> 8;
        else if (le_s(0.5f, z))
            ih = 2;
        g.st32(stackFrame.at(0x14C), static_cast<uint32_t>(ih));

        if (ih > 0) // q > 0.5
        {
            n += 1;
            bool carry = false;
            for (int32_t i = 0; i < jz; ++i)
            {
                const int32_t j = iq(i);
                if (!carry)
                {
                    if (j != 0)
                    {
                        carry = true;
                        setIq(i, 0x100 - j);
                    }
                }
                else
                    setIq(i, 0xFF - j);
            }
            if (q0 == 1)
                setIq(jz - 1, iq(jz - 1) & 0x7F);
            else if (q0 == 2)
                setIq(jz - 1, iq(jz - 1) & 0x3F);
            if (ih == 2)
            {
                ctx->f[12] = 1.0f;
                z = sub_s(1.0f, z);
                if (carry)
                    z = sub_s(z, scalbnf(1.0f, q0));
            }
        }

        f0 = 0.0f;
        if (!eq_s(z, 0.0f))
            break;
        int32_t j = 0;
        for (int32_t i = jz - 1; i >= jk; --i)
            j |= iq(i);
        if (j != 0)
            break;
        // need more terms
        int32_t k = 1;
        while (iq(jk - k) == 0)
            ++k;
        for (int32_t i = jz + 1; i <= jz + k; ++i)
        {
            f0 = cvtsw(static_cast<int32_t>(g.ld32(element(ipio2, jv + i))));
            stf(element(fBase, jx + i), f0);
            product(i);
        }
        jz += k;
    }

    // chop off zero terms
    if (eq_s(z, 0.0f))
    {
        jz -= 1;
        q0 -= 8;
        while (iq(jz) == 0)
        {
            jz -= 1;
            q0 -= 8;
        }
    }
    else
    {
        z = scalbnf(z, -q0);
        if (le_s(two8, z))
        {
            f0 = mul_s(z, twon8);
            const float fw = cvtsw(cvtws(f0));
            f0 = sub_s(z, mul_s(fw, two8));
            setIq(jz, cvtws(f0));
            jz += 1;
            q0 += 8;
            const int32_t high = cvtws(fw);
            f0 = std::bit_cast<float>(high);
            setIq(jz, high);
        }
        else
        {
            const int32_t low = cvtws(z);
            f0 = std::bit_cast<float>(low);
            setIq(jz, low);
        }
    }
    const uint32_t result = static_cast<uint32_t>(n) & 7u;

    // q[jz .. 0] = iq * 2^q0, 2^(q0 - 8), ...
    float fw = scalbnf(1.0f, q0);
    for (int32_t i = jz; i >= 0; --i)
    {
        f0 = cvtsw(iq(i));
        f0 = mul_s(fw, f0);
        stf(element(qBase, i), f0);
        fw = mul_s(fw, twon8);
    }
    // fq[jz - i] = sum over k of PIo2[k] * q[i + k]
    for (int32_t i = jz; i >= 0; --i)
    {
        fw = 0.0f;
        if (jk >= 0)
            for (int32_t k = 0;;)
            {
                f0 = mul_s(ldf(kPIo2 + static_cast<uint32_t>(k) * 4u), q(i + k));
                fw = add_s(fw, f0);
                ++k;
                if (jp < k || jz - i < k)
                    break;
            }
        stf(element(fqBase, jz - i), fw);
    }

    // fold fq into y
    if (prec == 0)
    {
        fw = 0.0f;
        for (int32_t i = jz; i >= 0; --i)
        {
            f0 = fq(i);
            fw = add_s(fw, f0);
        }
        stf(y, fw);
        if (ih != 0)
        {
            f0 = neg_s(fw);
            stf(y, f0);
        }
    }
    else if (prec == 1 || prec == 2)
    {
        fw = 0.0f;
        const float first = fq(0);
        for (int32_t i = jz; i >= 0; --i)
        {
            f0 = fq(i);
            fw = add_s(fw, f0);
        }
        stf(y, fw);
        if (ih != 0)
        {
            f0 = neg_s(fw);
            stf(y, f0);
        }
        fw = sub_s(first, fw);
        for (int32_t i = 1; i <= jz; ++i)
        {
            f0 = fq(i);
            fw = add_s(fw, f0);
        }
        stf(y + 4u, fw);
        if (ih != 0)
        {
            f0 = neg_s(fw);
            stf(y + 4u, f0);
        }
    }
    else if (prec == 3)
    {
        auto fold = [&](int32_t i) {
            const float low = fq(i - 1);
            float high = fq(i);
            const float sum = add_s(low, high);
            f0 = sub_s(low, sum);
            high = add_s(high, f0);
            stf(element(fqBase, i), high);
            stf(element(fqBase, i - 1), sum);
        };
        for (int32_t i = jz; i > 0; --i)
            fold(i);
        for (int32_t i = jz; i > 1; --i)
            fold(i);
        fw = 0.0f;
        const float first = fq(0), second = fq(1);
        for (int32_t i = jz; i >= 2; --i)
        {
            f0 = fq(i);
            fw = add_s(fw, f0);
        }
        if (ih == 0)
        {
            stf(y + 8u, fw);
            stf(y, first);
            stf(y + 4u, second);
        }
        else
        {
            f0 = neg_s(first);
            stf(y, f0);
            stf(y + 4u, neg_s(second));
            stf(y + 8u, neg_s(fw));
        }
    }
    z = ldf(stackFrame.at(0x200));
    return ret(ctx, result);
}
} // namespace fn_00271968

// ===== 0x2722B8 __kernel_sinf (was 002722b8___kernel_sinf.cpp) =====
// 0x2722B8 __kernel_sinf(x, y, iy) (newlib kf_sin.c, with the EE's float math): sin on [-pi/4, pi/4], x in f12,
// tail y in f13, iy in a0 (0 = y is 0). Result in f0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002722b8 {
PS2X_DECOMP(0x2722B8, __kernel_sinf, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const float x = farg(ctx, 0), y = farg(ctx, 1);
    const uint32_t ix = std::bit_cast<uint32_t>(x) & 0x7FFFFFFFu;
    if (ix < 0x32000000u && cvtws(x) == 0) // |x| < 2^-27 and (int)x == 0
    {
        ctx->f[0] = x;
        return retVoid(ctx);
    }
    const float S1 = fbits(0xBE2AAAABu), S2 = fbits(0x3C088889u), S3 = fbits(0xB9500D01u),
                S4 = fbits(0x3638EF1Bu), S5 = fbits(0xB2D72F34u), S6 = fbits(0x2F2EC9D3u);
    const float z = mul_s(x, x);
    const float v = mul_s(z, x);
    const float r = add_s(mul_s(z, add_s(mul_s(z, add_s(mul_s(z, add_s(mul_s(z, S6), S5)), S4)), S3)), S2);
    if (reg64(ctx, 4) == 0)
        ctx->f[0] = add_s(x, mul_s(v, add_s(mul_s(z, r), S1)));
    else
        ctx->f[0] = sub_s(x, sub_s(sub_s(mul_s(z, sub_s(mul_s(y, fbits(0x3F000000u)), mul_s(v, r))), y), mul_s(v, S1)));
    retVoid(ctx);
}
} // namespace fn_002722b8

// ===== 0x2723C0 KernelTanf (was 002723c0_KernelTanf.cpp) =====
// 0x2723C0 KernelTanf(x f12, y f13, iy a0) (C library, fdlibm __kernel_tanf): tan of x + y on [-pi/4, pi/4],
// or -1 / tan when iy is -1. Tiny |x| (below 2^-28) returns x, -1 / x, or 1 / fabsf(x) (0x26C488) for x = 0 with
// iy = -1. From 0.6744 up, x is folded to pi/4 - |x| (y likewise, kept low part). The odd polynomial uses the
// thirteen constants at 0x6ACA58 (T[0] first, T[1]..T[12] at +4..+0x30). Leaves v0 as the game does.
// PS2RECOMP-QUIRK: all of it in add.s / sub.s / mul.s / div.s / cvt.w.s / cvt.s.w (PS2 float rules, no denormals).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_002723c0 {
PS2X_DECOMP(0x2723C0, KernelTanf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    uint64_t ra;
    std::memcpy(&ra, &ctx->r[31], 8);
    g.st64(stackFrame.at(0), ra); // sd ra
    const int32_t iy = static_cast<int32_t>(arg(ctx, 0));
    const uint32_t hx = std::bit_cast<uint32_t>(ctx->f[12]), ix = hx & 0x7FFFFFFFu;
    constexpr uint32_t kT = 0x6ACA58u;
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7], &f8 = ctx->f[8], &f9 = ctx->f[9], &f10 = ctx->f[10], &f11 = ctx->f[11];
    float &x = ctx->f[12], &y = ctx->f[13], &f14 = ctx->f[14], &f15 = ctx->f[15];

    if (ix < 0x31800000u)
    {
        f0 = std::bit_cast<float>(cvtws(x));
        if (std::bit_cast<int32_t>(f0) == 0)
        {
            if ((static_cast<uint32_t>(iy + 1) | ix) == 0)
            {
                call(rdram, ctx, runtime, 0x26C488u, {}); // fabsf(x)
                f1 = 1.0f;
                f0 = div_s(f1, f0);
                return retVoid(ctx);
            }
            setReg(ctx, 2, 1);
            if (iy == 1)
                f0 = x;
            else
            {
                f0 = -1.0f;
                f0 = div_s(f0, x);
            }
            return retVoid(ctx);
        }
    }
    if (ix >= 0x3F2CA140u)
    {
        if (static_cast<int32_t>(hx) < 0)
        {
            x = neg_s(x);
            y = neg_s(y);
        }
        f0 = fbits(0x3F490FDAu); // pi/4
        f1 = fbits(0x33222168u); // its low part
        f14 = sub_s(f0, x);
        f11 = sub_s(f1, y);
        y = 0.0f;
        x = add_s(f14, f11);
    }
    f14 = mul_s(x, x); // z
    f9 = ldf(kT);
    f4 = ldf(kT + 0x30u);
    f11 = mul_s(f14, f14); // w
    f5 = ldf(kT + 0x2Cu);
    f6 = ldf(kT + 0x28u);
    f15 = mul_s(f14, x); // s
    f2 = ldf(kT + 0x24u);
    f4 = mul_s(f11, f4);
    f3 = ldf(kT + 0x20u);
    f5 = mul_s(f11, f5);
    f0 = ldf(kT + 0x1Cu);
    f7 = ldf(kT + 0x18u);
    f9 = mul_s(f9, f15);
    f6 = add_s(f6, f4);
    f1 = ldf(kT + 0x14u);
    f2 = add_s(f2, f5);
    f4 = ldf(kT + 0x10u);
    f5 = ldf(kT + 0xCu);
    f6 = mul_s(f11, f6);
    f8 = ldf(kT + 8u);
    f2 = mul_s(f11, f2);
    f10 = ldf(kT + 4u);
    f3 = add_s(f3, f6);
    f0 = add_s(f0, f2);
    f3 = mul_s(f11, f3);
    f0 = mul_s(f11, f0);
    f7 = add_s(f7, f3);
    f1 = add_s(f1, f0);
    f7 = mul_s(f11, f7);
    f1 = mul_s(f11, f1);
    f4 = add_s(f4, f7);
    f5 = add_s(f5, f1);
    f4 = mul_s(f11, f4);
    f5 = mul_s(f11, f5);
    f8 = add_s(f8, f4);
    f3 = add_s(f10, f5);
    f4 = mul_s(f14, f8);
    f0 = add_s(f3, f4);
    f0 = mul_s(f15, f0);
    f0 = add_s(f0, y);
    f0 = mul_s(f14, f0);
    f3 = add_s(y, f0);
    f3 = add_s(f3, f9); // r
    f11 = add_s(x, f3); // w = x + r

    if (ix >= 0x3F2CA140u)
    {
        f4 = cvtsw(iy);
        const uint32_t sign = (static_cast<uint32_t>(static_cast<int32_t>(hx) >> 30)) & 2u;
        f0 = mul_s(f11, f11);
        f1 = add_s(f11, f4);
        setReg(ctx, 2, 1u - sign);
        f2 = cvtsw(static_cast<int32_t>(1u - sign));
        f0 = div_s(f0, f1);
        f0 = sub_s(f0, f3);
        f0 = sub_s(x, f0);
        f0 = add_s(f0, f0);
        f0 = sub_s(f4, f0);
        f0 = mul_s(f2, f0);
        return retVoid(ctx);
    }
    setReg(ctx, 2, 1);
    f0 = f11;
    if (iy == 1)
        return retVoid(ctx);
    // -1 / (x + r), with the high parts split off
    f14 = std::bit_cast<float>(std::bit_cast<uint32_t>(f11) & 0xFFFFF000u);
    f1 = sub_s(f14, x);
    f0 = -1.0f;
    f0 = div_s(f0, f11);
    f4 = sub_s(f3, f1);
    const uint32_t a = std::bit_cast<uint32_t>(f0), t = a & 0xFFFFF000u;
    f0 = std::bit_cast<float>(t);
    f1 = mul_s(f0, f14);
    f0 = 1.0f;
    f15 = add_s(f1, f0);
    f1 = std::bit_cast<float>(t);
    f0 = mul_s(f1, f4);
    f1 = std::bit_cast<float>(a);
    f0 = add_s(f15, f0);
    f0 = mul_s(f1, f0);
    f1 = std::bit_cast<float>(t);
    f0 = add_s(f1, f0);
    setReg(ctx, 2, 0xFFFFF000u);
    setReg(ctx, 4, a);
    setReg(ctx, 3, t);
    retVoid(ctx);
}
} // namespace fn_002723c0

// ===== 0x272660 fabs (was 00272660_fabs.cpp) =====
// 0x272660 fabs(x): the double x (a 64-bit register) with its sign bit cleared. newlib's (soft-float doubles).
#include "ps2x_decomp.h"
namespace fn_00272660 {
PS2X_DECOMP(0x272660, fabs, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4) & 0x7FFFFFFFFFFFFFFFull);
    retVoid(ctx);
}
} // namespace fn_00272660

// ===== 0x272698 finite (was 00272698_finite.cpp) =====
// 0x272698 finite(x): 1 when the double x (64 bits in a0) is neither infinite nor a NaN, else 0 (newlib's, from the
// bits).
#include "ps2x_decomp.h"
namespace fn_00272698 {
PS2X_DECOMP(0x272698, finite, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t hi = static_cast<uint32_t>(reg64(ctx, 4) >> 32);
    ret(ctx, ((hi & 0x7FFFFFFFu) + 0x80100000u) >> 31);
}
} // namespace fn_00272698

// ===== 0x2726B8 Floor (was 002726b8_Floor.cpp) =====
// 0x2726B8 Floor(x) (newlib floor, double in a0, soft-float): fdlibm's s_floor.c on the bit pattern. "huge + x > 0"
// (the inexact raise) is done as the game does it, with the soft-float add (0x1F7608, huge = 1e300 at 0x6ACB48) and
// compare (0x1F7BF0); x = inf / nan gives x + x (0x1F7608). Returns the double in v0.
#include "ps2x_decomp.h"
namespace fn_002726b8 {
PS2X_DECOMP(0x2726B8, Floor, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    int32_t high = static_cast<int32_t>(x >> 32);
    uint32_t low = static_cast<uint32_t>(x);
    const int32_t exponent = ((high >> 20) & 0x7FF) - 0x3FF;
    // huge + x > 0 with the game's soft-float helpers (a0 = x, a1 = huge, then a0 = sum, a1 = 0)
    auto inexact = [&] {
        setReg64(ctx, 4, x);
        setReg64(ctx, 5, g.ld64(0x6ACB48u));
        call(rdram, ctx, runtime, 0x1F7608u);
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg64(ctx, 5, 0);
        call(rdram, ctx, runtime, 0x1F7BF0u);
        return static_cast<int64_t>(reg64(ctx, 2)) > 0;
    };
    auto result = [&] {
        setReg64(ctx, 2, (static_cast<uint64_t>(static_cast<uint32_t>(high)) << 32) | low);
        ctx->pc = reg(ctx, 31);
    };
    auto unchanged = [&] {
        setReg64(ctx, 2, x);
        ctx->pc = reg(ctx, 31);
    };
    if (exponent < 20)
    {
        if (exponent < 0)
        {
            if (inexact())
            {
                if (high >= 0)
                    high = 0, low = 0;
                else if (((static_cast<uint32_t>(high) & 0x7FFFFFFFu) | low) != 0)
                    high = static_cast<int32_t>(0xBFF00000u), low = 0;
            }
            return result();
        }
        const uint32_t mask = 0x000FFFFFu >> exponent;
        if (((static_cast<uint32_t>(high) & mask) | low) == 0)
            return unchanged();
        if (inexact())
        {
            if (high < 0)
                high += 0x00100000 >> exponent;
            high &= static_cast<int32_t>(~mask);
            low = 0;
        }
        return result();
    }
    if (exponent > 51)
    {
        if (exponent == 0x400) // inf or nan
        {
            setReg64(ctx, 4, x);
            setReg64(ctx, 5, x);
            call(rdram, ctx, runtime, 0x1F7608u);
            ctx->pc = reg(ctx, 31);
            return;
        }
        return unchanged();
    }
    const uint32_t mask = 0xFFFFFFFFu >> (exponent - 20);
    if ((low & mask) == 0)
        return unchanged();
    if (inexact())
    {
        if (high < 0)
        {
            if (exponent == 20)
                high += 1;
            else
            {
                const uint32_t sum = low + (1u << (52 - exponent));
                if (sum < low)
                    high += 1;
                low = sum;
            }
        }
        low &= ~mask;
    }
    return result();
}
} // namespace fn_002726b8

// ===== 0x272890 isnan (was 00272890_isnan.cpp) =====
// 0x272890 isnan(x): 1 when the double x (a 64-bit register) is a NaN, else 0. newlib's.
#include "ps2x_decomp.h"
namespace fn_00272890 {
PS2X_DECOMP(0x272890, isnan, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 4);
    const uint32_t lo = static_cast<uint32_t>(x), hi = static_cast<uint32_t>(x >> 32);
    const uint32_t t = (hi & 0x7FFFFFFFu) | ((lo | (0u - lo)) >> 31);
    ret(ctx, (0x7FF00000u - t) >> 31);
}
} // namespace fn_00272890

// ===== 0x2728C8 CallWithMember8Twice (was 002728c8_CallWithMember8Twice.cpp) =====
// 0x2728C8 CallWithMember8Twice(obj): v = the doubleword at obj+8; 0x1F7BF0(v, v). Returns 0.
#include "ps2x_decomp.h"
namespace fn_002728c8 {
PS2X_DECOMP(0x2728C8, CallWithMember8Twice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t value = g.ld64(arg(ctx, 0) + 8u);
    setReg64(ctx, 4, value);
    setReg64(ctx, 5, value);
    call(rdram, ctx, runtime, 0x1F7BF0u);
    ret(ctx, 0);
}
} // namespace fn_002728c8

// ===== 0x2728F0 Rint (was 002728f0_Rint.cpp) =====
// 0x2728F0 Rint(x) (newlib rint, double in a0, soft-float): fdlibm's s_rint.c on the bit pattern. Rounding is
// done as the game does it, w = TWO52[sign] + x, w - TWO52[sign], with the soft-float add (0x1F7608) and
// subtract (0x1F7660); TWO52 = {2^52, -2^52} at 0x6ACB60. x = inf / nan gives x + x. Returns the double in v0.
#include "ps2x_decomp.h"
namespace fn_002728f0 {
PS2X_DECOMP(0x2728F0, Rint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    uint32_t high = static_cast<uint32_t>(x >> 32);
    uint32_t low = static_cast<uint32_t>(x);
    const uint32_t sign = high >> 31;
    const int32_t exponent = ((static_cast<int32_t>(high) >> 20) & 0x7FF) - 0x3FF;
    const uint64_t two52 = g.ld64(0x6ACB60u + sign * 8u);

    auto add = [&](uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, 0x1F7608u);
        return reg64(ctx, 2);
    };
    auto subtract = [&](uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, 0x1F7660u);
        return reg64(ctx, 2);
    };
    auto done = [&](uint64_t value) {
        setReg64(ctx, 2, value);
        ctx->pc = reg(ctx, 31);
    };
    auto words = [](uint32_t hi, uint32_t lo) { return (static_cast<uint64_t>(hi) << 32) | lo; };

    if (exponent < 20)
    {
        if (exponent < 0)
        {
            if (((high & 0x7FFFFFFFu) | low) == 0)
                return done(x); // +-0
            // keep a sticky bit of the fraction so that halfway cases round right; only the high word changes
            uint32_t sticky = low | (high & 0x000FFFFFu);
            high &= 0xFFFE0000u;
            high |= ((sticky | (0u - sticky)) >> 12) & 0x80000u;
            const uint64_t t = subtract(add(two52, words(high, low)), two52);
            const uint32_t tHigh = static_cast<uint32_t>(t >> 32);
            return done(words((tHigh & 0x7FFFFFFFu) | (sign << 31), static_cast<uint32_t>(t)));
        }
        uint32_t mask = 0x000FFFFFu >> exponent;
        if (((high & mask) | low) == 0)
            return done(x); // already integral
        mask >>= 1;
        if (((high & mask) | low) != 0)
        {
            if (exponent == 19)
                low = 0x40000000u;
            else
                high = (high & ~mask) | (0x20000u >> exponent);
        }
    }
    else if (exponent > 51)
    {
        if (exponent == 0x400)
            return done(add(x, x)); // inf or nan
        return done(x);             // already integral
    }
    else
    {
        uint32_t mask = 0xFFFFFFFFu >> (exponent - 20);
        if ((low & mask) == 0)
            return done(x); // already integral
        mask >>= 1;
        if ((low & mask) != 0)
            low = (low & ~mask) | (0x40000000u >> (exponent - 20));
    }
    return done(subtract(add(two52, words(high, low)), two52));
}
} // namespace fn_002728f0

// ===== 0x272AF0 Scalbn272AF0 (was 00272af0_Scalbn272AF0.cpp) =====
// 0x272AF0 Scalbn272AF0(x, n): newlib's scalbn for doubles (x in a0 as its 64 bits): x * 2^n by moving the
// exponent, with denormal x first scaled by 2^54 (0x1F76C8 = the soft-float multiply), +/-0 and Inf / NaN given
// back (NaN / Inf as x + x through 0x1F7608), overflow as copysign(huge, x) * huge and underflow as
// copysign(tiny, x) * tiny (0x272E58 = copysign; huge / tiny at 0x6ACB98 / 0x6ACB90), and results that end up
// denormal built with 2^-54 more and multiplied by 2^-54.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00272af0 {
namespace
{
uint64_t softCall(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t fn, uint64_t a, uint64_t b)
{
    ps2x_decomp::setReg64(ctx, 4, a);
    ps2x_decomp::setReg64(ctx, 5, b);
    ps2x_decomp::call(rdram, ctx, runtime, fn, {});
    return ps2x_decomp::reg64(ctx, 2);
}
} // namespace

PS2X_DECOMP(0x272AF0, Scalbn272AF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint64_t x = reg64(ctx, 4);
    const int32_t n = static_cast<int32_t>(arg(ctx, 1));
    Frame frame(ctx, 0x30);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 17));
    const uint32_t mul = 0x1F76C8u, add = 0x1F7608u, copysign = 0x272E58u;
    const uint64_t tiny = g.ld64(0x6ACB90u), huge = g.ld64(0x6ACB98u);
    uint32_t hx = static_cast<uint32_t>(x >> 32);
    const uint32_t lx = static_cast<uint32_t>(x);
    int32_t k = static_cast<int32_t>((hx & 0x7FF00000u) >> 20);
    if (k == 0)
    {
        if (((hx & 0x7FFFFFFFu) | lx) == 0)
        {
            setReg64(ctx, 2, x); // +/-0
            return retVoid(ctx);
        }
        x = softCall(rdram, ctx, runtime, mul, x, 0x4350000000000000ull); // * 2^54
        hx = static_cast<uint32_t>(x >> 32);
        k = static_cast<int32_t>((hx & 0x7FF00000u) >> 20) - 54;
        if (n < -50000)
        {
            softCall(rdram, ctx, runtime, mul, x, tiny); // underflow
            return retVoid(ctx);
        }
    }
    if (k == 0x7FF)
    {
        softCall(rdram, ctx, runtime, add, x, x); // NaN or Inf
        return retVoid(ctx);
    }
    k += n;
    if (k > 0x7FE)
    {
        softCall(rdram, ctx, runtime, mul, softCall(rdram, ctx, runtime, copysign, huge, x), huge); // overflow
        return retVoid(ctx);
    }
    if (k > 0)
    {
        setReg64(ctx, 2, (x & 0xFFFFFFFFull) | static_cast<uint64_t>((hx & 0x800FFFFFu) | (static_cast<uint32_t>(k) << 20)) << 32);
        return retVoid(ctx);
    }
    if (k <= -54)
    {
        if (n > 50000)
            softCall(rdram, ctx, runtime, mul, softCall(rdram, ctx, runtime, copysign, huge, x), huge); // overflow
        else
            softCall(rdram, ctx, runtime, mul, softCall(rdram, ctx, runtime, copysign, tiny, x), tiny); // underflow
        return retVoid(ctx);
    }
    k += 54; // denormal result
    const uint64_t scaled = (x & 0xFFFFFFFFull) | static_cast<uint64_t>((hx & 0x800FFFFFu) | (static_cast<uint32_t>(k) << 20)) << 32;
    softCall(rdram, ctx, runtime, mul, scaled, 0x3C90000000000000ull); // * 2^-54
    retVoid(ctx);
}
} // namespace fn_00272af0

// ===== 0x272CA8 finitef (was 00272ca8_finitef.cpp) =====
// 0x272CA8 finitef(x in f12): 1 when x is neither infinite nor a NaN, else 0 (newlib's, from the bits).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00272ca8 {
PS2X_DECOMP(0x272CA8, finitef, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    uint32_t bits;
    std::memcpy(&bits, &ctx->f[12], 4);
    ret(ctx, ((bits & 0x7FFFFFFFu) + 0x80800000u) >> 31);
}
} // namespace fn_00272ca8

// ===== 0x272CD0 isnanf (was 00272cd0_isnanf.cpp) =====
// 0x272CD0 isnanf(x in f12): 1 when x is a NaN, else 0 (newlib's __isnanf, from the bits).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00272cd0 {
PS2X_DECOMP(0x272CD0, isnanf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    uint32_t bits;
    std::memcpy(&bits, &ctx->f[12], 4);
    ret(ctx, (0x7F800000u - (bits & 0x7FFFFFFFu)) >> 31);
}
} // namespace fn_00272cd0

// ===== 0x272CF8 Scalbnf272CF8 (was 00272cf8_Scalbnf272CF8.cpp) =====
// 0x272CF8 Scalbnf272CF8(x, n) (newlib s_scalbnf): x * 2^n by moving the exponent bits. Zero gives itself, Inf /
// NaN x + x, a denormal is first scaled by 2^25 (and n below -50000 then gives 1e-30 * x), an exponent past the
// top gives copysignf(1e30, x) * 1e30 (0x272EA0), one below the bottom 1e-30 * copysignf(1e-30, x) (or the
// overflow answer when n is above 50000), a result that becomes denormal is built 25 up and scaled by 2^-25.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00272cf8 {
PS2X_DECOMP(0x272CF8, Scalbnf272CF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    const float savedF20 = ctx->f[20];
    g.stf(frame.at(0x10), savedF20);
    const int32_t n = static_cast<int32_t>(arg(ctx, 0));
    uint32_t ix = asBits(farg(ctx, 0));
    const float tiny = fbits(0x0DA24260u), huge = fbits(0x7149F2CAu);
    int32_t k = static_cast<int32_t>(ix & 0x7F800000u) >> 23;
    if (k == 0)
    {
        if ((ix & 0x7FFFFFFFu) == 0) // +-0
        {
            ctx->f[0] = asFloat(ix);
            return ret(ctx, 0);
        }
        const float scaled = mul_s(asFloat(ix), fbits(0x4C000000u)); // 2^25
        ctx->f[1] = scaled;
        ix = asBits(scaled);
        k = (static_cast<int32_t>(ix & 0x7F800000u) >> 23) - 25;
        if (n < -50000) // underflow
        {
            ctx->f[0] = mul_s(scaled, tiny);
            return ret(ctx, 1);
        }
    }
    if (k == 0xFF) // Inf or NaN
    {
        ctx->f[2] = asFloat(ix);
        ctx->f[0] = add_s(asFloat(ix), asFloat(ix));
        return ret(ctx, 0xFFu);
    }
    k += n;
    // copysignf(big or small, x) * the same
    auto saturate = [&](float magnitude, uint32_t v0)
    {
        ctx->f[20] = magnitude;
        ctx->f[12] = magnitude;
        ctx->f[13] = asFloat(ix);
        setReg(ctx, 2, v0);
        setReg(ctx, 5, ix);
        setReg(ctx, 6, ix);
        setReg(ctx, 3, static_cast<uint32_t>(k));
        call(rdram, ctx, runtime, 0x272EA0u, {});
        ctx->f[0] = mul_s(ctx->f[0], magnitude);
        const uint32_t v0After = reg(ctx, 2);
        ctx->f[20] = savedF20;
        return ret(ctx, v0After);
    };
    if (!(k < 0xFF))
        return saturate(huge, 0);
    const uint32_t kept = ix & 0x807FFFFFu;
    if (k > 0)
    {
        ctx->f[0] = asFloat(kept | (static_cast<uint32_t>(k) << 23));
        return ret(ctx, kept);
    }
    if (k < -24)
    {
        const bool over = 50000 < n; // n so big that k + n wrapped
        return saturate(over ? huge : tiny, over ? 1u : 0u);
    }
    ctx->f[1] = asFloat(kept | (static_cast<uint32_t>(k + 25) << 23));
    ctx->f[0] = mul_s(ctx->f[1], fbits(0x33000000u)); // 2^-25
    return ret(ctx, kept);
}
} // namespace fn_00272cf8

// ===== 0x272E58 copysign (was 00272e58_copysign.cpp) =====
// 0x272E58 copysign(x, y): the double x (a 64-bit register) with the sign bit of the double y. newlib's.
#include "ps2x_decomp.h"
namespace fn_00272e58 {
PS2X_DECOMP(0x272E58, copysign, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 4), y = reg64(ctx, 5);
    setReg64(ctx, 2, (x & 0x7FFFFFFFFFFFFFFFull) | (y & 0x8000000000000000ull));
    retVoid(ctx);
}
} // namespace fn_00272e58

// ===== 0x272EA0 Copysignf (was 00272ea0_Copysignf.cpp) =====
// 0x272EA0 Copysignf(x f12, y f13): x with the sign of y (bit operations only), in f0.
#include "ps2x_decomp.h"
namespace fn_00272ea0 {
PS2X_DECOMP(0x272EA0, Copysignf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    uint32_t x, y;
    std::memcpy(&x, &ctx->f[12], 4);
    std::memcpy(&y, &ctx->f[13], 4);
    const uint32_t result = (x & 0x7FFFFFFFu) | (y & 0x80000000u);
    setReg(ctx, 4, 0x80000000u);
    setReg(ctx, 3, y & 0x80000000u);
    setReg(ctx, 2, 0x7FFFFFFFu);
    setReg(ctx, 5, result);
    std::memcpy(&ctx->f[0], &result, 4);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00272ea0
