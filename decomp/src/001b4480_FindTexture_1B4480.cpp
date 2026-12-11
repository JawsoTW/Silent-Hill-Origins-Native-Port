// 0x1B4480 FindTexture_1B4480(dict, search): runs MatchTextureName_1B4438 over the dictionary's textures
// (RwTexDictionaryForAllTextures(dict, 0x1B4438, search)); returns dict when nothing was found (search+0 still 0),
// else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B4480, FindTexture_1B4480, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t dictReg = reg64(ctx, 4), searchReg = reg64(ctx, 5);
    const uint32_t search = arg(ctx, 1);
    setReg64(ctx, 16, searchReg);
    setReg64(ctx, 17, dictReg);
    setReg64(ctx, 6, searchReg);
    setReg(ctx, 5, 0x1B4438u);
    call(rdram, ctx, runtime, 0x22AC58u, {}); // RwTexDictionaryForAllTextures(dict, MatchTextureName_1B4438, search)
    const uint32_t found = g.ld32(search);
    setReg(ctx, 3, found);
    setReg64(ctx, 2, found == 0 ? dictReg : 0u);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
