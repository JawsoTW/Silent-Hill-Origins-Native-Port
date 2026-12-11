// 0x2676E0 CreateChildByType(obj): by obj->type (+0xC): 1 -> 0x2675E8 CreateLinkedChildIfType1(obj), 2 -> 0x267630(obj);
// any other type raises a RenderWare error (RwErrorSet({0x131, _rwerror(1)})). Returns what the call returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2676E0, CreateChildByType, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t type = g.ld32(arg(ctx, 0) + 0xCu);
    setReg(ctx, 3, type);
    setReg(ctx, 2, 2); // the delay slot of the type-1 test
    if (type == 1)
    {
        call(rdram, ctx, runtime, 0x2675E8u);
        return retVoid(ctx);
    }
    if (type == 2)
    {
        setReg(ctx, 2, 0x131);
        call(rdram, ctx, runtime, 0x267630u);
        return retVoid(ctx);
    }
    const uint32_t error = stackFrame.at(0); // RwError { pluginID, errorCode }
    g.st32(error, 0x131);
    const uint32_t code = call(rdram, ctx, runtime, 0x24A120u, {1});
    g.st32(error + 4u, code);
    call(rdram, ctx, runtime, 0x24A068u, {error});
    ctx->pc = reg(ctx, 31);
}
