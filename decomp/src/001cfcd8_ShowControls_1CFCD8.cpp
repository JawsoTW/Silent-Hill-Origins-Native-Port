// 0x1CFCD8 ShowControls_1CFCD8(): with the screen list at 0x339168, shows or hides its controls through each item's
// method +0xF8 (self, shown), the items found by 0x1B2650(list, name): when the flag at 0x339A08 is clear,
// 0x6A0938, 0x6A0948 and 0x6A0958 are shown, 0x6A0918 and 0x6A0928 only when +0x240 / +0x244 are set, and
// 0x6A0970, 0x6A0980 and 0x6A0990 hidden; when it is set, all the other way round (and the two optional ones hidden).
// The function list runs this entry on into the next functions; only this first function is written here.
// The item's method +0xF8 gets (self, flag); a2 still holds the method's address.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CFCD8, ShowControls_1CFCD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x40);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        g.st64(f.at(0x30u), q[0]);
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), q[2]);
        g.st64(f.at(0x28u), q[3]);
        g.st64(f.at(0x10u), q[4]);
        g.st64(f.at(0x18u), q[5]);
        g.st64(f.at(0x0u), reg64(ctx, 31));
    }
    const uint32_t list = g.ld32(0x339168u);
    if (list == 0)
    {
        setReg(ctx, 2, 0x340000u); // v0 keeps the address's upper half
        retVoid(ctx);
        return;
    }
    const uint32_t shown = g.ld32(0x339A08u) == 0 ? 1u : 0u;
    const uint32_t hidden = shown ^ 1u;
    auto show = [&](uint32_t name, uint32_t flag)
    {
        const uint32_t item = call(rdram, ctx, runtime, 0x1B2650u, {list, name});
        const uint32_t table = g.ld32(item + 0x258u);
        const uint32_t fn = g.ld32(table + 0xFCu);
        const uint32_t self = item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + 0xF8u))));
        call(rdram, ctx, runtime, fn, {self, flag, fn});
    };
    show(0x6A0938u, shown);
    show(0x6A0918u, shown != 0 && g.ld32(list + 0x240u) != 0 ? shown : 0u);
    show(0x6A0928u, shown != 0 && g.ld32(list + 0x244u) != 0 ? shown : 0u);
    show(0x6A0948u, shown);
    show(0x6A0958u, shown);
    show(0x6A0970u, hidden);
    show(0x6A0980u, hidden);
    show(0x6A0990u, hidden);
    retVoid(ctx);
}
