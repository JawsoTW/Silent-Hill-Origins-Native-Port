// 0x1BA468 DestroyLabelMenu(menu, flags): destructor of a label menu. Sets the vtable +0x258 = 0x69D5D8, deletes
// (OperatorDelete 0x2022E0) the six buffers +0x2B0..+0x2C4 and +0x338, destroys the label box +0x35C (its vtable
// +0xF8 slot +8) and the capture +0x360 (its vtable +0x6C slot +8) with 3, the dust +0x364 (Destroy_1BEA48 with 3),
// and for a name +0x398 deselects it ([0x338B2C], SelectByName_190338) and deletes it. The node list +0x2E0
// ({count, head +4, tail +8, vtable +0xC = 0x699500}) is emptied from the head: each node ({+4 next, +8 prev}) is
// unlinked and deleted and the count lowered. Ends with the base destructor (Destroy_1AEEA0 with menu, flags), whose
// answer it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BA468, DestroyLabelMenu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    const int saves[5][2] = {{17, 0x30}, {16, 0x40}, {18, 0x20}, {19, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    constexpr uint32_t kDelete = 0x2022E0u;
    setReg(ctx, 17, menu);
    setReg64(ctx, 19, flags);

    g.st32(menu + 0x258u, 0x69D5D8u);
    for (uint32_t i = 0; i < 6u; ++i)
    {
        const uint32_t slot = menu + 0x2B0u + 4u * i;
        setReg(ctx, 16, slot);
        setReg(ctx, 18, 4u - i); // the count-down register, already lowered
        const uint32_t buffer = g.ld32(slot);
        setReg(ctx, 4, buffer);
        if (buffer != 0)
        {
            callAt(kDelete);
            g.st32(slot, 0u);
        }
    }
    setReg(ctx, 16, menu + 0x2C8u);
    const uint32_t extra = g.ld32(menu + 0x338u);
    setReg(ctx, 4, extra);
    if (extra != 0)
    {
        callAt(kDelete);
        g.st32(menu + 0x338u, 0u);
    }
    // the label box and the capture: method +8 of their vtables, with 3
    const uint32_t parts[2][2] = {{0x35Cu, 0xF8u}, {0x360u, 0x6Cu}};
    for (const auto &p : parts)
    {
        const uint32_t part = g.ld32(menu + p[0]);
        setReg(ctx, 6, part);
        setReg(ctx, 5, 3u);
        if (part == 0)
            continue;
        const uint32_t vt = g.ld32(part + p[1]);
        setReg(ctx, 2, vt);
        setReg(ctx, 3, g.ld32(vt + 0xCu));
        setReg(ctx, 4, part + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 8u))));
        callAt(g.ld32(vt + 0xCu));
        g.st32(menu + p[0], 0u);
    }
    const uint32_t dust = g.ld32(menu + 0x364u);
    setReg(ctx, 4, dust);
    if (dust != 0)
    {
        setReg(ctx, 5, 3u);
        callAt(0x1BEA48u); // Destroy_1BEA48
        g.st32(menu + 0x364u, 0u);
    }
    const uint32_t name = g.ld32(menu + 0x398u);
    setReg(ctx, 5, name);
    setReg(ctx, 2, 0x340000u);
    if (name != 0)
    {
        setReg(ctx, 4, g.ld32(0x338B2Cu));
        callAt(0x190338u); // SelectByName_190338
        setReg(ctx, 4, g.ld32(menu + 0x398u));
        callAt(kDelete);
        g.st32(menu + 0x398u, 0u);
    }
    const uint32_t list = menu + 0x2E0u;
    setReg(ctx, 16, list);
    setReg(ctx, 2, 0x699500u);
    setReg(ctx, 3, g.ld32(list + 4u));
    g.st32(list + 0xCu, 0x699500u);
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
    setReg64(ctx, 5, flags);
    const uint32_t v0 = callAt(0x1AEEA0u); // Destroy_1AEEA0
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ret(ctx, v0);
}
