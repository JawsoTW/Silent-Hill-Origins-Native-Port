// 0x15E520 OpenListEntry(owner, key, user, reset): starts or finds the list entry of key in the current list set
// ([0x338668], StartOrGetList_165AB8) with a 0x20-byte description on the stack (callbacks 0x15E210, 0x15E0F8 and
// 0x15E0D0, user data at +0x1C) and owner+0xC. If the entry is live (+0x20) its slot byte is cleared (SetSlotByte
// 0x165718) and, with reset set, its node reset (ResetNode_165AF8). Answers the entry's first word.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15E520, OpenListEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), user = arg(ctx, 2);
    const uint64_t key = reg64(ctx, 5), reset = reg64(ctx, 7); // whole registers, as the game keeps them
    const Frame frame(ctx, 0x80);
    const uint32_t desc = frame.at(0);
    const int saves[6][2] = {{16, 0x70}, {17, 0x60}, {18, 0x50}, {20, 0x30}, {19, 0x40}, {31, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };

    setReg(ctx, 4, desc);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x20u);
    call(rdram, ctx, runtime, 0x3124F4u, {}); // memset
    const uint32_t lists = g.ld32(0x338668u);
    setReg64(ctx, 6, sext(g.ld32(owner + 0xCu)));
    g.st32(desc + 4u, 0x15E0F8u);
    setReg64(ctx, 5, key);
    g.st32(desc, 0x15E210u);
    setReg64(ctx, 4, sext(lists));
    setReg(ctx, 7, desc);
    g.st32(desc + 0xCu, 0x15E0D0u);
    setReg(ctx, 8, 0u);
    g.st32(desc + 0x1Cu, user);
    setReg(ctx, 9, 0u);
    call(rdram, ctx, runtime, 0x165AB8u, {}); // StartOrGetList_165AB8
    const uint32_t entry = static_cast<uint32_t>(reg64(ctx, 2));
    if (g.ld32(entry + 0x20u) == 0)
        return finish(g.ld32(entry));
    setReg64(ctx, 5, sext(g.ld32(entry)));
    setReg64(ctx, 4, sext(lists));
    setReg(ctx, 6, 0u);
    call(rdram, ctx, runtime, 0x165718u, {}); // SetSlotByte
    if (reset == 0)
        return finish(g.ld32(entry));
    setReg64(ctx, 5, sext(g.ld32(entry)));
    setReg64(ctx, 4, sext(lists));
    call(rdram, ctx, runtime, 0x165AF8u, {}); // ResetNode_165AF8
    finish(g.ld32(entry));
}
