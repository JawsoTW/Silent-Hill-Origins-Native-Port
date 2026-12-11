// 0x1DB638 ApplyAnimation_1DB638(): for the current animation state 0x1DCC38() (none: returns 0) applies its
// channels through each target's method +0x3C (target, target + 0x4C). First the +4 bone channels (from the list
// *(+0x14) when +0x38 is set, else the list +0x18[+0x34]) onto the poses *(+0x2C)[i], noting whether a pose's +4
// word changed; then the +0 extra channels (list *(+8), else +0xC[+0x30]): kind +0x2C 1 takes its value from
// *(+0x24)[i], kind 2 too and also writes *(+0x28)[i] to the target + *(+0x24) + 0x4C. Returns 1 when a pose changed.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DB638, ApplyAnimation_1DB638, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t changed = 0;
    const uint32_t state = call(rdram, ctx, runtime, 0x1DCC38u, {});
    if (state == 0)
    {
        ret(ctx, 0);
        return;
    }
    auto apply = [&](uint32_t to, uint32_t target)
    {
        const uint32_t value = target + 0x4Cu;
        if (value == 0 || to == 0)
            return;
        call(rdram, ctx, runtime, g.ld32(target + 0x3Cu), {to, value});
    };
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(state + 4u)); ++i)
    {
        uint32_t target;
        if (g.ld32(state + 0x38u) != 0)
            target = g.ld32((i << 2) + g.ld32(state + 0x14u));
        else
        {
            const uint32_t list = g.ld32(state + 0x18u + (g.ld32(state + 0x34u) << 2));
            setReg(ctx, 4, (i << 2) + list);
            target = g.ld32((i << 2) + list);
        }
        setReg(ctx, 5, target + 0x4Cu);
        if (target == 0)
            continue;
        const uint32_t pose = g.ld32((i << 2) + g.ld32(state + 0x2Cu));
        if (target + 0x4Cu == 0)
            continue;
        const uint32_t before = g.ld32(pose + 4u);
        call(rdram, ctx, runtime, g.ld32(target + 0x3Cu), {pose, target + 0x4Cu});
        if ((before ^ g.ld32(pose + 4u)) != 0)
            changed = 1;
    }
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(state)); ++i)
    {
        const uint32_t at = i << 2;
        setReg(ctx, 6, at);
        uint32_t target;
        if (g.ld32(state + 0x38u) != 0)
            target = g.ld32(at + g.ld32(state + 8u));
        else
        {
            const uint32_t list = g.ld32(state + 0xCu + (g.ld32(state + 0x30u) << 2));
            setReg(ctx, 4, at + list);
            target = g.ld32(at + list);
        }
        if (target == 0)
            continue;
        const uint32_t kind = g.ld32(target + 0x2Cu);
        if (kind != 1u && kind != 2u)
            continue;
        {
            const uint32_t from = g.ld32(at + g.ld32(state + 0x24u));
            setReg(ctx, 4, from);
            setReg(ctx, 5, target + 0x4Cu);
            apply(from, target);
        }
        if (kind == 2u)
        {
            const uint32_t value = target + (g.ld32(target + 0x24u) + 0x4Cu);
            const uint32_t from = g.ld32(at + g.ld32(state + 0x28u));
            setReg(ctx, 4, from);
            setReg(ctx, 5, value);
            if (value != 0 && from != 0)
                call(rdram, ctx, runtime, g.ld32(target + 0x3Cu), {from, value});
        }
    }
    ret(ctx, changed);
}
