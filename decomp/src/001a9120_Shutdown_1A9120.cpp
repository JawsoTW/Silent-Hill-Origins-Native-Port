// 0x1A9120 Shutdown_1A9120(self): clears +0x28, calls the owner's (+0x18) virtual functions at slots +0x18 (with
// the owner) and +8 (with 3) when there is one, lets the table +0x1C know (Nothing_1A9410), deletes the table
// (DeletingArrayDtor_1A9488(table, 2), OperatorDelete) and clears +0x4C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9120, Shutdown_1A9120, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 17, reg64(ctx, 4));
    g.st32(self + 0x28u, 0u);
    const auto virtualCall = [&](uint32_t obj, uint32_t slot) {
        const uint32_t vtable = g.ld32(obj);
        setReg(ctx, 2, vtable);
        const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t fn = g.ld32(vtable + slot + 4u);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, obj + static_cast<uint32_t>(adjust));
        call(rdram, ctx, runtime, fn, {});
    };
    const uint32_t owner = g.ld32(self + 0x18u);
    setReg(ctx, 5, owner);
    virtualCall(owner, 0x18u); // owner->virtual +0x18(owner)
    const uint32_t owner2 = g.ld32(self + 0x18u);
    setReg(ctx, 6, owner2);
    setReg(ctx, 5, 3u);
    if (owner2 != 0)
        virtualCall(owner2, 0x8u); // owner->virtual +8(3, owner)
    setReg(ctx, 4, g.ld32(self + 0x1Cu));
    call(rdram, ctx, runtime, 0x1A9410u, {}); // Nothing_1A9410(table)
    const uint32_t table = g.ld32(self + 0x1Cu);
    setReg(ctx, 16, table);
    if (table != 0)
    {
        setReg(ctx, 4, table);
        setReg(ctx, 5, 2u);
        call(rdram, ctx, runtime, 0x1A9488u, {}); // DeletingArrayDtor_1A9488(table, 2)
        setReg(ctx, 4, table);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(table)
    }
    g.st32(self + 0x4Cu, 0u);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
