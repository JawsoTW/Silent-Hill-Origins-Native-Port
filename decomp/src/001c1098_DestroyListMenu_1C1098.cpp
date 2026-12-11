// 0x1C1098 DestroyListMenu(menu, flags): destructor of a list menu. Sets the vtable +0x258 = 0x69DC10, deletes the
// buffer +0x454 (OperatorDelete 0x2022E0) and the items (FreeItems_1C1780). The node list +0x314 ({count, head +4,
// tail +8, vtable +0xC = 0x69DD20}) is emptied from the head: each node ({+4 next, +8 prev}) is unlinked and deleted
// and the count lowered. Ends with the base destructor (Destroy_1AEEA0 with menu, flags), whose answer it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C1098, DestroyListMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const int saves[4][2] = {{17, 0x20}, {18, 0x10}, {16, 0x30}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    constexpr uint32_t kDelete = 0x2022E0u;

    g.st32(menu + 0x258u, 0x69DC10u);
    const uint32_t buffer = g.ld32(menu + 0x454u);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
    {
        callAt(kDelete);
        g.st32(menu + 0x454u, 0u);
    }
    setReg(ctx, 4, menu);
    callAt(0x1C1780u); // FreeItems_1C1780
    const uint32_t list = menu + 0x314u;
    g.st32(list + 0xCu, 0x69DD20u);
    while (g.ld32(list + 4u) != 0)
    {
        const uint32_t node = g.ld32(list + 4u);
        const uint32_t prev = g.ld32(node + 8u), next = g.ld32(node + 4u);
        if (prev == 0)
            g.st32(list + 4u, next);
        else
            g.st32(prev + 4u, next);
        const uint32_t after = g.ld32(node + 4u), before = g.ld32(node + 8u);
        if (after == 0)
            g.st32(list + 8u, before);
        else
            g.st32(after + 8u, before);
        setReg(ctx, 4, node);
        callAt(kDelete);
        g.st32(list, g.ld32(list) - 1u);
    }
    setReg(ctx, 4, menu);
    setReg(ctx, 5, flags);
    return finish(callAt(0x1AEEA0u)); // Destroy_1AEEA0
}
