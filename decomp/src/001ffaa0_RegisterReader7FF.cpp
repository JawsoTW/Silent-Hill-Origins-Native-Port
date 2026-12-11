// 0x1FFAA0 RegisterReader7FF(): puts {0x7FF, 0x2001E8 (ReadIntoTempBuffer)} into the function-local static map at
// 0x702C98 (guard 0x702CB8; set up on first use with 0x2000B0, destructor 0x1FF908 via atexit 0x314EB8) unless
// key 0x7FF is already there (lookup 0x1FFB50, insert 0x1FFF48), like MapInsert_702C98. Returns the header when
// it was there, else the insert's result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FFAA0, RegisterReader7FF, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kMap = 0x702C98u, kGuard = 0x702CB8u, kKey = 0x7FFu, kReader = 0x2001E8u;
    Frame frame(ctx, 0x90);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16); // s0
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    st32(rdram, frame.at(0x40), kKey);
    if (g.ld32(kGuard) == 0)
    {
        call(rdram, ctx, runtime, 0x2000B0u, {kMap});
        g.st32(kGuard, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1FF908u});
    }
    call(rdram, ctx, runtime, 0x1FFB50u, {frame.at(0x0), kMap, frame.at(0x40)});
    const uint32_t header = g.ld32(kMap);
    st32(rdram, frame.at(0x10), header);
    if (ld32(rdram, frame.at(0x0)) != header)
    {
        ret(ctx, header);
        return;
    }
    st32(rdram, frame.at(0x34), kReader);
    st32(rdram, frame.at(0x30), ld32(rdram, frame.at(0x40)));
    call(rdram, ctx, runtime, 0x1FFF48u, {frame.at(0x20), kMap, frame.at(0x30)});
    retVoid(ctx);
}
