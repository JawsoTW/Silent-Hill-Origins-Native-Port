// 0x286128 ReleaseSharedBuffers(x) (reached through a pointer; its funcs2 entry 0x286120 starts with a dead
// epilogue): one user less at gp - 0x705C; when that reaches 0 the seven buffers at 0x7063A8 down to 0x706390 and
// the one at gp - 0x77A4 are freed (RwEngineInstance +0x10C) and cleared, in the game's order (each next pointer is
// loaded before the one just freed is cleared). Returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x286128, ReleaseSharedBuffers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kFree = 0x7310D4u; // RwEngineInstance (0x730FC8) +0x10C
    const uint32_t x = arg(ctx, 0), gp = reg(ctx, 28);
    const uint32_t users = g.ld32(gp - 0x705Cu) - 1u;
    g.st32(gp - 0x705Cu, users);
    if (users != 0)
        return ret(ctx, x);
    auto release = [&](uint32_t buffer) { call(rdram, ctx, runtime, g.ld32(kFree), {buffer}); };
    release(g.ld32(0x7063A8u));
    g.st32(0x7063A8u, 0);
    release(g.ld32(0x7063A4u));
    for (uint32_t at = 0x7063A0u; at >= 0x706394u; at -= 4u)
    {
        const uint32_t buffer = g.ld32(at);
        g.st32(at + 4u, 0);
        release(buffer);
    }
    g.st32(0x706394u, 0);
    release(g.ld32(0x706390u));
    g.st32(0x706390u, 0);
    release(g.ld32(gp - 0x77A4u));
    g.st32(gp - 0x77A4u, 0);
    return ret(ctx, x);
}
