// 0x1DD808 SetSlot33E680Clamped(obj, value): if obj is set and the word at obj + (word at 0x33E680) is not value
// (whole register compare): 0x255168(obj, 0x1DD8D0 (a callback), &value) with value on the stack (0x40-byte frame:
// return address at +0x10, s1 at +0x20, s0 at +0x30); the callback may change it; then that word = value clamped to
// 0..255.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD808, SetSlot33E680Clamped, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), value = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x40);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    g.st32(f.at(0), static_cast<uint32_t>(value));
    if (obj64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t cur = obj + g.ld32(0x33E680u);
    setReg(ctx, 2, cur);
    setReg(ctx, 5, 0x1E0000u);
    if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(cur)))) == value)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, 0x1DD8D0u);
    setReg(ctx, 6, f.at(0));
    call(rdram, ctx, runtime, 0x255168u);
    const int32_t v = static_cast<int32_t>(g.ld32(f.at(0)));
    int32_t clamped = v < 0x100 ? v : 0xFF;
    if (clamped < 0)
        clamped = 0;
    g.st32(obj + g.ld32(0x33E680u), static_cast<uint32_t>(clamped));
    ret(ctx, v < 0x100 ? 1u : 0u);
}
