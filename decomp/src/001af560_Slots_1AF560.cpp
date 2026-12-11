// 0x1AF560 Slots_1AF560(init): init makes the six slots *0x33916C (0x202220(0x18)) filled by 0x1F1158() unless they
// exist; exit releases each set slot (0x1F0F90(slot, 3)), frees the array (0x202350) and clears *0x33916C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF560, Slots_1AF560, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kSlots = 0x33916Cu;
    setReg(ctx, 2, 0x340000u);
    if (reg64(ctx, 4) != 0)
    {
        setReg(ctx, 3, g.ld32(kSlots));
        if (g.ld32(kSlots) != 0)
        {
            retVoid(ctx);
            return;
        }
        g.st32(kSlots, call(rdram, ctx, runtime, 0x202220u, {0x18u}));
        for (uint32_t i = 0; i < 6; ++i)
        {
            const uint32_t v = call(rdram, ctx, runtime, 0x1F1158u, {});
            const uint32_t at = (i << 2) + g.ld32(kSlots);
            setReg(ctx, 3, g.ld32(kSlots));
            setReg(ctx, 4, at);
            setReg(ctx, 5, i + 1 < 6 ? 1u : 0u);
            g.st32(at, v);
        }
        retVoid(ctx);
        return;
    }
    setReg(ctx, 3, g.ld32(kSlots));
    if (g.ld32(kSlots) == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t i = 0; i < 6; ++i)
    {
        const uint32_t slot = g.ld32((i << 2) + g.ld32(kSlots));
        setReg(ctx, 2, (i << 2) + g.ld32(kSlots));
        setReg(ctx, 4, slot);
        if (slot != 0)
            call(rdram, ctx, runtime, 0x1F0F90u, {slot, 3});
        setReg(ctx, 2, i + 1 < 6 ? 1u : 0u);
        setReg(ctx, 3, g.ld32(kSlots));
    }
    const uint32_t array = g.ld32(kSlots);
    setReg(ctx, 4, array);
    if (array != 0)
        call(rdram, ctx, runtime, 0x202350u, {array});
    g.st32(kSlots, 0);
    retVoid(ctx);
}
