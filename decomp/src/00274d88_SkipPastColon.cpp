// 0x274D88 SkipPastColon(text): finds the first ':' in text (checking i < rwstrlen(text) before each character, the
// length asked again every time) and returns the address after it; with no ':' returns text itself (the whole
// register).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x274D88, SkipPastColon, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t text = reg64(ctx, 4);
    const uint32_t t = static_cast<uint32_t>(text);
    int32_t i = 0;
    for (;;)
    {
        const uint32_t strlenFn = g.ld32(rw_engine::kStrlen);
        setReg(ctx, 3, rw_engine::kGlobals);
        setReg(ctx, 2, strlenFn);
        setReg64(ctx, 4, text);
        const int32_t length = static_cast<int32_t>(call(rdram, ctx, runtime, strlenFn));
        if (!(i < length))
        {
            setReg64(ctx, 2, text);
            return retVoid(ctx);
        }
        const int8_t c = static_cast<int8_t>(g.ld8(t + static_cast<uint32_t>(i)));
        setReg(ctx, 4, 0x3A);
        if (c == ':')
            break;
        ++i;
    }
    ret(ctx, t + static_cast<uint32_t>(i) + 1u);
}
