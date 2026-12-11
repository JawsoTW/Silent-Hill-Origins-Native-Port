// 0x1898D8 QueryValue_1898D8(obj): when obj->+0x48 (a key) is set: with the current object from func_1F48D0
// (0x1F48D0)(), func_1F4F58 (0x1F4F58)(it, the word 0x338AC8, 0) and Call1F5340Kind1 (0x1F4D20)(that, key, &out);
// returns out when all of them gave something, else 0 (1 when there is no key)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1898D8, QueryValue_1898D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t key = g.ld32(obj + 0x48);
    if (key == 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t table = g.ld32(0x338AC8u);
    bool ok = false;
    call(rdram, ctx, runtime, 0x1F48D0u); // a0 is still obj
    const uint64_t current = reg64(ctx, 2);
    if (current != 0)
    {
        setReg64(ctx, 4, current);
        setReg(ctx, 5, table);
        setReg(ctx, 6, 0);
        call(rdram, ctx, runtime, 0x1F4F58u);
        const uint64_t found = reg64(ctx, 2);
        if (found != 0)
        {
            setReg64(ctx, 4, found);
            setReg(ctx, 5, key);
            setReg(ctx, 6, frame.at(0));
            ok = call(rdram, ctx, runtime, 0x1F4D20u) != 0;
        }
    }
    setReg(ctx, 3, ok ? 1u : 0u);
    ret(ctx, ok ? g.ld32(frame.at(0)) : 0u);
}
