// 0x1C5550 HoldPanelResources(panel, hold): takes (hold set) or drops a hold on a panel's resources. After the
// children (ForEachChild6C_1AF2B8 with panel, hold) each of the five slots at +0x284 (0x44 apart: name, then the
// resource) and the name +0x3D4 (resource +0x3D0) with a name is looked up (FindResource_1B44D0), the answer stored,
// and a found resource's count +0x54 raised or lowered. The part +0x3B4, when set, is held too (Hold_1B6D90 with
// hold). Returns what the last call or count change left in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C5550, HoldPanelResources, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0), hold = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const int saves[5][2] = {{18, 0x20}, {19, 0x10}, {16, 0x40}, {17, 0x30}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    uint32_t v0 = callAt(0x1AF2B8u); // ForEachChild6C_1AF2B8 (panel, hold)
    // the resource named at nameAt into storeAt, its count moved by the hold
    const auto resolve = [&](uint32_t nameAt, uint32_t storeAt) {
        const uint32_t name = g.ld32(nameAt);
        if (name == 0)
            return;
        setReg(ctx, 4, name);
        const uint32_t res = callAt(0x1B44D0u); // FindResource_1B44D0
        v0 = res;
        g.st32(storeAt, res);
        if (res == 0)
            return;
        v0 = g.ld32(res + 0x54u) + (hold != 0 ? 1u : ~0u);
        g.st32(res + 0x54u, v0);
    };
    for (uint32_t i = 0; i < 5u; ++i)
        resolve(panel + 0x284u + 0x44u * i, panel + 0x288u + 0x44u * i);
    resolve(panel + 0x3D4u, panel + 0x3D0u);
    const uint32_t part = g.ld32(panel + 0x3B4u);
    if (part == 0)
        return finish(v0);
    setReg(ctx, 4, part);
    setReg(ctx, 5, hold);
    return finish(callAt(0x1B6D90u)); // Hold_1B6D90
}
