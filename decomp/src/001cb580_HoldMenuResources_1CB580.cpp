// 0x1CB580 HoldMenuResources(menu, hold): takes (hold set) or drops a hold on a menu's three resources. After the
// children (ForEachChild6C_1AF2B8 with menu, hold) the names +0x2AC / +0x2B0 / +0x2B4 that are set are looked up
// (FindResource_1B44D0) into +0x2B8 / +0x2BC / +0x2C0 and a found resource's count +0x54 raised or lowered. The
// part +0x260, when set, is held too (Hold_1B6D90 with hold). Returns what the last call or count change left in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CB580, HoldMenuResources, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), hold = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const int saves[3][2] = {{16, 0x20}, {17, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    uint32_t v0 = callAt(0x1AF2B8u); // ForEachChild6C_1AF2B8 (menu, hold)
    for (uint32_t k = 0; k < 3u; ++k)
    {
        const uint32_t name = g.ld32(menu + 0x2ACu + 4u * k);
        if (name == 0)
            continue;
        setReg(ctx, 4, name);
        const uint32_t res = callAt(0x1B44D0u); // FindResource_1B44D0
        v0 = res;
        g.st32(menu + 0x2B8u + 4u * k, res);
        // the third one tests its name again instead of the answer, so a missing resource changes the word at 0x54
        if ((k < 2u ? res : g.ld32(menu + 0x2B4u)) == 0)
            continue;
        v0 = g.ld32(res + 0x54u) + (hold != 0 ? 1u : ~0u);
        g.st32(res + 0x54u, v0);
    }
    const uint32_t part = g.ld32(menu + 0x260u);
    if (part == 0)
        return finish(v0);
    setReg(ctx, 4, part);
    setReg(ctx, 5, hold);
    return finish(callAt(0x1B6D90u)); // Hold_1B6D90
}
