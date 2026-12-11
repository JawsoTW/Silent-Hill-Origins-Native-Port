// 0x267A68 CreateTextureFromDesc(desc): builds an object from a creation record. obj = 0x249108(); obj+0x2C / +0x30
// = desc+0 / +4; r = 0x304B30(0x304878(obj), 0, raster = 0x308980(), 0); t = 0x304A18(r, raster+0 word, 0, 0); up to
// 10 pairs from desc+8 (stopping at a zero first word): 0x3083D0(t, a, b). By the kind at desc+0x58: 1-2:
// 0x3086D0(t, +0x5C, +0x60, +0x64); 3-5: 0x3085F8(t, same); 6: 0x3087A0(t, +0x5C, +0x60); otherwise an error
// {0x131, 0x24A120(0)} is reported with 0x24A068(&error). Then t = 0x308858(0x304A18(0x304360(r), raster+0, 0, 0),
// +0x68); 0x308888(t, the pair at *(desc+0x6C)); 0x3088E8 chained for slots 1..5 with desc+0x70..+0x80. Returns obj.
// 0xA0-byte frame: the error record at +0, ra at +0x10, s7..s0 at +0x20..+0x90.
#include "ps2x_decomp.h"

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
