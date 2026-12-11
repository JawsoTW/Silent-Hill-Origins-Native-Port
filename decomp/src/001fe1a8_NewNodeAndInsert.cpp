// 0x1FE1A8 NewNodeAndInsert(result, key, value): node = 0x202160(0x60) (allocate) {+0 value, +4 0, +8 0, +0xC 0,
// +0x50 0}; then 0x1FDCC0(&out, 0x1FCBC8(), &{key, node}) with the pair also copied at sp+0x20. Returns result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FE1A8, NewNodeAndInsert, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t result = arg(ctx, 0), key = arg(ctx, 1), value = arg(ctx, 2);
    Frame frame(ctx, 0x80);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[19], 16); // s3, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[17], 16); // s1, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[18], 16); // s2, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0x60u});
    g.st32(node + 0x0u, value);
    g.st32(node + 0x4u, 0);
    g.st32(node + 0x8u, 0);
    g.st32(node + 0x50u, 0);
    g.st32(node + 0xCu, 0);
    const uint32_t tree = call(rdram, ctx, runtime, 0x1FCBC8u);
    g.st32(frame.at(0x10), key);
    g.st32(frame.at(0x14), node);
    g.st32(frame.at(0x20), key);
    g.st32(frame.at(0x24), node);
    call(rdram, ctx, runtime, 0x1FDCC0u, {frame.at(0), tree, frame.at(0x10)});
    ret(ctx, result);
}
