// 0x24D440 StreamInitialize(stream, access, type, data, extra) (RwStreamOpen's set-up): NULL stream returns NULL.
// Stores access at +0x20, type at +0 and data at +4, then opens by type: 1 = 0x24D1F0(stream, extra),
// 2 = 0x24D240(stream, data, extra), 3 = 0x24D348(stream, data, extra), 4 = 0x24D408(stream, extra). Any other
// type reports error {1, 0x24A120(0xE, data)} and returns NULL. Returns the open result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24D440, StreamInitialize24D440, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), access = arg(ctx, 1), data = arg(ctx, 3), extra = arg(ctx, 4);
    const uint64_t type = reg64(ctx, 6);
    setReg(ctx, 5, data);
    if (stream == 0)
        return ret(ctx, 0);
    g.st32(stream + 0x20u, access);
    g.st32(stream, static_cast<uint32_t>(type));
    g.st32(stream + 4u, data);
    if (type == 2)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x24D240u, {stream, data, extra})), retVoid(ctx));
    if (type == 3)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x24D348u, {stream, data, extra})), retVoid(ctx));
    if (type == 4)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x24D408u, {stream, extra})), retVoid(ctx));
    if (type == 1)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x24D1F0u, {stream, extra})), retVoid(ctx));
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x24A120u, {0xEu, data});
    g.st32(error + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
