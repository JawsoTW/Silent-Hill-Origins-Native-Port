// 0x1A8D18 PumpItems_1A8D18(self, most): unless self is done (+0x20), takes up to `most` items from its source
// (+0x18): while the source isn't empty (its virtual +0x38), it takes the next item (source virtual +0x30) and asks
// self (virtual functions of the vtable at +0x50) whether it wants it (+0x38): an unwanted item is handed to +0x40
// and counts toward `most`; a wanted one is opened (+0x48, the result kept in +0x10) and ends the pump: started
// (+0x24 = 1) when it opened, otherwise done. An empty source also ends it as done (+0x20 = 1, +0x24 = +0x28 = 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8D18, PumpItems_1A8D18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    static const struct { int reg; uint32_t at; } saves[] = {{16, 0x50}, {20, 0x10}, {17, 0x40}, {18, 0x30}, {19, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    const uint64_t most = reg64(ctx, 5);
    const auto finish = [&]() {
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    // obj's virtual function at `slot` of the vtable at vtableAt (this = obj + the halfword there, the function
    // after it); a1 is set by the caller.
    const auto virtualCall = [&](uint32_t obj, uint32_t vtableAt, uint32_t slot) {
        const uint32_t vtable = g.ld32(vtableAt);
        setReg(ctx, 3, vtable);
        const int32_t adjust = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t fn = g.ld32(vtable + slot + 4u);
        setReg(ctx, 2, fn);
        setReg(ctx, 4, obj + static_cast<uint32_t>(adjust));
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    setReg64(ctx, 16, reg64(ctx, 4));
    setReg(ctx, 2, g.ld32(self + 0x20u));
    setReg64(ctx, 20, most);
    if (g.ld32(self + 0x20u) != 0)
        return finish();
    uint64_t taken = 0;
    setReg(ctx, 19, 0u);
    setReg(ctx, 18, 1u);
    for (;;)
    {
        const bool more = taken < most;
        setReg(ctx, 2, more ? 1u : 0u);
        if (!more)
            return finish();
        const uint32_t source = g.ld32(self + 0x18u);
        setReg(ctx, 5, source);
        if (virtualCall(source, source, 0x38u) != 0) // source->virtual +0x38(source): empty?
            break;
        const uint32_t source2 = g.ld32(self + 0x18u);
        setReg(ctx, 5, source2);
        const uint64_t item = virtualCall(source2, source2, 0x30u); // source->virtual +0x30(source): next item
        setReg64(ctx, 17, item);
        setReg64(ctx, 5, item);
        const uint64_t wanted = virtualCall(self, self + 0x50u, 0x38u); // self->virtual +0x38(item)
        setReg64(ctx, 5, item);
        if (wanted == 0)
        {
            ++taken;
            setReg64(ctx, 19, taken);
            virtualCall(self, self + 0x50u, 0x40u); // self->virtual +0x40(item): pass it on
            continue;
        }
        const uint64_t opened = virtualCall(self, self + 0x50u, 0x48u); // self->virtual +0x48(item): open it
        g.st32(self + 0x10u, static_cast<uint32_t>(opened));
        if (opened != 0)
        {
            g.st32(self + 0x24u, 1u);
            g.st32(self + 0x28u, 0u);
            g.st32(self + 0x20u, 1u);
            return finish();
        }
        break;
    }
    g.st32(self + 0x20u, 1u);
    g.st32(self + 0x28u, 0u);
    g.st32(self + 0x24u, 0u);
    finish();
}
