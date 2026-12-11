// 0x256670 BuildGeometryMesh(geom): makes the geometry's mesh once (geom+0x54 set: geom). mesh = 0x258838(triangle
// count +0x10) (none: 0). With materials (+0x24 > 0), three scratch arrays of that many words come from the engine's
// malloc (0x730FC8+0x108) (tags 0x10006, 0x10503, 0x10503) and collect the distinct textures, rasters (texture+0) and
// material +8 words met; each triangle (+0x2C, 8 bytes: u16 a, b, c, material) is added with 0x2589E0(mesh,
// material = 0x2581A0(geom+0x20, its index), a, b, c, index, its texture's slot, its raster's slot; the +8 word's slot
// on the stack). The arrays are freed (+0x10C). 0x25B698(mesh, geom+8 & 1) finishes it: stored at geom+0x54 and geom
// returned, or the mesh is destroyed (0x258930) and 0 returned.
// 0xC0-byte frame: the 5th argument at +0, distinct-texture count +0x10, mesh +0x14, ra +0x20, fp +0x30, s7..s0
// +0x40..+0xB0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x256670, BuildGeometryMesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint64_t geom64 = reg64(ctx, 4);
    const uint32_t geom = static_cast<uint32_t>(geom64);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t s[18]; // s0-s7, then fp
    std::memcpy(s, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(s + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xB0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xB8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x30u), s[16]);
    g.st64(f.at(0x38u), s[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x20u), ra);
    const auto finish = [&](uint64_t v0) {
        std::memcpy(&ctx->r[16], s, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], s + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    setReg64(ctx, 19, geom64);
    setReg(ctx, 23, 0);
    setReg(ctx, 30, 0);
    g.st32(sp + 0x10u, 0);
    if (g.ld32(geom + 0x54u) != 0)
    {
        finish(geom64);
        return;
    }
    call(rdram, ctx, runtime, 0x258838u, {g.ld32(geom + 0x10u)});
    g.st32(sp + 0x14u, reg(ctx, 2));
    if (reg64(ctx, 2) == 0)
    {
        finish(0);
        return;
    }
    const int32_t materials = static_cast<int32_t>(g.ld32(geom + 0x24u));
    if (materials > 0)
    {
        const uint32_t bytes = static_cast<uint32_t>(materials) << 2;
        const auto alloc = [&](uint32_t tag) {
            call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {bytes, tag});
            return reg64(ctx, 2);
        };
        setReg(ctx, 18, 0);
        const uint64_t textures = alloc(0x10006u), rasters = alloc(0x10503u), words = alloc(0x10503u);
        const uint32_t tex = static_cast<uint32_t>(textures), ras = static_cast<uint32_t>(rasters),
                       wrd = static_cast<uint32_t>(words);
        uint32_t nRasters = 0, nWords = 0; // fp, s7 (16-bit counts; the texture count lives at sp+0x10)
        // the slot of v in a list of n (n when it is not there yet: then it is added)
        const auto slotOf = [&](uint32_t list, uint32_t n, uint32_t v) {
            uint32_t k = 0;
            if (n != 0 && g.ld32(list) != v)
            {
                do
                    k = (k + 1u) & 0xFFFFu;
                while (k < n && g.ld32(list + (k << 2)) != v);
            }
            return k;
        };
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(geom + 0x10u)); ++i)
        {
            const uint32_t tri = g.ld32(geom + 0x2Cu) + static_cast<uint32_t>(i) * 8u;
            setReg(ctx, 18, static_cast<uint32_t>(i) + 1u);
            setReg(ctx, 16, tri);
            call(rdram, ctx, runtime, 0x2581A0u, {geom + 0x20u, g.ld16(tri + 6u)});
            const uint64_t material = reg64(ctx, 2);
            const uint32_t mat = static_cast<uint32_t>(material);
            const uint32_t texture = g.ld32(mat);
            const uint32_t nTextures = g.ld32(sp + 0x10u);
            const uint32_t texSlot = slotOf(tex, nTextures, texture);
            if (texSlot == nTextures)
            {
                g.st32(sp + 0x10u, (texSlot + 1u) & 0xFFFFu);
                g.st32(tex + (texSlot << 2), texture);
            }
            const uint32_t raster = texture != 0 ? g.ld32(texture) : 0u;
            const uint32_t rasSlot = slotOf(ras, nRasters, raster);
            if (rasSlot == nRasters)
            {
                nRasters = (rasSlot + 1u) & 0xFFFFu;
                g.st32(ras + (rasSlot << 2), raster);
            }
            const uint32_t word = g.ld32(mat + 8u);
            const uint32_t wordSlot = slotOf(wrd, nWords, word);
            if (wordSlot == nWords)
            {
                nWords = (wordSlot + 1u) & 0xFFFFu;
                g.st32(wrd + (wordSlot << 2), word);
            }
            setReg(ctx, 30, nRasters);
            setReg(ctx, 23, nWords);
            setReg(ctx, 17, raster);
            g.st32(sp, wordSlot);
            setReg64(ctx, 5, material);
            setReg(ctx, 6, g.ld16(tri));
            setReg(ctx, 7, g.ld16(tri + 2u));
            setReg(ctx, 8, g.ld16(tri + 4u));
            setReg(ctx, 9, g.ld16(tri + 6u));
            setReg(ctx, 10, texSlot);
            setReg(ctx, 11, rasSlot);
            setReg(ctx, 4, g.ld32(sp + 0x14u));
            call(rdram, ctx, runtime, 0x2589E0u);
        }
        for (const uint64_t list : {textures, rasters, words})
        {
            setReg64(ctx, 4, list);
            call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu));
        }
    }
    call(rdram, ctx, runtime, 0x25B698u, {g.ld32(sp + 0x14u), g.ld32(geom + 8u) & 1u});
    const uint64_t done = reg64(ctx, 2);
    if (done != 0)
    {
        g.st32(geom + 0x54u, static_cast<uint32_t>(done));
        finish(geom64);
        return;
    }
    call(rdram, ctx, runtime, 0x258930u, {g.ld32(sp + 0x14u)});
    finish(0);
}
