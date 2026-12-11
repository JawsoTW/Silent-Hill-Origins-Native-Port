// 0x225B80 EngineOpen(params) (RenderWare RwEngineOpen): only when the engine status (RwEngineInstance globals
// +0x124) is 1 (initialised). NULL params reports error {1, 0x24A120(0x80000016)}; otherwise gets the device
// (0x23A4B8) and opens it with params (0x2255D8); on success the status becomes 2 (opened). A wrong status
// reports error {1, 0x24A120(0x80000001)}. Returns the open result (0 on any failure).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x225B80, EngineOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t params = arg(ctx, 0);
    const uint32_t error = stackFrame.at(0);
    if (g.ld32(rw_engine::kGlobals + 0x124u) != 1) {
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000001u});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    if (params == 0) {
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000016u});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    const uint32_t device = call(rdram, ctx, runtime, 0x23A4B8u);
    if (device == 0)
        return ret(ctx, 0);
    const uint32_t opened = call(rdram, ctx, runtime, 0x2255D8u, {device, params});
    if (opened != 0)
        g.st32(rw_engine::kGlobals + 0x124u, 2);
    return ret(ctx, opened);
}
