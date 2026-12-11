// 0x200148 MapInsert_702C98(key, value): the function-local static map at 0x702C98 (guard 0x702CB8) is set up on
// first use (0x2000B0, destructor 0x1FF908 registered with atexit 0x314EB8). Looks key up with
// 0x1FFB50(&it, map, &key); only when it is not there (iterator == header) the pair {key, value} is inserted with
// 0x1FFF48(&result, map, &pair), whose result is returned; otherwise returns the header.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200148, MapInsert_702C98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t key = arg(ctx, 0), value = arg(ctx, 1);
    constexpr uint32_t kMap = 0x702C98u, kGuard = 0x702CB8u;
    Frame frame(ctx, 0x90);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16); // s0
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    g.st32(frame.at(0x40), key);
    if (g.ld32(kGuard) == 0)
    {
        call(rdram, ctx, runtime, 0x2000B0u, {kMap});
        g.st32(kGuard, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1FF908u});
    }
    call(rdram, ctx, runtime, 0x1FFB50u, {frame.at(0x0), kMap, frame.at(0x40)});
    const uint32_t header = g.ld32(kMap);
    g.st32(frame.at(0x10), header);
    if (g.ld32(frame.at(0x0)) != header)
    {
        ret(ctx, header);
        return;
    }
    g.st32(frame.at(0x34), value);
    g.st32(frame.at(0x30), g.ld32(frame.at(0x40)));
    call(rdram, ctx, runtime, 0x1FFF48u, {frame.at(0x20), kMap, frame.at(0x30)});
    retVoid(ctx);
}
