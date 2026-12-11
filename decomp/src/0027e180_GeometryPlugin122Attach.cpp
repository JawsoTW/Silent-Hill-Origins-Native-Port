// 0x27E180 GeometryPlugin122Attach() (RenderWare plugin attach): registers a 4-byte geometry plugin, id 0x122
// (RpGeometryRegisterPlugin with constructor 0x27E460, destructor 0x27E478, copy 0x27E4D0), keeps its offset at
// gp-0x7810, and on success its stream functions (RpGeometryRegisterPluginStream: read 0x27DBF0, write 0x27DF50,
// size 0x27E4D8). Returns 0 when the first register failed, else whether the stream register's result is >= 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27E180, GeometryPlugin122Attach, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t pluginId = 0x122;
    call(rdram, ctx, runtime, 0x256C90u, {4, pluginId, 0x27E460u, 0x27E478u, 0x27E4D0u});
    const int64_t offset = static_cast<int64_t>(reg64(ctx, 2));
    g.st32(reg(ctx, 28) - 0x7810u, static_cast<uint32_t>(offset));
    if (offset < 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x256CD8u, {pluginId, 0x27DBF0u, 0x27DF50u, 0x27E4D8u});
    ret(ctx, static_cast<int64_t>(reg64(ctx, 2)) < 0 ? 0 : 1);
}
