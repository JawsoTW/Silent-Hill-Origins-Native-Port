// 0x1B9280 SetNumberedName_1B9280(obj): builds the name prefix (+0x2AC) + number (+0x264) in a cleared 0x80-byte
// stack buffer, with a leading 0 below 10 ("%s0%d" 0x69CE40, else "%s%d" 0x69CE48); obj+0x26C = its hash
// (0x1F3648(name, 0)); then ResetBody_1B87E0(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B9280, SetNumberedName_1B9280, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0); // the name buffer at +0
    const uint32_t obj = arg(ctx, 0), name = frame.at(0);
    // the game's saves (s0 at +0x90, ra at +0x80): a callee further down reads this stack again
    std::memcpy(mem(rdram, frame.at(0x90u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x80u)), &ctx->r[31], 8);
    setReg(ctx, 16, obj);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0u, 0x80u});
    const int32_t number = static_cast<int32_t>(g.ld32(obj + 0x264u));
    call(rdram, ctx, runtime, 0x313F10u,
         {name, number < 10 ? 0x69CE40u : 0x69CE48u, g.ld32(obj + 0x2ACu), static_cast<uint32_t>(number)});
    g.st32(obj + 0x26Cu, call(rdram, ctx, runtime, 0x1F3648u, {name, 0u}));
    call(rdram, ctx, runtime, 0x1B87E0u, {obj});
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x90u)), 16);
    retVoid(ctx);
}
