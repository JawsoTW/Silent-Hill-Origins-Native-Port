// 0x29D270 IoFlushAll() (C++ library, libio _IO_flush_all): walks every open stream (list head 0x682C10, next at
// +0x34) and, for each with pending output (write base +0x10 below write pointer +0x14), calls the virtual
// overflow(stream, EOF) (jump table at +0x50, slot +0x14). Returns -1 if any of those returned EOF, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D270, IoFlushAll, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kAllStreams = 0x682C10u;
    uint64_t result = 0;
    for (uint32_t stream = g.ld32(kAllStreams); stream != 0; stream = g.ld32(stream + 0x34u))
    {
        if (g.ld32(stream + 0x10u) < g.ld32(stream + 0x14u))
        {
            const uint32_t jumpTable = g.ld32(stream + 0x50u);
            setReg(ctx, 4, stream);
            setReg64(ctx, 5, ~0ull);
            call(rdram, ctx, runtime, g.ld32(jumpTable + 0x14u));
            if (reg64(ctx, 2) == ~0ull)
                result = ~0ull;
        }
    }
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
