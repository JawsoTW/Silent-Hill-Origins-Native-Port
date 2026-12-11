// 0x24A378 ArrayAddSpace24A378(array, n) (RenderWare SLList-style array {data, count +4, capacity +8, itemSize +0xC}):
// when count + n doesn't fit below capacity the data grows to capacity + n + capacity / 4 items (RwRealloc, the hook
// at engine globals + 0x110; NULL = error 0x80000013 with the byte size (0x24A120 / 0x24A068), return NULL). Then
// count += n and the address of the first new item (data + old count * itemSize) is returned.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24A378, ArrayAddSpace24A378, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t array = arg(ctx, 0);
    const int32_t n = static_cast<int32_t>(arg(ctx, 1));
    const auto mult = [&](int32_t a, int32_t b) {
        const int64_t product = static_cast<int64_t>(a) * b;
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
        return static_cast<uint32_t>(product);
    };
    const auto grown = [&](int32_t capacity) { return capacity + n + capacity / 4; }; // sra of the rounded value
    const int32_t capacity = static_cast<int32_t>(g.ld32(array + 8u));
    if (!(static_cast<int32_t>(g.ld32(array + 4u)) + n < capacity))
    {
        const uint32_t bytes = mult(grown(capacity), static_cast<int32_t>(g.ld32(array + 0xCu)));
        setReg(ctx, 3, 0x730000);
        const uint32_t data = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {g.ld32(array), bytes});
        if (data == 0)
        {
            const int32_t cap = static_cast<int32_t>(g.ld32(array + 8u));
            const uint32_t size = mult(grown(cap), static_cast<int32_t>(g.ld32(array + 0xCu)));
            const uint32_t error = stackFrame.at(0);
            g.st32(error, 1);
            setReg(ctx, 6, 1);
            setReg(ctx, 7, g.ld32(array + 0xCu));
            setReg(ctx, 3, cap > -1 ? 1 : 0);
            call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size});
            g.st32(error + 4u, reg(ctx, 2));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
        g.st32(array, data);
        g.st32(array + 8u, static_cast<uint32_t>(grown(static_cast<int32_t>(g.ld32(array + 8u)))));
    }
    const int32_t count = static_cast<int32_t>(g.ld32(array + 4u));
    const uint32_t offset = mult(count, static_cast<int32_t>(g.ld32(array + 0xCu)));
    g.st32(array + 4u, static_cast<uint32_t>(count + n));
    setReg(ctx, 3, g.ld32(array + 0xCu));
    setReg(ctx, 4, static_cast<uint32_t>(count + n));
    setReg(ctx, 5, g.ld32(array));
    return ret(ctx, g.ld32(array) + offset);
}
