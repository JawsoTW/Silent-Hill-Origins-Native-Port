// 0x253048 WorldSectorPluginAttach(): clears 0x735618, then registers plugin 0x12A twice: 0x25CC68(0x2C, 0x12A,
// 0x252BD0, 0x252C48, 0) -> offset at 0x73561C plus its stream callbacks 0x25CCB0(0x12A, 0x252FC0, 0x252F60,
// 0x252F40), and 0x25B7A8(0x68, 0x12A, 0x252C80, 0x252CB8, 0) -> offset at 0x735620 plus 0x25B7F0(0x12A, 0x252EA8,
// 0x252E28, 0x252DF8). Stops at the first negative result. Returns 1 when all worked, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x253048, WorldSectorPluginAttach, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const auto failed = [&] { return static_cast<int64_t>(reg64(ctx, 2)) < 0; };
    g.st32(0x735618u, 0);
    call(rdram, ctx, runtime, 0x25CC68u, {0x2C, 0x12A, 0x252BD0u, 0x252C48u, 0});
    g.st32(0x73561Cu, reg(ctx, 2));
    if (failed())
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x25CCB0u, {0x12A, 0x252FC0u, 0x252F60u, 0x252F40u});
    if (failed())
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x25B7A8u, {0x68, 0x12A, 0x252C80u, 0x252CB8u, 0});
    g.st32(0x735620u, reg(ctx, 2));
    if (failed())
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x25B7F0u, {0x12A, 0x252EA8u, 0x252E28u, 0x252DF8u});
    return ret(ctx, failed() ? 0 : 1);
}
