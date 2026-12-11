// 0x1F1158 NewImage80x40(): img = 0x2286C0(0x80, 0x40, 0x10, 0x104) (a 128x64 image); fills its pixels (0x2287C8(img,
// 0, 1)) with 0x80 bytes, 0x4000 of them (0x3124F4); 0x2282C0(img); then if img is set returns
// 0x1F0CD0(0x202160(0x90), img) (a new object around it), else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F1158, NewImage80x40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x2286C0u, {0x80u, 0x40u, 0x10u, 0x104u});
    const uint64_t img = reg64(ctx, 2);
    setReg64(ctx, 4, img);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x2287C8u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0x80u);
    setReg(ctx, 6, 0x4000u);
    call(rdram, ctx, runtime, 0x3124F4u);
    setReg64(ctx, 4, img);
    call(rdram, ctx, runtime, 0x2282C0u);
    if (img == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x202160u, {0x90u});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, img);
    call(rdram, ctx, runtime, 0x1F0CD0u);
    retVoid(ctx);
}
