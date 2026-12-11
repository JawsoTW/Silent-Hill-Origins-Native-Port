// 0x17E820 LookupValue_17E820(i): looks up entry i of the table at 0x3388F0 under the current item
// (the word at 0x338860): r = func_1F48D0 (0x1F48D0)(), then func_1F4F58 (0x1F4F58)(r, current, 0), then
// func_1F4D20 (0x1F4D20)(that, entry, &value); returns value (0 when a step finds nothing)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17E820, LookupValue_17E820, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t at = (arg(ctx, 0) << 2) + 0x3388F0u;
    const uint32_t entry = g.ld32(at), current = g.ld32(0x338860u);
    g.st32(frame.at(0), 0);
    if (const uint32_t r = call(rdram, ctx, runtime, 0x1F48D0u, {at}))
    {
        if (const uint32_t node = call(rdram, ctx, runtime, 0x1F4F58u, {r, current, 0}))
            call(rdram, ctx, runtime, 0x1F4D20u, {node, entry, frame.at(0)});
    }
    ret(ctx, g.ld32(frame.at(0)));
}
