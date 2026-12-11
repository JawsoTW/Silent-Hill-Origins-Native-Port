// 0x2D9990 CreateSoundRef (owner, sub, params): makes a reference with 0x2D9F48(params; a local {2, 0, ...} when none): +0 = owner, +4 and
// +0x14 cleared, flag 2 in +0x10; with a sub-object (given, or owner->+0->+0x4C->+0) +4 = 0x2DAB60(sub, owner->+0,
// params->+0xC, params->+0x10), and when that fails the reference is freed (0x2D9F98) and 0 returned; counts a use on the
// owner (its +0x20 table at the index in the low 28 bits of its type's +0x40, or +0x28) and puts the reference at the
// head of the list at gp-0x7040 (links +8 next, +0xC prev); returns it
#include "decomp_d.h"

PS2X_DECOMP(0x2D9990, CreateSoundRef, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint64_t owner64 = reg64(ctx, 4);
    const uint32_t owner = static_cast<uint32_t>(owner64), head = 0x6BB070u - 0x7040u;
    uint64_t params64 = reg64(ctx, 6), sub64 = reg64(ctx, 5);
    if (params64 == 0)
    {
        const uint32_t local = frame.at(0);
        g.st32(local + 0x10, 0);
        g.st32(local, 2);
        g.st32(local + 0xC, 0);
        g.st32(local + 8, 0);
        g.st32(local + 4, 0);
        g.st32(local + 0x14, 0);
        params64 = local;
    }
    const uint32_t params = static_cast<uint32_t>(params64);
    setReg64(ctx, 4, params64);
    jal(rdram, ctx, runtime, 0x2D9F48u);
    const uint64_t ref64 = reg64(ctx, 2);
    const uint32_t ref = static_cast<uint32_t>(ref64);
    if (ref64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(ref, owner);
    g.st32(ref + 4, 0);
    g.st32(ref + 0x14, 0);
    g.st32(ref + 0x10, g.ld32(ref + 0x10) | 2);
    if (sub64 == 0)
        sub64 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(g.ld32(g.ld32(owner) + 0x4C)))));
    if (sub64 != 0)
    {
        setReg(ctx, 5, g.ld32(owner));
        setReg64(ctx, 4, sub64);
        setReg(ctx, 7, g.ld32(params + 0x10));
        setReg(ctx, 6, g.ld32(params + 0xC));
        jal(rdram, ctx, runtime, 0x2DAB60u);
        g.st32(ref + 4, static_cast<uint32_t>(reg64(ctx, 2)));
        if (reg64(ctx, 2) == 0)
        {
            setReg64(ctx, 4, ref64);
            jal(rdram, ctx, runtime, 0x2D9F98u);
            ret(ctx, 0);
            return;
        }
    }
    const uint32_t own = g.ld32(ref);
    const uint32_t table = g.ld32(own + 0x20);
    uint32_t counter;
    if (table != 0)
        counter = table + (g.ld32(g.ld32(own) + 0x40) & 0x0FFFFFFFu);
    else
        counter = own + 0x28;
    g.st32(counter, g.ld32(counter) + 1);
    g.st32(ref + 0xC, 0);
    g.st32(ref + 8, 0);
    const uint32_t first = g.ld32(head);
    g.st32(ref + 0xC, head);
    g.st32(ref + 8, first);
    g.st32(g.ld32(head) + 4, ref + 8);
    g.st32(head, ref + 8);
    setReg64(ctx, 2, ref64);
    retVoid(ctx);
}
