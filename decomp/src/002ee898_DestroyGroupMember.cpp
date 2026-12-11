// 0x2EE898 DestroyGroupMember(member): takes member out of its group (+0; the group's current member +0x14 is
// cleared when it is this one) and destroys it. The group's member array (+0x10: begin 0x24A5D0, end ArrayElementAddr
// 0x24A5D8) is searched for member, as the game's unrolled loop does (the leftover 1-3 words first, the end checked
// after them and after each four); the one found gets the array's last element (ArrayAt 0x24A5B8(array, count - 1),
// count 0x24A530) and the array shrinks by one (0x24A498(array, 1)). Then every element of member's own array (+4)
// goes to the group's callback +0x1C(element, group), that array is freed (FreeBlockAndData 0x24A4C8) and so is
// member (the free hook at 0x7310D4). Returns 1.
// 0x60-byte frame: the own array's position +0 and end +4, ra +0x10, s3..s0 +0x20..+0x50.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EE898, DestroyGroupMember, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t member = reg(ctx, 4); // s3
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const int slotOf[4] = {0x50, 0x40, 0x30, 0x20}; // s0..s3
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x10u, ra);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };

    if (const uint32_t group = g.ld32(member); g.ld32(group + 0x14u) == member)
        g.st32(group + 0x14u, 0);
    const uint32_t group = g.ld32(member); // s0
    setReg(ctx, 4, g.ld32(group + 0x10u));
    const uint32_t begin = fn(0x24A5D0u);
    setReg(ctx, 4, g.ld32(group + 0x10u));
    const uint32_t end = fn(0x24A5D8u);
    // the slot holding member, if any
    uint32_t slot = 0;
    if (begin != end)
    {
        const uint32_t rest = (end - begin) & 0xFu;
        uint32_t at = begin;
        bool done = false;
        if (rest != 0 && rest < 13u)
        {
            const uint32_t words = rest < 5u ? 1u : rest < 9u ? 2u : 3u;
            for (uint32_t k = 0; k < words && slot == 0; ++k, at += 4u)
                if (g.ld32(at) == member)
                    slot = at;
            done = slot == 0 && at == end;
        }
        while (slot == 0 && !done)
        {
            for (uint32_t k = 0; k < 4 && slot == 0; ++k)
                if (g.ld32(at + k * 4u) == member)
                    slot = at + k * 4u;
            if (slot == 0)
            {
                at += 0x10u;
                done = at == end;
            }
        }
    }
    if (slot != 0)
    {
        setReg(ctx, 4, g.ld32(group + 0x10u));
        const uint32_t count = fn(0x24A530u);
        setReg(ctx, 4, g.ld32(group + 0x10u));
        setReg(ctx, 5, count - 1u);
        const uint32_t lastAt = fn(0x24A5B8u);
        const uint32_t moved = g.ld32(lastAt);
        setReg(ctx, 5, 1);
        setReg(ctx, 4, g.ld32(group + 0x10u));
        g.st32(slot, moved);
        call(rdram, ctx, runtime, 0x24A498u);
    }
    // member's own elements, each to the group's callback
    setReg(ctx, 4, g.ld32(member + 4u));
    g.st32(sp + 4u, fn(0x24A5D8u));
    setReg(ctx, 4, g.ld32(member + 4u));
    g.st32(sp, fn(0x24A5D0u));
    while (g.ld32(sp) != g.ld32(sp + 4u))
    {
        const uint32_t at = g.ld32(sp), owner = g.ld32(member);
        setReg(ctx, 5, owner);
        setReg(ctx, 4, g.ld32(at));
        const uint32_t callback = g.ld32(owner + 0x1Cu);
        g.st32(sp, at + 4u);
        call(rdram, ctx, runtime, callback);
    }
    setReg(ctx, 4, g.ld32(member + 4u));
    call(rdram, ctx, runtime, 0x24A4C8u);
    setReg(ctx, 4, member);
    call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x10Cu));
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, 1);
    retVoid(ctx);
}
