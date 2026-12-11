// 0x265038 SkinPluginAttach(x): 0x267748(0x5C1424, x), keeps x at 0x5C1434, then registers plugin 0x131 with
// the engine (0x225798(0, 0x131, 0x264F10, 0x264F60) -> offset at 0x5C1418) and with three object types
// (0x257E00, 0x255E78, 0x25B7A8, each (0, 0x131, 0, 0, 0)) plus their stream callbacks 0x257E88(0x131, 0x264FA8),
// 0x255F68(0x131, 0x264FD8) and 0x25B850(0x131, 0x265008). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x265038, SkinPluginAttach265038, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x267748u, {0x5C1424u, x});
    g.st32(0x5C1434u, x);
    g.st32(0x5C1418u, call(rdram, ctx, runtime, 0x225798u, {0, 0x131, 0x264F10u, 0x264F60u}));
    call(rdram, ctx, runtime, 0x257E00u, {0, 0x131, 0, 0, 0});
    call(rdram, ctx, runtime, 0x255E78u, {0, 0x131, 0, 0, 0});
    call(rdram, ctx, runtime, 0x25B7A8u, {0, 0x131, 0, 0, 0});
    call(rdram, ctx, runtime, 0x257E88u, {0x131, 0x264FA8u});
    call(rdram, ctx, runtime, 0x255F68u, {0x131, 0x264FD8u});
    call(rdram, ctx, runtime, 0x25B850u, {0x131, 0x265008u});
    return ret(ctx, 1);
}
