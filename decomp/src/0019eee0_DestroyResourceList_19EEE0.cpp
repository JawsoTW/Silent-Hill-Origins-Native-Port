// 0x19EEE0 DestroyResourceList_19EEE0(obj, flags): destructor of a resource holder whose resource is a list of
// items: sets the vtable +0x3C to 0x69A6A8, takes its size (+0x24) off its pool's total ([+0x38]+0xC) and off the
// global total [0x5C0160], FreeIfNotFound_1656B8([0x338668], obj), lets go of every item of the list +0x18
// (count +0, items +4; Release_5C0168(item, 0), a byte counter), deletes the item array and the list and runs
// the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19EEE0, DestroyResourceList_19EEE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x30}, {18, 0x20}, {19, 0x10}, {16, 0x40}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 7, 0x5C0000u);
    setReg64(ctx, 18, objReg);
    setReg(ctx, 8, 0x340000u);
    setReg64(ctx, 19, flagsReg);
    setReg(ctx, 2, 0x69A6A8u);
    g.st32(obj + 0x3Cu, 0x69A6A8u);
    setReg64(ctx, 5, objReg);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 17, 0u);
    setReg(ctx, 6, size);
    setReg(ctx, 3, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 4, g.ld32(0x338668u));
    setReg(ctx, 2, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    const uint32_t items = g.ld32(obj + 0x18u);
    setReg(ctx, 16, items);
    call(rdram, ctx, runtime, 0x1656B8u, {}); // FreeIfNotFound_1656B8([0x338668], obj)
    setReg(ctx, 2, g.ld32(items));
    if (g.ld32(items) != 0)
    {
        uint32_t i = 0;
        do
        {
            setReg(ctx, 3, g.ld32(items + 4u));
            setReg(ctx, 5, 0u);
            setReg(ctx, 2, (i << 2) + g.ld32(items + 4u));
            setReg(ctx, 4, g.ld32((i << 2) + g.ld32(items + 4u)));
            call(rdram, ctx, runtime, 0x201820u, {}); // Release_5C0168(item, 0)
            setReg(ctx, 3, i + 1u);
            i = (i + 1u) & 0xFFu;
            setReg(ctx, 17, i);
            setReg(ctx, 2, i < g.ld32(items) ? 1u : 0u);
        } while (i < g.ld32(items));
    }
    setReg(ctx, 4, g.ld32(items + 4u));
    call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(item array)
    setReg(ctx, 4, items);
    call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(list)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
