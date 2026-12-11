// 0x1FF188 Dtor_6A35D0(obj, flags): destructor of a class with vtable 0x6A35D0 at +4: when the current reference
// (word 0x701A88) is not the one at 0x701A70 and its first word is set, it is released through 0x1FF460 with a
// stack pair {reference, obj}; then the references at 0x701A78 and 0x701A80 are dropped (0x1FEC30 ReleaseRef), the
// 0x5C0128 entries of 16 bytes at 0x702898 that point at obj (+0xC) are emptied (+0 = 0), and with flags & 1 the
// object is freed (0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF188, Dtor_6A35D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (0x1FF460 is handed a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16); // s1
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    g.st32(obj + 0x4u, 0x6A35D0u);
    const uint32_t pair = frame.at(0x0);
    g.st32(pair + 0x4u, obj);
    const uint32_t current = g.ld32(0x701A88u);
    g.st32(pair + 0x0u, current);
    if (current != g.ld32(0x701A70u) && g.ld32(current) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x701A78u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x701A80u});
    uint32_t v0 = 0x5C0000u; // what the game leaves in v0 (the last word it loaded)
    const int32_t count = static_cast<int32_t>(g.ld32(0x5C0128u));
    if (count > 0)
    {
        uint32_t entry = 0x702898u;
        for (uint32_t left = static_cast<uint32_t>(count); left != 0; --left, entry += 0x10u)
        {
            v0 = g.ld32(entry);
            if (v0 == 0)
                continue;
            v0 = g.ld32(entry + 0xCu);
            if (v0 == obj)
                g.st32(entry, 0);
        }
    }
    setReg(ctx, 2, v0);
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {obj, 1u});
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x30)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x20)), 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    retVoid(ctx);
}
