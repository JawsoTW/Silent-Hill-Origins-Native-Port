// 0x281FE0 RandomPluginOpen(instance): engine plugin open: allocates its 0x7C-byte state with RwEngineInstance's
// malloc (0x730FC8 + 0x108, hint 0x4010C) into the plugin's globals (0x730FC8 + the offset at gp - 0x77C0:
// +0 block, +4 block + 0x0C, +8 block, +0x0C block + 0x7C) and seeds it with 0x9A319039 (0x281DF8); returns
// instance, or 0 when out of memory.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281FE0, RandomPluginOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t instance = arg(ctx, 0);
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {0x7C, 0x4010C});
    const uint32_t globals = g.ld32(reg(ctx, 28) - 0x77C0u) + kEngine;
    g.st32(globals, block);
    if (block == 0)
        return ret(ctx, 0);
    g.st32(globals + 0x0Cu, block + 0x7Cu);
    g.st32(globals + 4u, block + 0x0Cu);
    g.st32(globals + 8u, block);
    call(rdram, ctx, runtime, 0x281DF8u, {0x9A319039u, block, globals});
    return ret(ctx, instance);
}
