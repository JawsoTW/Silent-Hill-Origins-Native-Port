// 0x1CF748 LinkNamedPairs(): for each of the 22 slots i that 0x17E820(i) says are in use and that have an entry p =
// 0x180740(i) whose two names (strings at the words p+0x44 and p+0x48) are both set and not empty:
// 0x18DBA8(word 0x338B2C, name1, name2, 1, 0). Then 0x179FF8(word 0x33870C, 0x6A0888, 0, 0, 0x3399D8, 0x3399F0, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CF748, LinkNamedPairs, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t i = 0; i < 22; ++i)
    {
        call(rdram, ctx, runtime, 0x17E820u, {i});
        if (reg64(ctx, 2) == 0)
            continue;
        call(rdram, ctx, runtime, 0x180740u, {i});
        if (reg64(ctx, 2) == 0)
            continue;
        const uint32_t p = reg(ctx, 2);
        const uint32_t a = g.ld32(p + 0x44u), b = g.ld32(p + 0x48u);
        setReg(ctx, 5, a);
        setReg(ctx, 6, b);
        if (a == 0)
            continue;
        setReg(ctx, 2, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(a)))));
        if (g.ld8(a) == 0 || b == 0)
            continue;
        setReg(ctx, 2, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(b)))));
        setReg(ctx, 4, g.ld32(0x338B2Cu));
        if (g.ld8(b) == 0)
            continue;
        setReg(ctx, 7, 1);
        setReg(ctx, 8, 0);
        call(rdram, ctx, runtime, 0x18DBA8u);
    }
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x179FF8u, {g.ld32(0x33870Cu), 0x6A0888u, 0u, 0u, 0x3399D8u, 0x3399F0u, 0u});
    retVoid(ctx);
}
