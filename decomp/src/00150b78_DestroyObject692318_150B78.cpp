// 0x150B78 DestroyObject692318_150B78(self, flags): destructor. Sets the vtable 0x692318, lets go of the three
// message ids (ReleaseRef(self, 0x6F8880 / 0x6BF888 / 0x6BF8E8)), then empties the two node lists at self+0x288C
// and self+0x2894 ({head, count}; nodes {+4 next, +8 prev}) by unlinking and deleting their heads, clears
// +0x289C / +0x28A0, deletes whatever is still chained from the heads (nothing, once both lists are empty), runs the
// (empty) destructors of the 48 entries of 0xD8 bytes at self+8 and ends in the base destructor
// Dtor_6A35D0(self, flags).
#include "ps2x_decomp.h"

namespace
{
// Unlinks the list's head node and deletes it, the way the inlined list code does it.
void removeHead_150B78(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t list,
                uint32_t node)
{
    using namespace ps2x_decomp;
    const uint32_t prev = g.ld32(node + 8u);
    if (prev != 0)
        g.st32(prev + 4u, g.ld32(node + 4u));
    const uint32_t next = g.ld32(node + 4u);
    if (next != 0)
        g.st32(next + 8u, g.ld32(node + 8u));
    if (g.ld32(list) == node)
        g.st32(list, g.ld32(node + 4u));
    g.st32(list + 4u, g.ld32(list + 4u) - 1u);
    setReg(ctx, 4, node);
    call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(node)
}

// Deletes every node chained by +4 from first.
void deleteChain_150B78(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t first)
{
    using namespace ps2x_decomp;
    for (uint32_t node = first; node != 0;)
    {
        const uint32_t next = g.ld32(node + 4u);
        setReg(ctx, 16, next);
        setReg(ctx, 4, node);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(node)
        node = next;
        setReg(ctx, 4, node);
    }
}
} // namespace

PS2X_DECOMP(0x150B78, DestroyObject692318_150B78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    static const struct { int reg; uint32_t at; } saves[] = {{20, 0x10}, {18, 0x30}, {17, 0x40}, {16, 0x50}, {19, 0x20}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 20, flagsReg);
    setReg64(ctx, 18, selfReg);
    g.st32(self + 4u, 0x692318u);

    const uint32_t ids[] = {0x6F8880u, 0x6BF888u, 0x6BF8E8u};
    for (uint32_t id : ids)
    {
        setReg64(ctx, 4, selfReg);
        setReg(ctx, 5, id);
        setReg(ctx, 17, self + 0x288Cu);
        call(rdram, ctx, runtime, 0x1FEC30u, {}); // ReleaseRef(self, id)
    }

    const uint32_t lists = self + 0x288Cu;
    for (uint32_t node = g.ld32(lists); node != 0; node = g.ld32(lists))
        removeHead_150B78(g, rdram, ctx, runtime, lists, node);
    setReg(ctx, 19, self + 8u);
    setReg(ctx, 16, lists + 8u);
    for (uint32_t node = g.ld32(lists + 8u); node != 0; node = g.ld32(lists + 8u))
        removeHead_150B78(g, rdram, ctx, runtime, lists + 8u, node);

    const uint32_t chain2 = g.ld32(lists + 8u);
    setReg(ctx, 16, chain2);
    g.st32(lists + 0x10u, 0u);
    g.st32(lists + 0x14u, 0u);
    deleteChain_150B78(g, rdram, ctx, runtime, chain2);
    const uint32_t chain1 = g.ld32(lists);
    setReg(ctx, 16, chain1);
    setReg(ctx, 4, chain1);
    deleteChain_150B78(g, rdram, ctx, runtime, chain1);

    // The 48 entries' destructors are empty: only the pointer walks down from the end.
    const uint64_t first = sext(self + 8u);
    uint64_t at = sext(self + 0x2888u);
    if (first != 0)
    {
        setReg64(ctx, 3, first);
        if (first != at)
        {
            do
                at = static_cast<uint64_t>(sext(static_cast<uint32_t>(at) - 0xD8u));
            while (first != at);
            at = static_cast<uint64_t>(sext(static_cast<uint32_t>(at) - 0xD8u));
        }
    }
    setReg64(ctx, 2, at);
    setReg64(ctx, 4, selfReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x1FF188u, {}); // Dtor_6A35D0(self, flags)
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
