// 0x19F9F0 FireAnimSounds(anim, target): the other half of FireAnimEvents (0x19F830). For each key of the current
// clip (anim+0x804's table at +8, 0x98 bytes each, picked by anim+0x80C; keys at +0x88, count +0x70, 0x40 bytes)
// whose time (+0) falls in the window from +0x820 to +0x81C (time <= end && (start < time || end < start)), builds
// a 0x4C-byte request on the stack: position +0x2C..+0x34, the key's +4..+0x1C (with -1 preset at +0x10 and zeros
// around), two flag bits of +0x20, +0x24 / +0x28, and flags from anim+0x83C bits 7 / 13 / 14 (1 / 4 / 8) and 0x16
// when +0x28 is 1 and anim+0x838 has 0x100. It goes to target's virtual at vtable(+0x34)+0x194, this adjusted by
// the short at +0x190. Leaves lo / hi from the clip mult and f0 as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x19F9F0, FireAnimSounds, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t anim = arg(ctx, 0), target = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t req = frame.at(0);
    const int saves[6][2] = {{16, 0xA0}, {17, 0x90}, {18, 0x80}, {19, 0x70}, {20, 0x60}, {31, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };

    setReg(ctx, 6, 0x98u);
    const int64_t p = static_cast<int64_t>(static_cast<int32_t>(g.ld32(anim + 0x80Cu))) * 0x98;
    ctx->lo = sext(static_cast<uint32_t>(p));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
    const uint32_t table = g.ld32(g.ld32(anim + 0x804u) + 8u);
    const uint32_t clip = table + static_cast<uint32_t>(p);
    if (static_cast<int32_t>(g.ld32(clip + 0x70u)) <= 0)
        return finish(table);

    // PS2RECOMP-QUIRK: c.le.s / c.lt.s with host float rules
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(clip + 0x70u)); ++i)
    {
        const uint32_t key = g.ld32(clip + 0x88u) + (i << 6);
        const float end = g.ldf(anim + 0x81Cu), time = g.ldf(key);
        if (!le_s(time, end))
            continue;
        const float start = g.ldf(anim + 0x820u);
        ctx->f[0] = start;
        if (!lt_s(start, time) && !lt_s(end, start))
            continue;
        for (uint32_t o : {0xCu, 0x14u, 0x18u, 0x1Cu, 0x20u, 0x28u, 0x24u, 0x2Cu, 0x30u, 0x40u, 0x44u, 0x48u})
            g.st32(req + o, 0u);
        g.stf(req + 0x10u, -1.0f);
        for (const auto &cp : {std::pair{0x0u, 0x2Cu}, {0x4u, 0x30u}, {0x8u, 0x34u}, {0xCu, 0x4u}, {0x14u, 0xCu},
                               {0x10u, 0x8u}, {0x18u, 0x10u}, {0x1Cu, 0x14u}, {0x20u, 0x18u}, {0x28u, 0x1Cu}})
            g.st32(req + cp.first, g.ld32(key + cp.second));
        ctx->f[0] = g.ldf(key + 0x18u);
        const uint32_t bits = g.ld32(key + 0x20u);
        g.st32(req + 0x2Cu, bits & 1u);
        g.st32(req + 0x30u, (bits >> 1) & 1u);
        g.st32(req + 0x44u, g.ld32(key + 0x28u));
        g.st32(req + 0x40u, g.ld32(key + 0x24u));
        if ((g.ld32(anim + 0x83Cu) >> 7) & 1u)
            g.st32(req + 0x48u, 1u);
        if ((g.ld32(anim + 0x83Cu) >> 13) & 1u)
            g.st32(req + 0x48u, g.ld32(req + 0x48u) | 4u);
        if ((g.ld32(anim + 0x83Cu) >> 14) & 1u)
            g.st32(req + 0x48u, g.ld32(req + 0x48u) | 8u);
        if (g.ld32(req + 0x44u) == 1u && (g.ld32(anim + 0x838u) & 0x100u) != 0)
            g.st32(req + 0x48u, g.ld32(req + 0x48u) | 0x16u);
        const uint32_t vtable = g.ld32(target + 0x34u);
        const uint32_t self = target + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x190u))));
        setReg(ctx, 5, req);
        setReg(ctx, 4, self);
        call(rdram, ctx, runtime, g.ld32(vtable + 0x194u), {});
    }
    finish(0u); // the loop's last slt
}
