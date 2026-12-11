// 0x199760 DestroyStatics_199760(): the file's static destructor (called from the .dtors list): DoNothing_199188(1, 0xFFFF), the
// "destroy, all priorities" call of the file's statics function.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199760, DestroyStatics_199760, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0xFFFFu);
    call(rdram, ctx, runtime, 0x199188u, {}); // DoNothing_199188(1, 0xFFFF)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
