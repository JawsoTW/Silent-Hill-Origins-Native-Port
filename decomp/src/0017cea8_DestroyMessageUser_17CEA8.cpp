// 0x17CEA8 DestroyMessageUser_17CEA8(obj, flags): destructor: sets the vtable +4 to 0x697358, hands back what +8
// holds (TakeField8_17CFC0), lets go of its references to the message words 0x6BF880, 0x6BF928 and 0x6BF930
// (ReleaseRef(obj, word)), clears the message words 0x6BF8E8..0x6BF930 (ClearRef_1FEB08, in the game's order),
// then DoNothing_17D008(obj) and the base destructor Dtor_6A35D0(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17CEA8, DestroyMessageUser_17CEA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {19, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x697358u);
    setReg64(ctx, 16, objReg);
    setReg64(ctx, 19, flagsReg);
    g.st32(obj + 4u, 0x697358u);
    call(rdram, ctx, runtime, 0x17CFC0u, {}); // TakeField8_17CFC0(obj)
    setReg(ctx, 18, 0x6BF928u);
    setReg(ctx, 17, 0x6BF930u);
    for (uint32_t word : {0x6BF880u, 0x6BF928u, 0x6BF930u})
    {
        setReg64(ctx, 4, objReg);
        setReg(ctx, 5, word);
        call(rdram, ctx, runtime, 0x1FEC30u, {}); // ReleaseRef(obj, word)
    }
    for (uint32_t word : {0x6BF8E8u, 0x6BF8F0u, 0x6BF8F8u, 0x6BF900u, 0x6BF908u, 0x6BF910u, 0x6BF920u, 0x6BF918u, 0x6BF928u, 0x6BF930u})
    {
        setReg(ctx, 4, word);
        call(rdram, ctx, runtime, 0x1FEB08u, {}); // ClearRef_1FEB08(word)
    }
    setReg64(ctx, 4, objReg);
    call(rdram, ctx, runtime, 0x17D008u, {}); // DoNothing_17D008(obj)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x1FF188u, {}); // Dtor_6A35D0(obj, flags)
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
