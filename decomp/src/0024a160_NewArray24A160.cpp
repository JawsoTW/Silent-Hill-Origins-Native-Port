// 0x24A160 NewArray(capacity, hint): a 0x10-byte header (RwMalloc, hint 0x30000) = {items, count 0, item size
// 0x14, capacity} and capacity * 0x14 bytes of items (RwMalloc, hint | 0x1000000). Out of memory reports error
// {1, 0x24A120(0x80000013, bytes)} (RwFreeing the header when the items failed) and returns NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24A160, NewArray24A160, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t capacity = arg(ctx, 0), hint = arg(ctx, 1);
    const uint32_t error = stackFrame.at(0);
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(p)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(p >> 32)));
        return static_cast<uint32_t>(p);
    };
    const auto report = [&](uint32_t bytes) {
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };
    const uint32_t header = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {0x10, 0x30000u});
    if (header == 0) {
        report(0x10);
        return ret(ctx, 0);
    }
    g.st32(header + 4u, 0);
    const uint32_t bytes = mult(capacity, 0x14);
    g.st32(header + 8u, 0x14);
    g.st32(header + 0xCu, capacity);
    const uint32_t items = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc),
                                {bytes, hint | 0x1000000u});
    g.st32(header, items);
    if (items != 0)
        return ret(ctx, header);
    report(mult(g.ld32(header + 8u), g.ld32(header + 0xCu)));
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {header});
    return ret(ctx, 0);
}
