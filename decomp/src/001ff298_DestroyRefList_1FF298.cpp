// 0x1FF298 DestroyRefList_1FF298(holder): s = holder's handle (+0); unless it is the null handle (word 0x701A70),
// keeps destroying the first entry of s's list (+0): its object (+8, the vtable at +4: this-offset s16 +8,
// function +0xC; called with 3), until the list is empty. An entry with no object (+8 = 0) is read again and again,
// as in the game. Writes {s, 0} at sp+0 / +4 (a local iterator). Returns the last call's v0, else the handle loaded
// last. 0x30-byte frame: ra +0x10, s0 +0x20 (128-bit save).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x1FF298, DestroyRefList_1FF298, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto lq = [&](int r, uint32_t a) {
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->r[r], w, 16);
    };
    const auto sq = [&](int r, uint32_t a) {
        uint64_t w[2];
        std::memcpy(w, &ctx->r[r], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x10u, reg64(ctx, 31));
    sq(16, sp + 0x20u);
    const uint32_t s = g.ld32(arg(ctx, 0));
    setReg(ctx, 16, s);
    const uint32_t null = g.ld32(0x701A70u);
    setReg(ctx, 2, null);
    if (s != null)
    {
        g.st32(sp, s);
        g.st32(sp + 4u, 0u);
        for (;;)
        {
            const uint32_t entry = g.ld32(s);
            setReg(ctx, 4, entry);
            if (entry == 0)
                break;
            const uint32_t object = g.ld32(entry + 8u);
            setReg(ctx, 6, object);
            setReg(ctx, 5, 3u);
            if (object == 0)
                continue;
            const uint32_t vtable = g.ld32(object + 4u);
            setReg(ctx, 2, vtable);
            const uint32_t fn = g.ld32(vtable + 0xCu);
            setReg(ctx, 3, fn);
            setReg(ctx, 4, object + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 8u)))));
            call(rdram, ctx, runtime, fn); // virtual destructor (this, 3)
        }
    }
    lq(16, sp + 0x20u);
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    retVoid(ctx);
}
