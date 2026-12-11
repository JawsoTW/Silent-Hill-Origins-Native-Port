// 0x1CE010 DestroyIconMenu(menu, flags): destructor of an icon menu. Sets the vtable +0x258 = 0x6A0380, destroys the
// range +0x260 (DeletingDtor_1B6D68 with 3) and deletes (OperatorDelete 0x2022E0) the buffers +0x290, +0x298,
// +0x2F8, the five at +0x2A0..+0x2B0 and the four at +0x2C8..+0x2D4, clearing each. Ends with the base destructor
// (Destroy_1AEEA0 with menu, flags), whose answer it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CE010, DestroyIconMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const int saves[6][2] = {{17, 0x40}, {20, 0x10}, {16, 0x50}, {18, 0x30}, {19, 0x20}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto drop = [&](uint32_t field) {
        const uint32_t p = g.ld32(field);
        setReg(ctx, 4, p);
        if (p == 0)
            return;
        callAt(0x2022E0u); // OperatorDelete
        g.st32(field, 0u);
    };
    setReg(ctx, 17, menu);
    setReg64(ctx, 20, flags);

    g.st32(menu + 0x258u, 0x6A0380u);
    const uint32_t range = g.ld32(menu + 0x260u);
    setReg(ctx, 4, range);
    if (range != 0)
    {
        setReg(ctx, 5, 3u);
        callAt(0x1B6D68u); // DeletingDtor_1B6D68
        g.st32(menu + 0x260u, 0u);
    }
    drop(menu + 0x290u);
    drop(menu + 0x298u);
    setReg(ctx, 19, menu + 0x2C8u);
    drop(menu + 0x2F8u);
    for (uint32_t i = 0; i < 5u; ++i)
    {
        setReg(ctx, 16, menu + 0x2A0u + 4u * i);
        setReg(ctx, 18, 3u - i);
        drop(menu + 0x2A0u + 4u * i);
    }
    for (uint32_t i = 0; i < 4u; ++i)
    {
        setReg(ctx, 16, menu + 0x2C8u + 4u * i);
        setReg(ctx, 18, 2u - i);
        drop(menu + 0x2C8u + 4u * i);
    }
    setReg(ctx, 4, menu);
    setReg64(ctx, 5, flags);
    const uint32_t v0 = callAt(0x1AEEA0u); // Destroy_1AEEA0
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, v0);
}
