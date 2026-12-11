// 0x1F4298 CallWithStates6And8Cleared(obj): with the state functions at 0x730FD8 (+0x10 set(id, value), +0x14
// get(id, &value)): saves states 6 and 8 on the stack, sets both to 0, runs 0x1F39E0(obj->target (+0x10), &x, &y)
// on stack copies of the floats at obj+0x18 / +0x1C (only when there is a target), then calls set(6, &saved6) and
// set(8, &saved8) with the addresses of the saved values, as the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4298, CallWithStates6And8Cleared, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    constexpr uint32_t kStateFns = 0x730FD8u;
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16); // s2
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t saved6 = frame.at(0x0), saved8 = frame.at(0x4), x = frame.at(0x8), y = frame.at(0xC);
    call(rdram, ctx, runtime, g.ld32(kStateFns + 0x14u), {6u, saved6});
    call(rdram, ctx, runtime, g.ld32(kStateFns + 0x14u), {8u, saved8});
    call(rdram, ctx, runtime, g.ld32(kStateFns + 0x10u), {6u, 0u});
    call(rdram, ctx, runtime, g.ld32(kStateFns + 0x10u), {8u, 0u});
    const uint32_t xBits = g.ld32(obj + 0x18u), yBits = g.ld32(obj + 0x1Cu);
    std::memcpy(&ctx->f[0], &xBits, 4);
    std::memcpy(&ctx->f[1], &yBits, 4);
    const uint32_t target = g.ld32(obj + 0x10u);
    st32(rdram, x, xBits);
    st32(rdram, y, yBits);
    if (target != 0)
        call(rdram, ctx, runtime, 0x1F39E0u, {target, x, y});
    call(rdram, ctx, runtime, g.ld32(kStateFns + 0x10u), {6u, saved6});
    call(rdram, ctx, runtime, g.ld32(kStateFns + 0x10u), {8u, saved8});
    // the epilogue reloads ra from the frame (a callee writing through &y can reach it, just past y)
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    retVoid(ctx);
}
