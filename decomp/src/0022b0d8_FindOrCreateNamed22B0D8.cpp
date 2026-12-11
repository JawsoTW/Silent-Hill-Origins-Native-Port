// 0x22B0D8 FindOrCreateNamed22B0D8(name, extra) (RenderWare named resource, e.g. a texture): the find function in
// the engine's module table (engine globals + the word at 0x6B3EA0, +0x18) is asked first; a hit gets its reference
// count (+0x54) raised. Otherwise the module's create (offset gp-0x71D0, +0x14) (name, extra) makes one; it goes
// into the current dictionary (that module's +0x10, 0x22AF48(dictionary, object)) when there is one. Failure
// reports error 0x16 with the name and extra (or the string at 0x6B3450 without one) and gives NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x22B0D8, FindOrCreateNamed22B0D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t name = arg(ctx, 0), extra = arg(ctx, 1), gl = rw_engine::kGlobals, gp = reg(ctx, 28);
    const uint32_t found = call(rdram, ctx, runtime, g.ld32(gl + g.ld32(0x6B3EA0u) + 0x18u), {name, extra});
    if (found != 0)
    {
        g.st32(found + 0x54u, g.ld32(found + 0x54u) + 1u);
        return ret(ctx, found);
    }
    const uint32_t made = call(rdram, ctx, runtime, g.ld32(gl + g.ld32(gp - 0x71D0u) + 0x14u), {name, extra});
    if (made != 0)
    {
        const uint32_t dictionary = g.ld32(gl + g.ld32(gp - 0x71D0u) + 0x10u);
        if (dictionary != 0)
            call(rdram, ctx, runtime, 0x22AF48u, {dictionary, made});
        return ret(ctx, made);
    }
    const uint32_t error = frame.at(0);
    g.st32(error, 1);
    setReg(ctx, 2, 1);
    g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x16, name, extra != 0 ? extra : 0x6B3450u}));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
