// 0x1F2680 BeginMaterialPass(obj): writes the GS setup for drawing one object into the packet at *0x6B412C and
// returns 1. The pass mode *0x33E970 (0-4, a jump table at 0x6A2010) with the flag *(obj->+0x2C->+8) picks the
// colour matrix (0: rows {255 or 127.5 (flag), same, 1, 255}; 3: four 0x80 words; else *0x33E978) and whether the
// texture state is set up (modes 0-2; 1, 2 and 4 with the flag and 3 without it end at once, returning 1; another
// mode keeps the caller's s8 for that). The transform is *0x33E974, else an identity on the stack (whose word +0xC
// only gets bits 0x20003 or-ed in and +0x1C/+0x2C/+0x3C are what the stack holds); 0 colour matrix -> the transform.
// Texture state (obj+0x40 -> texture, its raster at +0): 0x246A20(texture->+0); *0x6B4134 = raster format (+0x23
// low nibble) 1 or 5; a new raster is bound (0x246AF8(raster, 0), bit 0x10 of *0x6B3510) and remembered at
// *0x6B4138; the filter bits 0x1E0 of *0x6B34F8 from texture+0x50 (6/5/4/3/2 -> 0x160/0xC0/0x120/0x80/0x60), the wrap
// words of *0x6B34F0 from its nibbles 0xF00 / 0xF000 (3 -> 1 / 4); bit 0 of *0x6B34D0 = *0x6B4134.
// Then (room checked by 0x22EF58(0, 9) and (0, 0x12)) the packet: a tag and the two matrices, VU constants with the
// colour (obj+0x44..0x47 bytes as floats, scaled 1/255, or 0x3B011B50 for bit 0x10; alpha always that), the
// position (obj->+0x3C xyz * 255.00002 and obj+0x1C), the blend mode (obj+0x28 & 7, plus 8 by *0x6B3560 /
// *0x6B3564) with the qword pair 0x5C1030/40 or 0x5C1010/20, the alpha-test qword 0x5C0F90 (updated with
// obj+0x29), the texture register writes (or zeros), the frame register (obj->+4->+0x18[mode], when it changed;
// *0x6B3554) and the unpack of obj->+0x30's buffer, whose use counts (+0x18 under di/ei, +0x1C) go up: the first
// use is set up by 0x22E5F8. obj+0x2B = the mode byte.
// PS2RECOMP-QUIRK: mul.s rounds to nearest here (upper_fpu.h); the EE chops.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1F2680, BeginMaterialPass, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x160);
    const uint32_t obj = arg(ctx, 0);
    constexpr uint32_t kMode = 0x33E970u, kTransform = 0x33E974u, kColourMatrix = 0x33E978u;
    constexpr uint32_t kPacket = 0x6B412Cu, kIsFormat15 = 0x6B4134u, kBoundRaster = 0x6B4138u;
    constexpr uint32_t kTex0 = 0x6B34D0u, kWrap = 0x6B34F0u, kFilter = 0x6B34F8u, kFlags = 0x6B3510u;
    auto st128 = [&](uint32_t addr, uint64_t lo, uint64_t hi) {
        addr &= ~0xFu;
        if (PS2Runtime::isSpecialAddress(addr))
            runtime->Store128(rdram, ctx, addr, _mm_set_epi64x(static_cast<int64_t>(hi), static_cast<int64_t>(lo)));
        else
        {
            std::memcpy(rdram + (ps2xRamOff9711(addr)), &lo, 8);
            std::memcpy(rdram + (ps2xRamOff9711(addr + 8u)), &hi, 8);
        }
    };
    uint32_t out = 0;
    auto emit = [&](uint64_t lo, uint64_t hi) {
        st128(out, lo, hi);
        out += 0x10u;
    };
    auto copy = [&](uint32_t from) { // lq / sq
        from &= ~0xFu;
        emit(g.ld64(from), g.ld64(from + 8u));
    };
    auto setFlag = [&](uint32_t addr, uint64_t bit, bool on) {
        const uint64_t v = g.ld64(addr);
        g.st64(addr, on ? v | bit : v & ~bit);
    };

    const uint32_t mode = g.ld32(kMode);
    const uint32_t flagAt = g.ld32(g.ld32(obj + 0x2Cu) + 8u);
    const uint32_t flag = g.ld32(flagAt);
    setReg(ctx, 5, flagAt); // a1 / a2 as the game leaves them for the calls below
    setReg(ctx, 6, mode);
    uint32_t transform = g.ld32(kTransform);
    uint32_t colourMatrix = g.ld32(kColourMatrix);
    bool texture = reg(ctx, 30) != 0; // s8: kept from the caller for a mode past the table
    switch (mode)
    {
    case 0:
    {
        const float half = flag != 0 ? fbits(0x42FF0000u) : fbits(0x437F0000u); // 127.5 / 255
        ctx->f[0] = half;
        ctx->f[1] = 1.0f;
        g.stf(frame.at(0x4C), 255.0f);
        g.stf(frame.at(0x48), 1.0f);
        g.stf(frame.at(0x40), half);
        g.stf(frame.at(0x44), half);
        texture = true;
        colourMatrix = frame.at(0x40);
        break;
    }
    case 1:
    case 2:
        if (flag != 0)
            return ret(ctx, 1);
        texture = true;
        break;
    case 3:
        if (flag != 0)
            return ret(ctx, 1);
        texture = false;
        for (uint32_t o : {0x8Cu, 0x80u, 0x84u, 0x88u})
            g.st32(frame.at(o), 0x80u);
        colourMatrix = frame.at(0x80);
        break;
    case 4:
        if (flag != 0)
            return ret(ctx, 1);
        texture = false;
        break;
    default:
        break;
    }
    if (transform == 0)
    {
        transform = frame.at(0);
        ctx->f[1] = 1.0f;
        ctx->f[0] = 0.0f;
        const uint32_t word = g.ld32(frame.at(0xC)) | 0x20003u;
        g.stf(frame.at(0x14), 1.0f);
        g.stf(frame.at(0), 1.0f);
        g.st32(frame.at(0xC), word);
        for (uint32_t o : {0x10u, 0x4u, 0x24u, 0x20u, 0x34u, 0x30u, 0x8u, 0x28u})
            g.stf(frame.at(o), 0.0f);
        g.stf(frame.at(0x38), 1.0f);
        g.stf(frame.at(0x18), 0.0f);
    }
    if (colourMatrix == 0)
        colourMatrix = transform;

    if (texture)
    {
        if (const uint32_t tex = g.ld32(obj + 0x40u))
            call(rdram, ctx, runtime, 0x246A20u, {g.ld32(tex)});
        const uint32_t tex = g.ld32(obj + 0x40u);
        const uint32_t raster = tex != 0 ? g.ld32(tex) : 0u;
        g.st32(kIsFormat15, 0);
        if (raster != 0)
        {
            const uint32_t format = g.ld8(raster + 0x23u) & 0xFu;
            g.st32(kIsFormat15, format == 1 || format == 5 ? 1u : 0u);
        }
        if (raster != g.ld32(kBoundRaster))
        {
            if (raster != 0)
            {
                setFlag(kFlags, 0x10u, true);
                call(rdram, ctx, runtime, 0x246AF8u, {raster, 0u});
            }
            else
                setFlag(kFlags, 0x10u, false);
            g.st32(kBoundRaster, raster);
            if (tex != 0)
            {
                uint64_t filter = g.ld64(kFilter) & ~0x1E0ull;
                switch (g.ld8(tex + 0x50u))
                {
                case 6: filter |= 0x160u; break;
                case 5: filter |= 0xC0u; break;
                case 4: filter |= 0x120u; break;
                case 3: filter |= 0x80u; break;
                case 2: filter |= 0x60u; break;
                default: break;
                }
                g.st64(kFilter, filter);
                g.st64(kWrap, 0);
                if (((g.ld32(tex + 0x50u) & 0xF00u) >> 8) == 3)
                    g.st64(kWrap, 1);
                if (((g.ld32(tex + 0x50u) & 0xF000u) >> 12) == 3)
                    g.st64(kWrap, g.ld64(kWrap) | 4u);
            }
        }
        setFlag(kTex0, 1u, g.ld32(kIsFormat15) != 0);
    }

    call(rdram, ctx, runtime, 0x22EF58u, {0u, 9u});
    out = g.ld32(kPacket);
    emit(0x10000008u, 0x6C0803BC01000404ull); // the two matrices
    for (uint32_t o = 0; o < 0x40u; o += 0x10u)
        copy(transform + o);
    for (uint32_t o = 0; o < 0x40u; o += 0x10u)
        copy(colourMatrix + o);
    g.st32(kPacket, out);
    call(rdram, ctx, runtime, 0x22EF58u, {0u, 0x12u});
    out = g.ld32(kPacket);
    emit(0x1000000Fu, 0);
    emit(0, 0x6C0103FA01000404ull);
    const bool translucent = g.ld8(obj + 0x47u) != 0xFFu;
    g.st32(0x6B413Cu, translucent ? 1u : 0u);
    setFlag(kFlags, 0x40u, translucent || g.ld32(kIsFormat15) != 0);
    {
        constexpr uint32_t kAlphaTest = 0x5C0F90u;
        const uint64_t ref = static_cast<uint64_t>((g.ld32(kFlags) | g.ld8(obj + 0x29u)) & 0x7FFu) << 47;
        const uint64_t lo = (g.ld64(kAlphaTest) & 0xFC007FFFFFFFFFFFull) | ref, hi = g.ld64(kAlphaTest + 8u);
        st128(kAlphaTest, lo, hi);
        emit(lo, hi);
    }
    emit(0, 0x6C0103FB01000404ull);
    // the colour, as four floats
    const float scale = (g.ld64(kFlags) & 0x10u) != 0 ? fbits(0x3B011B50u) : fbits(0x3B808081u);
    {
        const float r = cvtsw(g.ld8(obj + 0x44u)), gr = cvtsw(g.ld8(obj + 0x45u)), b = cvtsw(g.ld8(obj + 0x46u));
        const float a = cvtsw(g.ld8(obj + 0x47u));
        const float alphaScale = fbits(0x3B011B50u);
        const float fa = mul_s(a, alphaScale), fg = mul_s(gr, scale), fb = mul_s(b, scale), fr = mul_s(r, scale);
        emit(std::bit_cast<uint32_t>(fr) | static_cast<uint64_t>(std::bit_cast<uint32_t>(fg)) << 32,
             std::bit_cast<uint32_t>(fb) | static_cast<uint64_t>(std::bit_cast<uint32_t>(fa)) << 32);
        ctx->f[7] = fr;
    }
    emit(0, 0x6C0103FC01000404ull);
    {
        const uint32_t pos = g.ld32(obj + 0x3Cu);
        const float k = fbits(0x437F0001u);
        ctx->f[4] = k;
        ctx->f[3] = g.ldf(pos + 8u);
        ctx->f[2] = g.ldf(pos);
        ctx->f[1] = g.ldf(pos + 4u);
        ctx->f[0] = g.ldf(obj + 0x1Cu);
        const float y = mul_s(ctx->f[1], k), z = mul_s(ctx->f[3], k), x = mul_s(ctx->f[2], k);
        ctx->f[6] = z;
        ctx->f[5] = x;
        emit(std::bit_cast<uint32_t>(x) | static_cast<uint64_t>(std::bit_cast<uint32_t>(y)) << 32,
             std::bit_cast<uint32_t>(z) | static_cast<uint64_t>(std::bit_cast<uint32_t>(ctx->f[0])) << 32);
    }
    uint32_t blend = g.ld8(obj + 0x28u) & 7u;
    emit(0, 0x6C0303FD01000404ull);
    g.st32(kPacket, out);
    const bool add = blend & 4u;
    if ((g.ld32(0x6B3560u) != 0 && !add) || (g.ld32(0x6B3564u) != 0 && add))
    {
        blend |= 8u;
        copy(0x5C1030u);
        copy(0x5C1040u);
    }
    else
    {
        copy(0x5C1010u);
        copy(0x5C1020u);
    }
    g.st32(0x6B3558u, g.ld32(0x6B4140u) == 3 ? 0x20u : 0u);
    emit(blend, static_cast<uint64_t>(g.ld32(0x6B355Cu)) << 32 | g.ld32(0x6B3558u));
    if (texture && g.ld32(obj + 0x40u) != 0)
    {
        emit(0, 0x5000000400000000ull);
        emit(0x1000000000008003ull, 0xEu);
        emit(g.ld64(kTex0), 0x47u);
        emit(g.ld64(kFilter), 0x14u);
        emit(g.ld64(kWrap), 8u);
    }
    else if (texture)
    {
        emit(0, 0);
        emit(0, 0);
        emit(0, 0x5000000200000000ull);
        emit(0x1000000000008001ull, 0xEu);
        emit(g.ld64(kTex0), 0x47u);
    }
    else
        for (int i = 0; i < 5; ++i)
            emit(0, 0);
    g.st32(kPacket, out);

    const uint8_t modeByte = g.ld8(kMode);
    g.st8(obj + 0x2Bu, modeByte);
    const uint32_t frameReg = g.ld32(g.ld32(g.ld32(obj + 4u) + 0x18u) + modeByte * 4u);
    if (frameReg != g.ld32(0x6B3554u))
    {
        emit(static_cast<uint64_t>(frameReg) << 32 | 0x50000000u, 0);
        g.st32(kPacket, out);
        g.st32(0x6B3554u, frameReg);
    }
    const uint32_t buffer = g.ld32(g.ld32(obj + 0x30u));
    const uint32_t uses = buffer + 0x18u;
    emit(static_cast<uint64_t>(g.ld32(uses + 8u)) << 32 | 0x50000000u,
         static_cast<uint64_t>(g.ld32(g.ld32(obj + 4u) + 0x14u) | 0x2000000u) << 32 | 0x3000000u);
    g.st32(kPacket, out);
    ctx->cop0_status &= ~0x10000u; // di
    g.st32(uses, g.ld32(uses) + 1u);
    ctx->cop0_status |= 0x10000u; // ei
    const uint32_t refs = g.ld32(uses + 4u) + 1u;
    g.st32(uses + 4u, refs);
    if (refs == 1)
        call(rdram, ctx, runtime, 0x22E5F8u, {uses, buffer, 0x3000000u, 0x2000000u, 0x50000000u, uses});
    ret(ctx, 1);
}
