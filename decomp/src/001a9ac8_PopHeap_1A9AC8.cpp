// 0x1A9AC8 PopHeap_1A9AC8(heap): heap = {+4 items[0x80], +0x204 count}. Takes the top item: moves it to the last
// slot and sifts the last item down from the top (SiftHeap_1A9C20(items, 0, count - 1, last, 0)), clears
// items[count] when that is inside the array, lowers the count and returns the old top.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9AC8, PopHeap_1A9AC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t heap = arg(ctx, 0);
    const uint32_t items = heap + 4u;
    setReg(ctx, 5, 0u);
    setReg(ctx, 8, 0u);
    setReg(ctx, 16, items);
    const uint32_t top = g.ld32(heap + 4u);
    setReg(ctx, 17, top);
    const uint32_t end = items + (g.ld32(items + 0x200u) << 2);
    setReg(ctx, 2, end);
    setReg(ctx, 4, items);
    setReg(ctx, 7, g.ld32(end - 4u));
    g.st32(end - 4u, top);
    setReg(ctx, 6, static_cast<uint32_t>(static_cast<int32_t>(end - 4u - items) >> 2));
    call(rdram, ctx, runtime, 0x1A9C20u, {}); // SiftHeap_1A9C20(items, 0, count - 1, last, 0)
    const uint32_t count = g.ld32(items + 0x200u);
    setReg(ctx, 2, count << 2);
    if (count < 0x80u)
    {
        setReg(ctx, 2, items + (count << 2));
        g.st32(items + (count << 2), 0u);
    }
    const uint32_t left = g.ld32(items + 0x200u) - 1u;
    setReg(ctx, 3, left);
    g.st32(items + 0x200u, left);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg(ctx, 2, top);
    retVoid(ctx);
}
