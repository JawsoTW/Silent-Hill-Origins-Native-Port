// 0x1614C0 DestroyObject6936C8_1614C0(obj, flags): destructor: sets its vtables (+0x3C = 0x6936C8, +0x34 =
// 0x6936E8), lets go of its two references +0x94 and +0x9C (ReleaseRef from +0x38, ClearRef), takes obj out of
// the list at [0x338648] (linked by +0xB4; the list is rebuilt from the others, in reverse order), sets
// [0x33864C] = 1, deletes the two reference objects (DeletingDtor_1FEFB0(ref, 2)) and runs Destroy_13C210(obj,
// flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1614C0, DestroyObject6936C8_1614C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    static const struct { int reg; uint32_t at; } saves[] = {{19, 0x20}, {17, 0x40}, {18, 0x30}, {20, 0x10}, {16, 0x50}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    constexpr uint32_t kList = 0x338648u;
    setReg64(ctx, 19, objReg);
    setReg(ctx, 2, 0x6936C8u);
    setReg(ctx, 3, 0x6936E8u);
    setReg(ctx, 18, obj + 0x38u);
    setReg(ctx, 17, obj + 0x94u);
    setReg64(ctx, 20, flagsReg);
    g.st32(obj + 0x3Cu, 0x6936C8u);
    g.st32(obj + 0x34u, 0x6936E8u);
    setReg(ctx, 16, obj + 0x9Cu);
    for (uint32_t ref : {obj + 0x94u, obj + 0x9Cu})
    {
        setReg(ctx, 5, ref);
        setReg(ctx, 4, obj + 0x38u);
        call(rdram, ctx, runtime, 0x1FEC30u, {}); // ReleaseRef(obj+0x38, ref)
        setReg(ctx, 4, ref);
        call(rdram, ctx, runtime, 0x1FEB08u, {}); // ClearRef_1FEB08(ref)
    }
    setReg(ctx, 2, 0x340000u);
    uint32_t node = g.ld32(kList);
    setReg(ctx, 4, node);
    g.st32(kList, 0u);
    if (node != 0)
    {
        setReg(ctx, 5, 0x340000u);
        for (;;)
        {
            setReg(ctx, 3, node);
            const uint32_t next = g.ld32(node + 0xB4u);
            setReg(ctx, 4, next);
            if (node != obj)
            {
                setReg(ctx, 2, g.ld32(kList));
                g.st32(node + 0xB4u, g.ld32(kList));
                g.st32(kList, node);
            }
            if (next == 0)
                break;
            node = next;
        }
        setReg(ctx, 3, 0u);
    }
    setReg(ctx, 3, 1u);
    setReg(ctx, 2, 0x340000u);
    g.st32(0x33864Cu, 1u);
    for (uint32_t ref : {obj + 0x9Cu, obj + 0x94u})
    {
        setReg(ctx, 4, ref);
        setReg(ctx, 5, 2u);
        call(rdram, ctx, runtime, 0x1FEFB0u, {}); // DeletingDtor_1FEFB0(ref, 2)
    }
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x13C210u, {}); // Destroy_13C210(obj, flags)
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
