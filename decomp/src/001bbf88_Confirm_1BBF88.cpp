// 0x1BBF88 Confirm_1BBF88(menu): takes the selected item (+0x320 into the list *(+0x2DC), node +0 = item, +4 = next),
// gets its entry 0x206DE0(item, 0) and asks 0x18F840(*0x338B2C, &item); plays the sound 0x6B4468 when that agrees,
// else 0x6B43C0, through 0x1FF460({sound, 0}) unless it is the one already playing (*0x701A70) or empty. Then
// 0x1BBC00(menu, entry) and the entry is freed (0x2022E0) when there is one.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BBF88, Confirm_1BBF88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    Frame f(ctx, 0x70);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0x60u), q[0]); // the prologue's saves, which the callees see next to the item and the request
        g.st64(f.at(0x68u), q[1]);
        g.st64(f.at(0x50u), q[2]);
        g.st64(f.at(0x58u), q[3]);
        g.st64(f.at(0x40u), q[4]);
        g.st64(f.at(0x48u), q[5]);
        g.st64(f.at(0x30u), q[6]);
        g.st64(f.at(0x38u), q[7]);
        g.st64(f.at(0x20u), reg64(ctx, 31));
    }
    uint32_t node = g.ld32(g.ld32(menu + 0x2DCu) + 4u);
    if (node != 0)
    {
        const uint32_t sel = g.ld32(menu + 0x320u);
        for (uint32_t i = 0; i != sel; ++i)
        {
            node = g.ld32(node + 4u);
            if (node == 0)
                break;
        }
    }
    const uint32_t item = g.ld32(node);
    const uint32_t pick = f.at(0x10u);
    g.st32(pick, item);
    const uint32_t entry = call(rdram, ctx, runtime, 0x206DE0u, {item, 0});
    const uint32_t sound = g.ld32(call(rdram, ctx, runtime, 0x18F840u, {g.ld32(0x338B2Cu), pick}) != 0 ? 0x6B4468u : 0x6B43C0u);
    const uint32_t playing = g.ld32(0x701A70u);
    setReg(ctx, 2, 0x6B0000u);
    setReg(ctx, 3, playing);
    if (sound != playing && g.ld32(sound) != 0)
    {
        g.st32(f.at(0), sound);
        g.st32(f.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {f.at(0)});
    }
    call(rdram, ctx, runtime, 0x1BBC00u, {menu, entry});
    if (entry != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {entry});
    retVoid(ctx);
}
