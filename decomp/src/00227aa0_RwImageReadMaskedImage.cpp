// 0x227AA0 RwImageReadMaskedImage(name, maskName) (RenderWare): reads the image (0x2276C0); NULL fails. With a
// non-empty mask name it also reads the mask, checks it (0x227030) and applies it to the image (0x227140(image,
// mask)), then destroys the mask (0x226E58 RwImageDestroy). If any of that fails, destroys what it read and returns
// NULL. Returns the image.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x227AA0, RwImageReadMaskedImage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t maskName = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x2276C0u);
    const uint64_t image = reg64(ctx, 2);
    if (image == 0)
        return ret(ctx, 0);
    if (maskName == 0 || g.ld8(static_cast<uint32_t>(maskName)) == 0)
    {
        setReg64(ctx, 2, image);
        ctx->pc = reg(ctx, 31);
        return;
    }
    setReg64(ctx, 4, maskName);
    call(rdram, ctx, runtime, 0x2276C0u);
    const uint64_t mask = reg64(ctx, 2);
    if (mask == 0)
    {
        setReg64(ctx, 4, image);
        call(rdram, ctx, runtime, 0x226E58u);
        return ret(ctx, 0);
    }
    setReg64(ctx, 4, mask);
    call(rdram, ctx, runtime, 0x227030u);
    bool ok = reg64(ctx, 2) != 0;
    if (ok)
    {
        setReg64(ctx, 4, image);
        setReg64(ctx, 5, mask);
        call(rdram, ctx, runtime, 0x227140u);
        ok = reg64(ctx, 2) != 0;
    }
    if (!ok)
    {
        setReg64(ctx, 4, image);
        call(rdram, ctx, runtime, 0x226E58u);
        setReg64(ctx, 4, mask);
        call(rdram, ctx, runtime, 0x226E58u);
        return ret(ctx, 0);
    }
    setReg64(ctx, 4, mask);
    call(rdram, ctx, runtime, 0x226E58u);
    setReg64(ctx, 2, image);
    ctx->pc = reg(ctx, 31);
}
