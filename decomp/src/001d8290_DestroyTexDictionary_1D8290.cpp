// 0x1D8290 DestroyTexDictionary_1D8290(dict): RwTexDictionaryDestroy(dict), returning dict.
// (Its funcs2 start 0x1D8278 is the previous functions' last stack fixups.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8290, DestroyTexDictionary_1D8290, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x0u)), &ctx->r[31], 8);
    const uint64_t dict = reg64(ctx, 4);
    setReg64(ctx, 16, dict);
    call(rdram, ctx, runtime, 0x22ABB0u, {}); // RwTexDictionaryDestroy(dict)
    setReg64(ctx, 2, dict);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x0u)), 8);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    retVoid(ctx);
}
