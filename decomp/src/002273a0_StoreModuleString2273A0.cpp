// 0x2273A0 StoreModuleString2273A0(text): copies text with its terminator into the module's string buffer
// (module offset at 0x6B3E90; pointer +4, capacity +8), growing it with the engine's realloc (hint 0x1040406) when it
// is too small, and gives text back. Out of memory reports error 0x80000013 with the needed size and gives NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x2273A0, StoreModuleString2273A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t gl = rw_engine::kGlobals, gp = reg(ctx, 28);
    const uint32_t text = arg(ctx, 0);
    const uint32_t needed = call(rdram, ctx, runtime, g.ld32(rw_engine::kStrlen), {text}) + 1u;
    const uint32_t module = gl + g.ld32(0x6B3E90u);
    if (static_cast<int32_t>(g.ld32(module + 8u)) < static_cast<int32_t>(needed))
    {
        const uint32_t grown = call(rdram, ctx, runtime, g.ld32(gl + 0x110u), {g.ld32(module + 4u), needed, 0x1040406u});
        if (grown == 0)
        {
            const uint32_t error = frame.at(0);
            g.st32(error, 1);
            setReg(ctx, 2, 1);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, needed}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
        const uint32_t now = gl + g.ld32(gp - 0x71E0u);
        g.st32(now + 4u, grown);
        g.st32(now + 8u, needed);
    }
    call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(gl + g.ld32(0x6B3E90u) + 4u), text, needed});
    return ret(ctx, text);
}
