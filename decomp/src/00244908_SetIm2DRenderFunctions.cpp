// 0x244908 SetIm2DRenderFunctions() (RenderWare): fills in the open device's Im2D render functions in
// RwEngineInstance (line 0x242A38, triangle 0x242C58, primitive 0x243B20, indexed primitive 0x2448A0), then
// 0x242530(line, triangle, primitive). Returns what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x244908, SetIm2DRenderFunctions, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t line = 0x242A38u, triangle = 0x242C58u, primitive = 0x243B20u, indexedPrimitive = 0x2448A0u;
    const uint32_t device = rw_engine::kGlobals + 0x10u; // dOpenDevice
    g.st32(device + 0x24u, indexedPrimitive);
    g.st32(device + 0x18u, line);
    g.st32(device + 0x1Cu, triangle);
    g.st32(device + 0x20u, primitive);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, indexedPrimitive);
    call(rdram, ctx, runtime, 0x242530u, {line, triangle, primitive});
    ctx->pc = reg(ctx, 31);
}
