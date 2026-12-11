// 0x2EE498 ReadGroup(type, stream): reads a group of type's kind from a stream. Its struct chunk (0x249C28(stream,
// 1, &length, &version)) must be there (else 0); a version under type +0xC goes to type's old reader +0x2C(stream,
// ?, length) instead, returning what it returns. Then the member count (0x24D518(stream, &count)); the group is
// made with the alloc hook 0x7310D0(8, type +4 | 0x30000) (none: error 0x80000013 with 0x24A120 / 0x24A068 and 0)
// and set up by 0x2EEBC8(type, group) (failing: freed with 0x7310D4 and 0). Each member: its chunk (type +8) and
// type's reader +0x28(stream); it goes into the group's array (+4; 0x24A270(array, owner +4 | 0x30000)), then to
// the owner's (+0) add callback +0x18 and type's +0x1C. A missing member destroys the group as DestroyGroupMember
// 0x2EE898 does (inlined: out of its owner's array, its members to the owner's callback +0x1C, its array freed
// with 0x24A4C8, freed itself) and returns 0. Returns the group.
// 0xD0-byte frame: an error record +0, the member walk +0x10 / +0x14, length +0x20, version +0x24, count +0x28,
// ra +0x30, fp +0x40, s7..s0 +0x50..+0xC0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EE498, ReadGroup, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t type = reg(ctx, 4), stream = reg(ctx, 5); // s1, s4
    Frame f(ctx, 0xD0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x30u, ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };
    const uint32_t length = sp + 0x20u, version = sp + 0x24u, count = sp + 0x28u;
    constexpr uint32_t kHooks = 0x730FC8u; // +0x108 alloc, +0x10C free

    setReg(ctx, 4, stream);
    setReg(ctx, 5, 1);
    setReg(ctx, 6, length);
    setReg(ctx, 7, version);
    if (fn(0x249C28u) == 0)
        return finish(0);
    setReg(ctx, 6, g.ld32(length));
    if (g.ld32(version) < g.ld32(type + 0xCu))
    {
        setReg(ctx, 4, stream);
        call(rdram, ctx, runtime, g.ld32(type + 0x2Cu));
        return finish(reg64(ctx, 2));
    }
    setReg(ctx, 4, stream);
    setReg(ctx, 5, count);
    if (fn(0x24D518u) == 0)
        return finish(0);
    setReg(ctx, 4, 8);
    setReg(ctx, 5, g.ld32(type + 4u) | 0x30000u);
    const uint32_t made = fn(g.ld32(kHooks + 0x108u));
    uint32_t group = 0; // s2
    if (made == 0)
    {
        g.st32(sp, 0x1BF);
        setReg(ctx, 4, 0x80000013u);
        setReg(ctx, 5, 8);
        const uint32_t code = fn(0x24A120u);
        setReg(ctx, 4, sp);
        g.st32(sp + 4u, code);
        call(rdram, ctx, runtime, 0x24A068u);
    }
    else
    {
        setReg(ctx, 4, type);
        setReg(ctx, 5, made);
        if (fn(0x2EEBC8u) != 0)
            group = made;
        else
        {
            setReg(ctx, 4, made);
            call(rdram, ctx, runtime, g.ld32(kHooks + 0x10Cu));
        }
    }
    if (group == 0)
        return finish(0);

    // the group destroyed again (a member is missing), as DestroyGroupMember 0x2EE898
    const auto destroy = [&]() {
        if (const uint32_t owner = g.ld32(group); g.ld32(owner + 0x14u) == group)
            g.st32(owner + 0x14u, 0);
        const uint32_t owner = g.ld32(group);
        setReg(ctx, 4, g.ld32(owner + 0x10u));
        const uint32_t begin = fn(0x24A5D0u);
        setReg(ctx, 4, g.ld32(owner + 0x10u));
        const uint32_t end = fn(0x24A5D8u);
        setReg(ctx, 5, end); // a1 keeps the end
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
                    if (g.ld32(at) == group)
                        slot = at;
                done = slot == 0 && at == end;
            }
            while (slot == 0 && !done)
            {
                for (uint32_t k = 0; k < 4 && slot == 0; ++k)
                    if (g.ld32(at + k * 4u) == group)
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
            setReg(ctx, 4, g.ld32(owner + 0x10u));
            const uint32_t n = fn(0x24A530u);
            setReg(ctx, 4, g.ld32(owner + 0x10u));
            setReg(ctx, 5, n - 1u);
            const uint32_t lastAt = fn(0x24A5B8u);
            const uint32_t moved = g.ld32(lastAt);
            setReg(ctx, 5, 1);
            setReg(ctx, 4, g.ld32(owner + 0x10u));
            g.st32(slot, moved);
            call(rdram, ctx, runtime, 0x24A498u);
        }
        setReg(ctx, 4, g.ld32(group + 4u));
        g.st32(sp + 0x14u, fn(0x24A5D8u));
        setReg(ctx, 4, g.ld32(group + 4u));
        g.st32(sp + 0x10u, fn(0x24A5D0u));
        while (g.ld32(sp + 0x10u) != g.ld32(sp + 0x14u))
        {
            const uint32_t at = g.ld32(sp + 0x10u), groupOwner = g.ld32(group);
            setReg(ctx, 5, groupOwner);
            setReg(ctx, 4, g.ld32(at));
            const uint32_t callback = g.ld32(groupOwner + 0x1Cu);
            g.st32(sp + 0x10u, at + 4u);
            call(rdram, ctx, runtime, callback);
        }
        setReg(ctx, 4, g.ld32(group + 4u));
        call(rdram, ctx, runtime, 0x24A4C8u);
        setReg(ctx, 4, group);
        call(rdram, ctx, runtime, g.ld32(kHooks + 0x10Cu));
        finish(0);
    };
    // the members
    for (;;)
    {
        const uint32_t left = g.ld32(count) - 1u;
        g.st32(count, left);
        if (left == 0xFFFFFFFFu)
            break;
        setReg(ctx, 5, g.ld32(type + 8u));
        setReg(ctx, 4, stream);
        setReg(ctx, 6, length);
        setReg(ctx, 7, version);
        if (fn(0x249C28u) == 0)
            return destroy();
        setReg(ctx, 4, stream);
        const uint32_t member = fn(g.ld32(type + 0x28u)); // s0
        if (member == 0)
            return destroy();
        const uint32_t owner = g.ld32(group);
        setReg(ctx, 4, g.ld32(group + 4u));
        setReg(ctx, 5, g.ld32(owner + 4u) | 0x30000u);
        const uint32_t slot = fn(0x24A270u);
        const uint32_t groupOwner = g.ld32(group);
        g.st32(slot, member);
        setReg(ctx, 4, member);
        call(rdram, ctx, runtime, g.ld32(groupOwner + 0x18u));
        setReg(ctx, 4, member);
        call(rdram, ctx, runtime, g.ld32(type + 0x1Cu));
    }
    finish(group);
}
