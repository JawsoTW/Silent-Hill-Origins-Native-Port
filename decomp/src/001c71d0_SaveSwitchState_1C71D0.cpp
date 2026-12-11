// 0x1C71D0 SaveSwitchState(panel): closes a switch panel and saves its switches. Clears +0x20 and calls the
// sub-object +0x264's method at vtable (+0x34) +0x40 / +0x44 when +0x298 is set, else +0x48 / +0x4C. The switch block
// +0x44 gets +0x1E0..+0x1EC, +0xF4, +0x2C and +0x1D0 set to 1. The eight switches +0x278.. are packed four bits each
// (switch i at bit 4i) and stored under the name [0x3398EC] in the save table (FindOrCreate_6B4144 0x1F48D0,
// FindOrAddByName 0x1F4F58 with 1, Call1F5080Mode3Ref 0x1F4C08 with 0x69F2C8). Returns what the last call returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C71D0, SaveSwitchState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t panel = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const int saves[4][2] = {{16, 0x30}, {17, 0x20}, {18, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };

    g.st32(panel + 0x20u, 0u);
    const uint32_t sub = g.ld32(panel + 0x264u);
    const uint32_t vtable = g.ld32(sub + 0x34u);
    const uint32_t slot = g.ld32(panel + 0x298u) != 0 ? 0x40u : 0x48u;
    setReg(ctx, 5, sub);
    setReg(ctx, 4, sub + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + slot)))));
    callAt(g.ld32(vtable + slot + 4u));
    for (uint32_t i = 4; i < 8u; ++i)
        g.st32(g.ld32(panel + 0x44u) + 4u * i + 0x1D0u, 1u);
    g.st32(g.ld32(panel + 0x44u) + 0xF4u, 1u);
    g.st32(g.ld32(panel + 0x44u) + 0x2Cu, 1u);
    g.st32(g.ld32(panel + 0x44u) + 0x1D0u, 1u);
    uint32_t bits = 0;
    for (uint32_t i = 0; i < 8u; ++i)
        bits |= g.ld32(panel + 0x278u + 4u * i) << (4u * i);
    setReg(ctx, 4, 0u);
    setReg(ctx, 5, 8u);
    setReg(ctx, 6, panel + 0x298u);
    setReg(ctx, 7, bits);
    const uint32_t name = g.ld32(0x3398ECu);
    const uint32_t table = callAt(0x1F48D0u); // FindOrCreate_6B4144
    if (table == 0)
        return finish(0u);
    setReg(ctx, 4, table);
    setReg(ctx, 5, name);
    setReg(ctx, 6, 1u);
    const uint32_t entry = callAt(0x1F4F58u); // FindOrAddByName
    if (entry == 0)
        return finish(0u);
    setReg(ctx, 4, entry);
    setReg(ctx, 5, 0x69F2C8u);
    setReg(ctx, 6, bits);
    return finish(callAt(0x1F4C08u)); // Call1F5080Mode3Ref
}
