// 0x1A99B8 PushHeap_1A99B8(heap, item): heap = {+4 items[0x80], +0x204 count}. Appends item and sifts it up
// (HeapSiftUpByFloatC(items, count - 1, 0, item, 0)).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A99B8, PushHeap_1A99B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t heap = arg(ctx, 0), item = arg(ctx, 1);
    setReg64(ctx, 7, reg64(ctx, 4));
    const uint32_t items = heap + 4u;
    setReg(ctx, 4, items);
    setReg(ctx, 6, 0u);
    setReg(ctx, 8, 0u);
    const uint32_t count = g.ld32(heap + 0x204u);
    const uint32_t slot = items + (count << 2);
    setReg(ctx, 2, slot);
    setReg(ctx, 3, count + 1u);
    g.st32(slot, item);
    g.st32(heap + 0x204u, count + 1u);
    const uint32_t bytes = g.ld32(items + 0x200u) << 2;
    const uint32_t end = items + bytes;
    setReg(ctx, 9, end);
    setReg(ctx, 7, g.ld32(end - 4u));
    setReg(ctx, 5, static_cast<uint32_t>((static_cast<int32_t>(bytes) >> 2) - 1));
    call(rdram, ctx, runtime, 0x1A9BA0u, {}); // HeapSiftUpByFloatC(items, count - 1, 0, the new item, 0)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
