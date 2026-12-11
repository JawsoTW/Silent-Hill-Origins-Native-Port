// 0x24D9A8 StreamClose24D9A8(stream, data) (RwStreamClose): by type (+0): file (2) closes its handle (+0xC,
// 0x273290; true when that gives 0), memory (3) hands its buffer (+0x14) and size (+0xC) to data unless the stream
// was only read (+4 == 1) or data is NULL, custom (4) calls its close (+0xC, with +0x1C) when it has one. A stream
// the engine made (+0x20) goes back to its free list (module offset at 0x6B3F70). Any other type reports error 0xE
// and gives 0 (the stream is kept).
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x24D9A8, StreamClose24D9A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), data = arg(ctx, 1);
    const uint64_t stream64 = reg64(ctx, 4);
    uint32_t ok = 1;
    switch (g.ld32(stream))
    {
    case 1:
        break;
    case 2:
        ok = call(rdram, ctx, runtime, 0x273290u, {g.ld32(stream + 0xCu)}) == 0 ? 1u : 0u;
        break;
    case 3:
        if (g.ld32(stream + 4u) != 1 && data != 0)
        {
            g.st32(data, g.ld32(stream + 0x14u));
            g.st32(data + 4u, g.ld32(stream + 0xCu));
        }
        break;
    case 4:
    {
        const uint32_t close = g.ld32(stream + 0xCu);
        if (close != 0)
            call(rdram, ctx, runtime, close, {g.ld32(stream + 0x1Cu)});
        break;
    }
    default:
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0xEu}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    }
    if (g.ld32(stream + 0x20u) != 0)
    {
        const uint32_t module = g.ld32(0x6B3F70u) + rw_engine::kGlobals;
        setReg(ctx, 4, g.ld32(module));
        setReg64(ctx, 5, stream64); // the whole register, as the game passes it
        setReg(ctx, 6, module);
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {});
    }
    return ret(ctx, ok);
}
