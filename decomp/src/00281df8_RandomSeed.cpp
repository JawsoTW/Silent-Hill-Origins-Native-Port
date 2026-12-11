// 0x281DF8 RandomSeed(seed) (RenderWare random numbers): the engine's random state (RwEngineInstance + the offset in
// gp-0x77C0; +0 points at a 31-word table, +4 / +8 are the two table cursors) gets table[0] = seed and
// table[i] = table[i - 1] * 0x41C64E6D + 0x3039 for i = 1..30, the cursors at table + 0xC and table + 0, then 310
// numbers are drawn and thrown away (0x281D28). v0 is left as the last draw gave it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281DF8, RandomSeed, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t gp = reg(ctx, 28);
    auto state = [&] { return kEngine + g.ld32(gp - 0x77C0u); }; // the game reads the offset again each time
    g.st32(g.ld32(state()), arg(ctx, 0));
    for (uint32_t i = 1; i <= 30; ++i)
    {
        const uint32_t at = g.ld32(state()) + i * 4u;
        g.st32(at, g.ld32(at - 4u) * 0x41C64E6Du + 0x3039u);
    }
    const uint32_t s = state(), table = g.ld32(s);
    g.st32(s + 8u, table);
    g.st32(s + 4u, table + 0xCu);
    for (int i = 0; i < 310; ++i)
        call(rdram, ctx, runtime, 0x281D28u);
    ctx->pc = reg(ctx, 31); // v0 stays as the last call left it
}
