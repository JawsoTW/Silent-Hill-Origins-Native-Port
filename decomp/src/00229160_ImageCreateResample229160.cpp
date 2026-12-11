// 0x229160 ImageCreateResample229160(src, width, height) (RenderWare RwImageCreateResample): makes a 32-bit image of
// width x height (0x226DB0 RwImageCreate + 0x226EC8 RwImageAllocatePixels) and resamples src into it (0x228F60).
// A src that isn't 32-bit is first converted into a 32-bit copy of its own size (0x227DF8), which is freed after
// (0x226FD8 RwImageFreePixels, 0x226E58 RwImageDestroy). Returns the new image, or NULL (anything made is freed).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x229160, ImageCreateResample229160, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t src = arg(ctx, 0);
    const auto destroy = [&](uint32_t image) {
        call(rdram, ctx, runtime, 0x226FD8u, {image});
        call(rdram, ctx, runtime, 0x226E58u, {image});
    };
    const uint32_t image = call(rdram, ctx, runtime, 0x226DB0u, {arg(ctx, 1), arg(ctx, 2), 32u});
    if (image == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x226EC8u, {image}) == 0)
    {
        call(rdram, ctx, runtime, 0x226E58u, {image});
        return ret(ctx, 0);
    }
    setReg(ctx, 2, 32);
    setReg(ctx, 6, 32);
    if (g.ld32(src + 0xCu) == 32)
    {
        if (call(rdram, ctx, runtime, 0x228F60u, {image, src}) != 0)
            return ret(ctx, image);
        destroy(image);
        return ret(ctx, 0);
    }
    const uint32_t copy = call(rdram, ctx, runtime, 0x226DB0u, {g.ld32(src + 4u), g.ld32(src + 8u), 32u});
    if (copy == 0)
    {
        destroy(image);
        return ret(ctx, 0);
    }
    if (call(rdram, ctx, runtime, 0x226EC8u, {copy}) == 0)
    {
        call(rdram, ctx, runtime, 0x226E58u, {copy, src});
        destroy(image);
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x227DF8u, {copy, src});
    const bool ok = call(rdram, ctx, runtime, 0x228F60u, {image, copy}) != 0;
    destroy(copy);
    if (ok)
        return ret(ctx, image);
    destroy(image);
    return ret(ctx, 0);
}
