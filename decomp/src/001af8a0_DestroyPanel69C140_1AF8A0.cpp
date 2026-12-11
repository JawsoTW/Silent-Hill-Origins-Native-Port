// 0x1AF8A0 DestroyPanel69C140_1AF8A0(self, flags): destructor: vtable 0x69C140 (+4), drains the queue
// (DrainQueue_1B0AB0), frees the buffer holder +0x18 (its array, then itself), clears +0x154 / +0x158, lets go of
// the message ids 0x6F8880 / 0x6F8898 / 0x6CBCF0 / 0x6CBCF8 (ReleaseRef), clears the refs 0x6CBCF0 / 0x6CBCF8 /
// 0x6F86B8 / 0x6F86C0, destroys the embedded list at +8 (vtable 0x69BBE8; unlinks and deletes every node) and ends
// in the base destructor Dtor_6A35D0(self, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF8A0, DestroyPanel69C140_1AF8A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    static const struct { int reg; uint32_t at; } saves[] = {{19, 0x20}, {16, 0x50}, {20, 0x10}, {17, 0x40}, {18, 0x30}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0);
    setReg(ctx, 2, 0x69C140u);
    setReg64(ctx, 19, selfReg);
    setReg64(ctx, 20, flags);
    g.st32(self + 4u, 0x69C140u);
    call(rdram, ctx, runtime, 0x1B0AB0u, {}); // DrainQueue_1B0AB0(self)
    const uint32_t holder = g.ld32(self + 0x18u);
    setReg(ctx, 16, holder);
    if (holder != 0)
    {
        const uint32_t array = g.ld32(holder);
        setReg(ctx, 4, array);
        if (array != 0)
            call(rdram, ctx, runtime, 0x202350u, {}); // OperatorDeleteArray(array)
        setReg(ctx, 4, holder);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(holder)
    }
    g.st32(self + 0x154u, 0u);
    g.st32(self + 0x158u, 0u);
    const uint32_t ids[] = {0x6F8880u, 0x6F8898u, 0x6CBCF0u, 0x6CBCF8u};
    for (uint32_t id : ids)
    {
        if (id == 0x6F8880u)
            setReg(ctx, 18, self + 8u);
        if (id == 0x6CBCF0u)
            setReg(ctx, 17, id);
        if (id == 0x6CBCF8u)
            setReg(ctx, 16, id);
        setReg64(ctx, 4, selfReg);
        setReg(ctx, 5, id);
        call(rdram, ctx, runtime, 0x1FEC30u, {}); // ReleaseRef(self, id)
    }
    const uint32_t refs[] = {0x6CBCF0u, 0x6CBCF8u, 0x6F86B8u, 0x6F86C0u};
    for (uint32_t ref : refs)
    {
        setReg(ctx, 4, ref);
        call(rdram, ctx, runtime, 0x1FEB08u, {}); // ClearRef_1FEB08(ref)
    }

    // The embedded list at +8 {+0 count, +4 head, +8 tail, +0xC vtable; nodes {+4 next, +8 prev}}.
    const uint32_t list = self + 8u;
    setReg(ctx, 2, 0x69BBE8u);
    setReg(ctx, 3, g.ld32(list + 4u));
    g.st32(list + 0xCu, 0x69BBE8u);
    for (uint32_t node = g.ld32(list + 4u); node != 0; node = g.ld32(list + 4u))
    {
        setReg(ctx, 4, node);
        const uint32_t prev = g.ld32(node + 8u);
        const uint32_t next = g.ld32(node + 4u);
        if (prev == 0)
            g.st32(list + 4u, next);
        else
            g.st32(prev + 4u, next);
        const uint32_t next2 = g.ld32(node + 4u);
        const uint32_t prev2 = g.ld32(node + 8u);
        if (next2 == 0)
            g.st32(list + 8u, prev2);
        else
            g.st32(next2 + 8u, prev2);
        setReg(ctx, 3, next2);
        setReg(ctx, 2, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(node)
        g.st32(list, g.ld32(list) - 1u);
        setReg(ctx, 2, g.ld32(list + 4u));
    }
    setReg64(ctx, 4, selfReg);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u, {}); // Dtor_6A35D0(self, flags)
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
