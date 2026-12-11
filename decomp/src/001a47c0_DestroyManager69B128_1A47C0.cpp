// 0x1A47C0 DestroyManager69B128_1A47C0(self, flags): destructor: vtable 0x69B128 (+4), releases the two singletons
// (Release_1AA000(GetSingleton_1A9F10()), Call1A53B8(GetSingleton_1AA4A0())), lets go of the message ids
// 0x6BF880 / 0x6F8880 / 0x6B4668 / 0x6F8180 (ReleaseRef), clears the refs 0x6B4668 / 0x6B4608 / 0x6F8180 /
// 0x6F8188 (ClearRef_1FEB08) and ends in the base destructor Dtor_6A35D0(self, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A47C0, DestroyManager69B128_1A47C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    static const struct { int reg; uint32_t at; } saves[] = {{18, 0x20}, {16, 0x40}, {17, 0x30}, {19, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0);
    setReg(ctx, 2, 0x69B128u);
    setReg64(ctx, 18, selfReg);
    setReg64(ctx, 19, flags);
    g.st32(self + 4u, 0x69B128u);
    call(rdram, ctx, runtime, 0x1A9F10u, {}); // GetSingleton_1A9F10()
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1AA000u, {}); // Release_1AA000(it)
    setReg(ctx, 16, 0x6B0000u);
    call(rdram, ctx, runtime, 0x1AA4A0u, {}); // GetSingleton_1AA4A0()
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1AA670u, {}); // Call1A53B8(it)
    const uint32_t ids[] = {0x6BF880u, 0x6F8880u, 0x6B4668u, 0x6F8180u};
    for (uint32_t id : ids)
    {
        if (id == 0x6B4668u)
            setReg(ctx, 16, id);
        if (id == 0x6F8180u)
            setReg(ctx, 17, id);
        setReg64(ctx, 4, selfReg);
        setReg(ctx, 5, id);
        call(rdram, ctx, runtime, 0x1FEC30u, {}); // ReleaseRef(self, id)
    }
    const uint32_t refs[] = {0x6B4668u, 0x6B4608u, 0x6F8180u, 0x6F8188u};
    for (uint32_t ref : refs)
    {
        setReg(ctx, 4, ref);
        call(rdram, ctx, runtime, 0x1FEB08u, {}); // ClearRef_1FEB08(ref)
    }
    setReg64(ctx, 4, selfReg);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u, {}); // Dtor_6A35D0(self, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x40u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x30u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[19], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
