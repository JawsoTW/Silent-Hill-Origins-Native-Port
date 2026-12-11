// 0x24A270 GrowArrayAppend24A270(array, hint): hands out the next element of a growable array (+0 data, +4 used,
// +8 capacity, +0xC element size). A full array grows by a quarter (capacity / 4, rounded toward zero) with the
// engine's realloc and the caller's hint. A failed realloc reports error 0x80000013 with the byte count and gives
// NULL; the array is left as it was.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

namespace
{
int32_t quarter(int32_t n) { return (n < 0 ? n + 3 : n) >> 2; } // signed n / 4, as the game works it out
int32_t multLo(R5900Context* ctx, int32_t a, int32_t b) // mult: rd, lo and hi
{
    const int64_t product = static_cast<int64_t>(a) * b;
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    return static_cast<int32_t>(product);
}
} // namespace

PS2X_DECOMP(0x24A270, GrowArrayAppend24A270, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t array = arg(ctx, 0), hint = arg(ctx, 1);
    const int32_t capacity = static_cast<int32_t>(g.ld32(array + 8u));
    if (!(static_cast<int32_t>(g.ld32(array + 4u)) < capacity))
    {
        const int32_t grown = capacity + quarter(capacity);
        const int32_t bytes = multLo(ctx, grown, static_cast<int32_t>(g.ld32(array + 0xCu)));
        const uint32_t data = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u),
                                   {g.ld32(array), static_cast<uint32_t>(bytes), hint, hint});
        if (data == 0)
        {
            const int32_t cap = static_cast<int32_t>(g.ld32(array + 8u));
            const uint32_t size = g.ld32(array + 0xCu);
            const int32_t q = quarter(cap);
            const int32_t failed = multLo(ctx, cap + q, static_cast<int32_t>(size));
            const uint32_t error = frame.at(0);
            g.st32(error, 1);
            setReg(ctx, 2, static_cast<uint32_t>(q));
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, static_cast<uint32_t>(failed), 1u, size}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
        g.st32(array, data);
        const int32_t cap = static_cast<int32_t>(g.ld32(array + 8u));
        g.st32(array + 8u, static_cast<uint32_t>(cap + quarter(cap)));
    }
    const int32_t used = static_cast<int32_t>(g.ld32(array + 4u));
    const int32_t offset = multLo(ctx, used, static_cast<int32_t>(g.ld32(array + 0xCu)));
    g.st32(array + 4u, static_cast<uint32_t>(used + 1));
    return ret(ctx, g.ld32(array) + static_cast<uint32_t>(offset));
}
