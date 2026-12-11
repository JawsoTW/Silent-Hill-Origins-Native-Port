// 0x1F4178 DestroyRefOwner_1F4178(obj, flags): destructor body: obj+0x24 = 0 and the vtable word (+4) = 0x6A27A8;
// releases obj's reference (0x1FEC30 ReleaseRef(obj, 0x6F8918)); then destroys each child in the list at
// (obj+0x10)+0x1C, linked by +0x24, with its virtual destructor (the vtable at +0x30: this-offset s16 +8, function
// +0xC; called with 3); then 0x1FF188 (Dtor_6A35D0)(obj, flags) and returns what that gives.
// Starts past six dead instructions of the 0x1F4160 entry. 0x40-byte frame: ra +0, s2 +0x10, s1 +0x20, s0 +0x30
// (128-bit saves).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x1F4178, DestroyRefOwner_1F4178, ps2x_decomp::Calls)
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
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    sq(17, sp + 0x20u);
    sq(18, sp + 0x10u);
    sq(16, sp + 0x30u);
    g.st64(sp, reg64(ctx, 31));
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 17, reg64(ctx, 4));
    setReg64(ctx, 18, reg64(ctx, 5));
    g.st32(obj + 0x24u, 0u);
    g.st32(obj + 4u, 0x6A27A8u);
    setReg(ctx, 2, 0x6A27A8u);
    setReg(ctx, 5, 0x6F8918u);
    call(rdram, ctx, runtime, 0x1FEC30u); // ReleaseRef(obj, 0x6F8918)
    const uint32_t owner = g.ld32(obj + 0x10u);
    setReg(ctx, 2, owner);
    uint32_t child = g.ld32(owner + 0x1Cu);
    setReg(ctx, 6, child);
    setReg64(ctx, 4, reg64(ctx, 17));
    while (child != 0)
    {
        const uint32_t next = g.ld32(child + 0x24u);
        setReg(ctx, 16, next);
        const uint32_t vtable = g.ld32(child + 0x30u);
        setReg(ctx, 2, vtable);
        setReg(ctx, 5, 3u);
        const uint32_t fn = g.ld32(vtable + 0xCu);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, child + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 8u)))));
        call(rdram, ctx, runtime, fn); // virtual destructor (this, 3)
        child = next;
        setReg64(ctx, 6, reg64(ctx, 16));
        setReg64(ctx, 4, reg64(ctx, 17));
    }
    setReg64(ctx, 5, reg64(ctx, 18));
    call(rdram, ctx, runtime, 0x1FF188u); // Dtor_6A35D0(obj, flags)
    lq(16, sp + 0x30u);
    lq(17, sp + 0x20u);
    lq(18, sp + 0x10u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
