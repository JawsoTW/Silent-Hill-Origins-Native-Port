// 0x182468 Shutdown_182468(): when the buffer at 0x3389FC is there: func_22E120 (0x22E120) twice, func_181530
// (0x181530)(0x6BFAF8), func_2F98C8 (0x2F98C8) and Return1_2F9868 (0x2F9868) on 0x6BFAA8, then releases and clears
// the globals 0x6BFA9C / 0x6BFA90 (Forward326798To326720 0x326798) and 0x6BFA98 / 0x6BFA94 / 0x6BFA80 / 0x6BFAA0 /
// 0x3389FC (Free 0x315218), and ends with Shutdown_182E80 (0x182E80). v0 is what that returns (0 when nothing to do).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x182468, Shutdown_182468, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    if (g.ld32(0x3389FCu) == 0)
        return ret(ctx, 0u);
    call(rdram, ctx, runtime, 0x22E120u);
    call(rdram, ctx, runtime, 0x22E120u);
    call(rdram, ctx, runtime, 0x181530u, {0x6BFAF8u});
    call(rdram, ctx, runtime, 0x2F98C8u, {0x6BFAA8u});
    call(rdram, ctx, runtime, 0x2F9868u, {0x6BFAA8u});
    call(rdram, ctx, runtime, 0x326798u, {g.ld32(0x6BFA9Cu)});
    // each pointer is read, the previous global cleared, then the pointer released
    const uint32_t a = g.ld32(0x6BFA98u);
    g.st32(0x6BFA9Cu, 0);
    call(rdram, ctx, runtime, 0x315218u, {a});
    const uint32_t b = g.ld32(0x6BFA90u);
    g.st32(0x6BFA98u, 0);
    call(rdram, ctx, runtime, 0x326798u, {b});
    const uint32_t c = g.ld32(0x6BFA94u);
    g.st32(0x6BFA90u, 0);
    call(rdram, ctx, runtime, 0x315218u, {c});
    const uint32_t d = g.ld32(0x6BFA80u);
    g.st32(0x6BFA94u, 0);
    call(rdram, ctx, runtime, 0x315218u, {d});
    const uint32_t e = g.ld32(0x6BFAA0u);
    g.st32(0x6BFA80u, 0);
    call(rdram, ctx, runtime, 0x315218u, {e});
    const uint32_t f = g.ld32(0x3389FCu);
    g.st32(0x6BFAA0u, 0);
    call(rdram, ctx, runtime, 0x315218u, {f});
    g.st32(0x3389FCu, 0);
    call(rdram, ctx, runtime, 0x182E80u);
    retVoid(ctx);
}
