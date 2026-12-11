// 0x1C09B8 RebuildSpriteList(obj): rebuilds the sprite quads of a menu object. The old quads in the list at +0x318
// (by +4) are freed (OperatorDelete 0x2022E0), then every node of the list +0x314 {count, head, tail; nodes {item,
// next, prev}} is unlinked and freed. The set named by the +0x260-th 0x1C-byte entry of 0x3394D8 is looked up
// (FindByName2CPlus24 0x18B850 in [0x338ACC]); for each item of its list (+4, by +4) a 0x50-byte quad is allocated
// (0x2023C0, 2): centre +0x40 / +0x44 from the item's unsigned +0x24 / +0x28, +0x48 / +0x4C copied from +0x2C / +0x30,
// and four corner pairs (x then y, each pair also copied to the next 8 bytes) half the size from the 8-byte entry
// +0x30 of 0x3396B8 around it. Unless +0x2C8 is set, ScalePairs_1C0738 scales it by 512 / the entry's +4. Each quad is
// added at the tail of +0x314 in a new 12-byte node (0x202160) and counted. Returns the new count (0 if the set is
// missing, 0x340000 if it has no items: what v0 holds then).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1C09B8, RebuildSpriteList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const int saves[10][2] = {{19, 0x60}, {17, 0x80}, {18, 0x70}, {20, 0x50}, {21, 0x40},
                              {22, 0x30}, {23, 0x20}, {30, 0x10}, {31, 0x0}, {16, 0x90}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xA0u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0xA0u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto toFloat = [](uint32_t v) { // an unsigned int as the game converts it
        if (static_cast<int32_t>(v) >= 0)
            return cvtsw(static_cast<int32_t>(v));
        const float h = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1u)));
        return add_s(h, h);
    };
    constexpr uint32_t kDelete = 0x2022E0u, kNames = 0x3394D8u, kSizes = 0x3396B8u;
    const uint32_t list = obj + 0x314u; // {count, head, tail}

    for (uint32_t q = g.ld32(obj + 0x318u); q != 0; q = g.ld32(q + 4u))
    {
        args({g.ld32(q)});
        callAt(kDelete);
    }
    while (g.ld32(list + 4u) != 0)
    {
        const uint32_t node = g.ld32(list + 4u);
        setReg(ctx, 4, node);
        if (node == 0)
            break;
        const uint32_t prev = g.ld32(node + 8u);
        g.st32(prev != 0 ? prev + 4u : list + 4u, g.ld32(node + 4u));
        const uint32_t next = g.ld32(node + 4u);
        g.st32(next != 0 ? next + 8u : list + 8u, g.ld32(node + 8u));
        callAt(kDelete);
        g.st32(list, g.ld32(list) - 1u);
    }

    // the named set
    const uint32_t entry = mult(g.ld32(obj + 0x260u), 0x1Cu) + kNames;
    args({g.ld32(0x338ACCu), g.ld32(entry), entry});
    const uint32_t set = callAt(0x18B850u); // FindByName2CPlus24
    if (set == 0)
        return finish(0u);
    uint32_t it = g.ld32(set + 4u);
    if (it == 0)
        return finish(0x340000u);
    // PS2RECOMP-QUIRK: cvt.s.w / add.s / sub.s / mul.s / div.s with host float rules
    uint32_t count = 0;
    do
    {
        const uint32_t item = g.ld32(it);
        args({0x50u, 2u});
        const uint32_t quad = callAt(0x2023C0u);
        g.stf(quad + 0x40u, toFloat(g.ld32(item + 0x24u)));
        const float cy = toFloat(g.ld32(item + 0x28u));
        g.stf(quad + 0x44u, cy);
        const float cx = g.ldf(quad + 0x40u);
        g.st32(quad + 0x48u, g.ld32(item + 0x2Cu));
        const uint32_t size = g.ld32(item + 0x30u);
        g.st32(quad + 0x4Cu, size);
        const float hh = mul_s(g.ldf(kSizes + 4u + size * 8u), 0.5f);
        const float hw = mul_s(g.ldf(kSizes + size * 8u), 0.5f);
        const float top = sub_s(cy, hh), right = add_s(cx, hw), left = sub_s(cx, hw), bottom = add_s(cy, hh);
        const std::pair<uint32_t, float> corners[16] = {
            {0x24u, top}, {0x30u, right}, {0x10u, left}, {0x34u, bottom}, {0x8u, left}, {0x0u, left},
            {0xCu, bottom}, {0x4u, bottom}, {0x18u, left}, {0x1Cu, top}, {0x14u, top}, {0x28u, right},
            {0x20u, right}, {0x2Cu, top}, {0x38u, right}, {0x3Cu, bottom}};
        for (const auto &c : corners)
            g.stf(quad + c.first, c.second);
        for (uint32_t k = 0; k < 4u; ++k) // each pair again in the next 8 bytes
        {
            const uint32_t at = quad + 0x10u * k;
            const uint32_t x = g.ld32(at), y = g.ld32(at + 4u);
            g.st32(at + 8u, x);
            g.st32(at + 0xCu, y);
        }
        setReg(ctx, 5, quad + 0x40u);
        setReg(ctx, 6, ~0u);
        if (g.ld32(obj + 0x2C8u) == 0)
        {
            const uint32_t off = mult(g.ld32(obj + 0x260u), 0x1Cu);
            ctx->f[0] = 512.0f;
            // PS2RECOMP-QUIRK: div.s by a zero entry
            ctx->f[12] = div_s(512.0f, g.ldf(off + kNames + 4u));
            args({obj, quad});
            callAt(0x1C0738u); // ScalePairs_1C0738
        }
        args({0xCu});
        const uint32_t node = callAt(0x202160u);
        g.st32(node, quad);
        g.st32(node + 4u, 0u);
        g.st32(node + 8u, g.ld32(list + 8u));
        if (g.ld32(list + 8u) != 0)
            g.st32(g.ld32(list + 8u) + 4u, node);
        if (g.ld32(list + 4u) == 0)
            g.st32(list + 4u, node);
        g.st32(list + 8u, node);
        count = g.ld32(obj + 0x314u) + 1u;
        g.st32(obj + 0x314u, count);
        it = g.ld32(it + 4u);
    } while (it != 0);
    return finish(count);
}
