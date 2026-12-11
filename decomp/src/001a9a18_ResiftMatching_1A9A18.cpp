// 0x1A9A18 ResiftMatching_1A9A18(heap, key): heap = {+4 items[0x80], +0x204 count}. Goes through the items and
// sifts up each one whose first word is key's first word (HeapSiftUpByFloatC(items, index, 0, item, 0)), for when
// its value has changed.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9A18, ResiftMatching_1A9A18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    static const struct { int reg; uint32_t at; } saves[] = {{19, 0x20}, {20, 0x10}, {16, 0x50}, {17, 0x40}, {18, 0x30}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t heap = arg(ctx, 0), key = arg(ctx, 1);
    setReg64(ctx, 19, reg64(ctx, 4));
    const uint32_t items = heap + 4u;
    setReg(ctx, 7, items);
    const auto end = [&]() { return items + (g.ld32(items + 0x200u) << 2); };
    setReg(ctx, 2, end());
    setReg64(ctx, 20, reg64(ctx, 5));
    if (items != end())
    {
        setReg(ctx, 18, items);
        uint32_t at = items;
        setReg(ctx, 4, g.ld32(at));
        for (;;)
        {
            const uint32_t item = g.ld32(at);
            setReg(ctx, 17, items);
            setReg(ctx, 3, g.ld32(key));
            setReg(ctx, 2, g.ld32(item));
            const uint32_t next = at + 4u;
            setReg(ctx, 16, next);
            if (g.ld32(item) == g.ld32(key))
            {
                setReg(ctx, 7, item);
                setReg(ctx, 5, static_cast<uint32_t>((static_cast<int32_t>(next - items) >> 2) - 1));
                setReg(ctx, 4, items);
                setReg(ctx, 6, 0u);
                setReg(ctx, 8, 0u);
                call(rdram, ctx, runtime, 0x1A9BA0u, {}); // HeapSiftUpByFloatC(items, index, 0, item, 0)
            }
            setReg(ctx, 7, next);
            setReg(ctx, 2, end());
            if (next == end())
                break;
            at = next;
            setReg(ctx, 4, g.ld32(at));
        }
    }
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
