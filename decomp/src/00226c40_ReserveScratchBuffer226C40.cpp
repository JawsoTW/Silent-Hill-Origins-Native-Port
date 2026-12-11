// 0x226C40 ReserveScratchBuffer226C40(size): makes the module's shared buffer (module offset at 0x6B3E90 into the
// engine globals; pointer +0x210, capacity +0x214) at least size bytes, growing it with the engine's realloc (or
// malloc for the first one, hint 0x1040018), and gives the buffer. Out of memory reports error 0x80000013 with the
// size and gives NULL; the old buffer stays.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x226C40, ReserveScratchBuffer226C40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t gl = rw_engine::kGlobals, gp = reg(ctx, 28);
    const int32_t size = static_cast<int32_t>(arg(ctx, 0));
    const uint32_t module = gl + g.ld32(0x6B3E90u);
    if (static_cast<int32_t>(g.ld32(module + 0x214u)) < size)
    {
        const uint32_t old = g.ld32(module + 0x210u);
        const uint32_t grown =
            old != 0 ? call(rdram, ctx, runtime, g.ld32(gl + 0x110u), {old, static_cast<uint32_t>(size), 0x1040018u})
                     : call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {static_cast<uint32_t>(size), 0x1040018u, 0x1040000u});
        if (grown == 0)
        {
            const uint32_t error = frame.at(0);
            g.st32(error, 1);
            setReg(ctx, 2, 1);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, static_cast<uint32_t>(size)}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
        const uint32_t now = gl + g.ld32(gp - 0x71E0u);
        g.st32(now + 0x214u, static_cast<uint32_t>(size));
        g.st32(now + 0x210u, grown);
        return ret(ctx, g.ld32(gl + g.ld32(0x6B3E90u) + 0x210u));
    }
    return ret(ctx, g.ld32(gl + g.ld32(gp - 0x71E0u) + 0x210u));
}
