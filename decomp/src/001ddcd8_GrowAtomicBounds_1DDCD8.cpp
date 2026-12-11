// 0x1DDCD8 GrowAtomicBounds(atomic, box): grows a box {first, min *, max *} by an atomic's bounding spheres. Nothing
// without the atomic, its geometry (+0x18), its frame (+4) or the geometry's plug-in data (GetPluginCounter 0x21B3A8).
// With a skin (GetPluginSlot67E6E8 0x282E70) every bone sphere (count +0x2C, entries {bone, radius} at +0x30) is moved
// by the bone's matrix (GetField0C_282F10, 64 bytes a bone, position +0x30) and the frame's LTM (RwFrameGetLTM
// 0x226528, ModuleHook8 0x24EBA8); without, the one sphere (+0x1C centre, +0x28 radius). The sphere's corners
// (centre -/+ radius) set min and max when the box is still empty (first, which is then cleared), else widen them.
// Returns the atomic (0 without one).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1DDCD8, GrowAtomicBounds, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t atomic = arg(ctx, 0), box = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    const uint32_t sp = frame.at(0);
    const int saves[7][2] = {{16, 0xB0}, {20, 0x70}, {17, 0xA0}, {18, 0x90}, {19, 0x80}, {21, 0x60}, {31, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0xC0u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0xC0u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 12u; k += 4u)
            g.st32(to + k, g.ld32(from + k));
    };
    // the corner at c: sets min and max of an empty box, else widens them (f0 the last compared max / min value)
    const auto add = [&](uint32_t c) {
        if (g.ld32(box) != 0)
        {
            copy12(g.ld32(box + 4u), c);
            copy12(g.ld32(box + 8u), c);
            g.st32(box, 0u);
            return;
        }
        for (uint32_t k = 0; k < 12u; k += 4u)
        {
            const float v = g.ldf(c + k), m = g.ldf(g.ld32(box + 4u) + k);
            ctx->f[0] = m;
            if (lt_s(v, m))
                g.stf(g.ld32(box + 4u) + k, v);
        }
        for (uint32_t k = 0; k < 12u; k += 4u)
        {
            const float v = g.ldf(c + k), m = g.ldf(g.ld32(box + 8u) + k);
            ctx->f[0] = m;
            if (lt_s(m, v))
                g.stf(g.ld32(box + 8u) + k, v);
        }
    };
    // the sphere at centre (moved into sp+0x20) with radius r: lower corner sp+0x20, upper at up
    // PS2RECOMP-QUIRK: add.s / sub.s / c.lt.s with host float rules
    const auto sphere = [&](uint32_t up, float r, bool reloadRadius, uint32_t radiusAt) {
        copy12(up, sp + 0x20u);
        const auto rad = [&]() { return reloadRadius ? g.ldf(radiusAt) : r; };
        g.stf(sp + 0x20u, sub_s(g.ldf(sp + 0x20u), rad()));
        g.stf(sp + 0x24u, sub_s(g.ldf(sp + 0x24u), rad()));
        g.stf(sp + 0x28u, sub_s(g.ldf(sp + 0x28u), rad()));
        g.stf(up, add_s(g.ldf(up), rad()));
        g.stf(up + 4u, add_s(g.ldf(up + 4u), rad()));
        const float z = add_s(g.ldf(up + 8u), rad());
        g.stf(up + 8u, z);
        ctx->f[0] = reloadRadius ? rad() : z; // the last value loaded into f0
        add(sp + 0x20u);
        add(up);
    };

    if (atomic == 0)
        return finish(0u);
    const uint32_t geometry = g.ld32(atomic + 0x18u), node = g.ld32(atomic + 4u);
    args({geometry});
    const uint32_t data = callAt(0x21B3A8u); // GetPluginCounter
    if (geometry == 0 || node == 0 || data == 0)
        return finish(atomic);
    args({geometry});
    const uint32_t skin = callAt(0x282E70u); // GetPluginSlot67E6E8
    if (skin != 0)
    {
        args({skin});
        const uint32_t bones = callAt(0x282F10u); // GetField0C_282F10
        args({node});
        const uint32_t ltm = callAt(0x226528u); // RwFrameGetLTM
        for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(data + 0x2Cu)); ++i)
        {
            const uint32_t e = g.ld32(data + 0x30u) + i * 8u;
            const float r = g.ldf(e + 4u);
            args({sp + 0x20u, bones + (g.ld32(e) << 6) + 0x30u, ltm});
            callAt(0x24EBA8u); // ModuleHook8
            sphere(sp + 0x30u, r, false, 0u);
        }
        return finish(atomic);
    }
    args({node});
    const uint32_t ltm = callAt(0x226528u);
    args({sp + 0x20u, data + 0x1Cu, ltm});
    callAt(0x24EBA8u);
    sphere(sp + 0x40u, 0.0f, true, data + 0x28u);
    return finish(atomic);
}
