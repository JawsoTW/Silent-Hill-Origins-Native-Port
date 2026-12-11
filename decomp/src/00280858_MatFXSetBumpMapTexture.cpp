// 0x280858 MatFXSetBumpMapTexture(material, texture): sets the bump texture of the material's bump-map effect (the
// first of the two 0x40-byte effect slots at material + gp[-0x77E8] whose +0x20 type is 1; slot 0 is taken as
// null when none is). The slot's old bump texture (+8) and bumped texture (+4) are destroyed (0x22ADD0); +0x10 is
// cleared only along with the bumped one. With no texture, +0x10 = 1 / the height (+0xC) of the material
// texture's raster and the material is returned. Otherwise the texture is kept (+8, its refcount +0x54 grows);
// when its raster, or the material texture's raster, has no height the material is returned. The bumped
// texture's name is the two names (texture + 0x10) interleaved a character at a time (the material
// texture's first, at most 30 characters); it is looked up in the current dictionary (0x22B070, then 0x22AFD8)
// and used (refcount + 1) when found, else built by 0x2818F0(material texture, texture) (0 returned when that
// fails) and added to the dictionary (0x22AF48). Then +0x10 = 1 / the bumped raster's height; returns the material.
// PS2RECOMP-QUIRK: 1.0 / cvt.s.w(height) with div.s (f0 / f1 left as in the game).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x280858, MatFXSetBumpMapTexture, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the bumped texture's name at +0, the two name cursors at +0x20 / +0x24
    const uint32_t material = arg(ctx, 0), texture = arg(ctx, 1);
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x40, 20}, {0x70, 17}, {0x80, 16}, {0x60, 18}, {0x50, 19}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x30, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x30, 31, false);
        return ret(ctx, value);
    };
    setReg(ctx, 20, material);
    setReg(ctx, 17, texture);
    auto setScale = [&](uint32_t slot, uint32_t bumped) { // slot + 0x10 = 1 / the raster's height
        ctx->f[1] = cvtsw(static_cast<int32_t>(g.ld32(g.ld32(bumped) + 0xCu)));
        ctx->f[0] = div_s(1.0f, ctx->f[1]);
        g.st32(slot + 0x10u, std::bit_cast<uint32_t>(ctx->f[0]));
    };

    const uint32_t effects = g.ld32(material + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t slot = 0;
    for (uint32_t i = 0; i < 2u; ++i)
        if (g.ld32(effects + i * 0x40u + 0x20u) == 1)
        {
            slot = effects + i * 0x40u;
            break;
        }
    setReg(ctx, 18, slot);
    setReg(ctx, 5, effects); // the search leaves a1 / a2 for the destroys
    setReg(ctx, 6, 1);
    if (const uint32_t old = g.ld32(slot + 8u); old != 0)
    {
        call(rdram, ctx, runtime, 0x22ADD0u, {old});
        g.st32(slot + 8u, 0);
    }
    if (const uint32_t old = g.ld32(slot + 4u); old != 0)
    {
        call(rdram, ctx, runtime, 0x22ADD0u, {old});
        g.st32(slot + 4u, 0);
        g.st32(slot + 0x10u, 0); // the game clears it only here
    }
    if (texture == 0)
    {
        setScale(slot, g.ld32(material));
        return finish(material);
    }

    g.st32(texture + 0x54u, g.ld32(texture + 0x54u) + 1u);
    g.st32(slot + 8u, texture);
    const uint32_t base = g.ld32(material);
    setReg(ctx, 19, base);
    if (g.ld32(g.ld32(texture) + 0xCu) == 0)
        return finish(material);
    if (base != 0 && g.ld32(g.ld32(base) + 0xCu) == 0)
        return finish(material);

    const uint32_t name = stackFrame.at(0), firstAt = stackFrame.at(0x20), secondAt = stackFrame.at(0x24);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x20}); // memset
    g.st32(firstAt, (base != 0 ? base : texture) + 0x10u);
    g.st32(secondAt, texture + 0x10u);
    uint32_t out = name, a1 = reg(ctx, 5), count = 0;
    uint64_t a0;
    std::memcpy(&a0, &ctx->r[4], 8);
    for (;;)
    {
        if (count >= 30u)
            break;
        a1 = out;
        if (g.ld8(g.ld32(firstAt)) == 0 && g.ld8(g.ld32(secondAt)) == 0)
            break;
        uint32_t from = g.ld32(firstAt);
        uint8_t c = g.ld8(from);
        a0 = c;
        if (c != 0)
        {
            g.st8(out, c);
            g.st32(firstAt, from + 1u);
            ++out;
            a1 = out;
            ++count;
        }
        from = g.ld32(secondAt);
        c = g.ld8(from);
        a0 = c;
        if (c != 0)
        {
            g.st8(a1, c);
            g.st32(secondAt, from + 1u);
            ++out;
            ++count;
        }
    }
    g.st8(out, 0);
    // the loop's registers are left in a0-a3 / t0 / t1
    std::memcpy(&ctx->r[4], &a0, 8);
    setReg(ctx, 5, a1);
    setReg(ctx, 6, firstAt);
    setReg(ctx, 7, out);
    setReg(ctx, 8, count);
    setReg(ctx, 9, firstAt);
    const uint32_t dictionary = call(rdram, ctx, runtime, 0x22B070u, {});
    setReg(ctx, 16, dictionary);
    g.st32(slot + 4u, 0);
    if (dictionary != 0)
        g.st32(slot + 4u, call(rdram, ctx, runtime, 0x22AFD8u, {dictionary, name}));
    if (const uint32_t found = g.ld32(slot + 4u); found != 0)
        g.st32(found + 0x54u, g.ld32(found + 0x54u) + 1u);
    else
    {
        const uint32_t bumped = call(rdram, ctx, runtime, 0x2818F0u, {base, texture});
        g.st32(slot + 4u, bumped);
        if (bumped == 0)
            return finish(0);
        if (dictionary != 0)
            call(rdram, ctx, runtime, 0x22AF48u, {dictionary, bumped});
    }
    setScale(slot, g.ld32(slot + 4u));
    return finish(material);
}
