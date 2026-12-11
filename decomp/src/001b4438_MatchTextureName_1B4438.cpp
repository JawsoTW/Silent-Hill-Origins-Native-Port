// 0x1B4438 MatchTextureName_1B4438(texture, search): a texture dictionary callback; search = {+0 found, +4 the
// name}. When the texture's name (+0x10) is the wanted one (strcasecmp) it stores the texture in search+0 and
// returns 0 (stop); otherwise it returns the texture (go on).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B4438, MatchTextureName_1B4438, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t textureReg = reg64(ctx, 4), searchReg = reg64(ctx, 5);
    const uint32_t texture = arg(ctx, 0), search = arg(ctx, 1);
    setReg64(ctx, 16, textureReg);
    setReg64(ctx, 17, searchReg);
    setReg(ctx, 4, texture + 0x10u);
    setReg(ctx, 5, search + 4u);
    call(rdram, ctx, runtime, 0x317258u, {}); // strcasecmp(texture+0x10, search+4)
    const bool same = reg64(ctx, 2) == 0;
    setReg64(ctx, 2, textureReg);
    if (same)
    {
        g.st32(search, texture);
        setReg(ctx, 2, 0u);
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
