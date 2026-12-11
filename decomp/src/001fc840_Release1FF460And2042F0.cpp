// 0x1FC840 Release1FF460And2042F0(obj): ref = {word 0x701A90, obj} on the stack; unless ref.p is the shared empty
// one (word 0x701A70) or *ref.p is 0, 0x1FF460(&ref). Then 0x2042F0(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC840, Release1FF460And2042F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    Frame frame(ctx, 0x30);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t ref = frame.at(0);
    const uint32_t p = ld32(rdram, 0x701A90u);
    const uint32_t empty = ld32(rdram, 0x701A70u);
    st32(rdram, ref, p);
    st32(rdram, ref + 4u, obj);
    setReg(ctx, 5, p);
    setReg(ctx, 3, 0x700000u);
    setReg(ctx, 2, empty);
    if (p != empty)
    {
        const uint32_t first = ld32(rdram, p);
        setReg(ctx, 2, first);
        if (first != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {ref});
    }
    call(rdram, ctx, runtime, 0x2042F0u, {obj});
    retVoid(ctx);
}
