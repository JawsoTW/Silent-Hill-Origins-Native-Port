// 0x16A480 DestroyStatics_16A480(): the file's static destructor (called from the .dtors list): FileStatics_16A1E8(1, 0xFFFF), the
// "destroy, all priorities" call of the file's statics function.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16A480, DestroyStatics_16A480, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0xFFFFu);
    call(rdram, ctx, runtime, 0x16A1E8u, {}); // FileStatics_16A1E8(1, 0xFFFF)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
