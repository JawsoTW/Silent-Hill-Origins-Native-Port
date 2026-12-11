// 0x1795E8 EnableFog_1795E8(obj): through RenderWare's SetRenderState (the function pointer at 0x730FE8):
// fog on (state 0xE = 1), fog type 1 (state 0x10, linear), fog colour (state 0xF) = obj->+0xF8 .. +0xFA as
// 0x00RRGGBB
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1795E8, EnableFog_1795E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t setRenderState = 0x730FE8u; // RwEngineInstance (0x730FC8) + 0x20
    uint32_t fn = g.ld32(setRenderState);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0xE, 1});
    fn = g.ld32(setRenderState);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0x10, 1});
    const uint32_t red = g.ld8(obj + 0xF8), green = g.ld8(obj + 0xF9), blue = g.ld8(obj + 0xFA);
    fn = g.ld32(setRenderState);
    setReg(ctx, 2, fn);
    setReg(ctx, 3, green << 8);
    setReg(ctx, 6, blue);
    call(rdram, ctx, runtime, fn, {0xF, (red << 16) | (green << 8) | blue});
    retVoid(ctx);
}
