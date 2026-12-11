// 0x1F5D00 UpdateResource_5BEB18(): a switch on 0x296CF8()'s result (jump table at 0x6A2B00, 33 cases): only 1 picks
// the resource name 0x6A2AF0. With a name and nothing open yet (word 0x5BEB18), it is opened with
// 0x1AD780(name, 0, 0, 0, 0, 0, 0, 0; stack word 0) into 0x5BEB18 and, when that worked, 0x1B07B8(word 0x339168)
// runs; without a name an open resource is closed (0x1AE140(it, 0)) and 0x5BEB18 cleared. Returns whether a name
// was picked.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F5D00, UpdateResource_5BEB18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kOpen = 0x5BEB18u;
    Frame frame(ctx, 0x40);
    uint32_t name = 0;
    switch (call(rdram, ctx, runtime, 0x296CF8u, {}))
    {
    case 1:
        name = 0x6A2AF0u;
        break;
    default: // the other 32 table cases and anything above
        break;
    }
    if (name != 0)
    {
        if (g.ld32(kOpen) == 0)
        {
            g.st32(frame.at(0x0), 0); // the ninth argument, on the stack
            const uint32_t opened = call(rdram, ctx, runtime, 0x1AD780u, {name, 0u, 0u, 0u, 0u, 0u, 0u, 0u});
            g.st32(kOpen, opened);
            if (opened != 0)
                call(rdram, ctx, runtime, 0x1B07B8u, {g.ld32(0x339168u)});
        }
    }
    else if (g.ld32(kOpen) != 0)
    {
        call(rdram, ctx, runtime, 0x1AE140u, {g.ld32(kOpen), 0u});
        g.st32(kOpen, 0);
    }
    ret(ctx, name != 0 ? 1u : 0u);
}
