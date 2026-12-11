// 0x1A92D8 FindOrAddItem_1A92D8(self, key, value): the item for key in self's table (+0x1C, LookupByKey16_1A9418),
// or a new one made by the singleton (AddItem_1A96F8(GetSingleton_1A9F10(), key, value, self)) and put in the
// table (Call1A9438(table, item)). Returns the item or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A92D8, FindOrAddItem_1A92D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {19, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4), key = reg64(ctx, 5), value = reg64(ctx, 6);
    const uint32_t self = arg(ctx, 0);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x30u)), 16);
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x40u)), 16);
        std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x20u)), 16);
        std::memcpy(&ctx->r[19], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    setReg64(ctx, 17, selfReg);
    setReg64(ctx, 18, key);
    setReg64(ctx, 19, value);
    setReg(ctx, 4, g.ld32(self + 0x1Cu));
    call(rdram, ctx, runtime, 0x1A9418u, {}); // LookupByKey16_1A9418(table, key)
    if (reg64(ctx, 2) != 0)
        return finish();
    call(rdram, ctx, runtime, 0x1A9F10u, {}); // GetSingleton_1A9F10()
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, key);
    setReg64(ctx, 6, value);
    setReg64(ctx, 7, selfReg);
    call(rdram, ctx, runtime, 0x1AA240u, {}); // AddItem_1A96F8(singleton, key, value, self)
    const uint64_t item = reg64(ctx, 2);
    if (item == 0)
        return finish();
    setReg64(ctx, 16, item);
    setReg(ctx, 4, g.ld32(self + 0x1Cu));
    setReg64(ctx, 5, item);
    call(rdram, ctx, runtime, 0x1A9438u, {}); // Call1A9438(table, item)
    setReg64(ctx, 2, item);
    finish();
}
