// 0x2296D8 QuantizeImage(holder, depth): with a work image on the stack (0x22D1C0 prepares it; 0 = return 0)
// builds a palette of 1 << depth colours for the image *holder (0x22BEF0 with scale 1.0, then 0x22CB00 into the
// palette at sp+0), makes a new image of the same size at that depth (0x226DB0(width +4, height +8, depth) and
// 0x226EC8 for its pixels; NULL = return 0), fills its pixels (0x22CDD0), copies the 4 << depth byte palette in
// (0x1D7F70 memcpy), destroys the old image (0x226E58) and stores the new one in *holder. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2296D8, QuantizeImage2296D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x4460); // the game's stack frame: callees see the same stack addresses
    const uint32_t holder = arg(ctx, 0);
    const uint64_t depth = reg64(ctx, 5);
    const uint32_t palette = stackFrame.at(0), work = stackFrame.at(0x400);
    if (call(rdram, ctx, runtime, 0x22D1C0u, {work}) == 0)
        return ret(ctx, 0);
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x22BEF0u, {work, g.ld32(holder)});
    const uint32_t colours = static_cast<uint32_t>(uint64_t{1} << (depth & 63u)); // dsllv, then the low word
    call(rdram, ctx, runtime, 0x22CB00u, {palette, colours, work});
    const uint32_t old = g.ld32(holder);
    setReg64(ctx, 6, depth);
    const uint32_t image = call(rdram, ctx, runtime, 0x226DB0u, {g.ld32(old + 4u), g.ld32(old + 8u)});
    if (image == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x226EC8u, {image});
    call(rdram, ctx, runtime, 0x22CDD0u,
         {g.ld32(image + 0x14u), g.ld32(image + 0x10u), g.ld32(image + 0xCu), 0, work, g.ld32(holder)});
    const uint32_t bytes = static_cast<uint32_t>(uint64_t{4} << (depth & 63u));
    call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(image + 0x18u), palette, bytes});
    call(rdram, ctx, runtime, 0x226E58u, {g.ld32(holder)});
    g.st32(holder, image);
    call(rdram, ctx, runtime, 0x22D348u, {work});
    return ret(ctx, 1);
}
