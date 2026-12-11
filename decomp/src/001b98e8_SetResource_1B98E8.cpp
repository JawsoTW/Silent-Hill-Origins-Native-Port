// 0x1B98E8 SetResource_1B98E8(self, name): +0x268 = the resource named name (FindResource_1B44D0(name), its first
// word), or 0 when there is no name or no such resource.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B98E8, SetResource_1B98E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 16, reg64(ctx, 4));
    setReg64(ctx, 4, reg64(ctx, 5));
    uint32_t resource = 0;
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1B44D0u, {}); // FindResource_1B44D0(name)
        const uint32_t entry = static_cast<uint32_t>(reg64(ctx, 2));
        if (entry != 0)
        {
            resource = g.ld32(entry);
            setReg(ctx, 2, resource);
        }
    }
    g.st32(self + 0x268u, resource);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
