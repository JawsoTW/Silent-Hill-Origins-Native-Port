// 0x314EB8 atexit (fn): newlib atexit: adds fn to the reent's exit-function block (reent->+0x148, the built-in one at +0x14C the first time;
// a new 0x88-byte block from malloc (0x3151C8) in front when it holds 32 already, -1 when that fails); returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x314EB8, atexit, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = arg(ctx, 0);
    auto reent = [&] { return g.ld32(0x686CCCu); };
    uint32_t block = g.ld32(reent() + 0x148);
    if (block == 0)
    {
        block = reent() + 0x14C;
        g.st32(reent() + 0x148, block);
    }
    if (static_cast<int32_t>(g.ld32(block + 4)) >= 32)
    {
        block = jal(rdram, ctx, runtime, 0x3151C8u, {0x88u});
        if (block == 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        g.st32(block + 4, 0);
        g.st32(block, g.ld32(reent() + 0x148));
        g.st32(reent() + 0x148, block);
    }
    const uint32_t count = g.ld32(block + 4);
    g.st32(block + (count << 2) + 8, fn);
    g.st32(block + 4, count + 1);
    ret(ctx, 0);
}
