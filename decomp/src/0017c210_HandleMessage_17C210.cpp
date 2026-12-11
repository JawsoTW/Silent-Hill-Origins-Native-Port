// 0x17C210 HandleMessage_17C210(obj, msg): does nothing while obj+0x118 is set (returns it). Otherwise it lets
// HandleMessage_170540 (0x170540) see the message first, then: the id in *(obj+0xEC) with data takes a node off the
// free list at obj+0x120 (head, count +0x124; nodes link next +0xC / prev +0x10), pushes it on the used list at
// obj+0x128 (count +0x12C), drops the free count +0x134 and copies the 12 bytes at data+4 into the node; the id in
// obj+0xF8 fires the vtable entry +0x58/+0x5C with obj+0x11C held at 1; the id in obj+0x100 with a weight above 0.2
// asks the vtable entry +0x40/+0x44 about each used node (firing +0x58/+0x5C for the ones it accepts and clearing the
// weight once obj+0x118 is set), then moves every used node back to the free list. The id in 0x6BF8B0 bumps the
// named object obj+0x16C (FindByName 0x204530, IncCountChain20 0x204970) or, when it is missing and the file
// exists (0x205E08), loads it (0x2052A8). Returns what the game leaves in v0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x17C210, HandleMessage_17C210, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const uint32_t busy = g.ld32(obj + 0x118);
    if (busy != 0)
        return ret(ctx, busy);
    const Frame frame(ctx, 0x70);
    call(rdram, ctx, runtime, 0x170540u); // a0 / a1 still hold obj / msg

    // fires the vtable entry +0x58 / +0x5C (obj adjusted by +0x58, a1 = 0) with obj+0x11C held at 1
    const auto fire = [&]() {
        const uint32_t saved = g.ld32(obj + 0x11C);
        g.st32(obj + 0x11C, 1);
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int16_t adjust = int16_t(g.ld16(vtable + 0x58));
        const uint32_t answer =
            call(rdram, ctx, runtime, g.ld32(vtable + 0x5C), {obj + uint32_t(int32_t(adjust)), 0});
        g.st32(obj + 0x11C, saved);
        return answer;
    };
    const uint32_t freeList = obj + 0x120, usedList = obj + 0x128;
    // pushes a node on the front of a list {head, count}
    const auto push = [&](uint32_t list, uint32_t node) {
        const uint32_t head = g.ld32(list);
        if (head != 0)
            g.st32(head + 0x10, node);
        g.st32(node + 0x10, 0);
        g.st32(node + 0xC, g.ld32(list));
        g.st32(list, node);
        g.st32(list + 4, g.ld32(list + 4) + 1);
    };

    const uint32_t addTag = g.ld32(obj + 0xEC);
    if (addTag != 0 && g.ld32(msg) == g.ld32(addTag))
    {
        const uint32_t id = g.ld32(msg);
        const uint32_t data = g.ld32(msg + 4);
        if (data == 0)
            return ret(ctx, id);
        const uint32_t node = g.ld32(freeList);
        if (node == 0)
            return ret(ctx, id);
        // unlink it from the free list
        const uint32_t prev = g.ld32(node + 0x10);
        if (prev != 0)
            g.st32(prev + 0xC, g.ld32(node + 0xC));
        const uint32_t next = g.ld32(node + 0xC);
        if (next != 0)
            g.st32(next + 0x10, g.ld32(node + 0x10));
        if (g.ld32(freeList) == node)
            g.st32(freeList, g.ld32(node + 0xC));
        g.st32(freeList + 4, g.ld32(freeList + 4) - 1);
        push(usedList, node);
        g.st32(obj + 0x134, g.ld32(obj + 0x134) - 1);
        // the 12 bytes at data+4 (unaligned ldl / ldr); v0 keeps the first 8 of them
        const uint64_t first = g.ldu64(data + 4);
        const uint32_t last = g.ld32(data + 0xC);
        g.st64(node, first); // sdl / sdr: the node is word aligned, written low byte first
        g.st32(node + 8, last);
        setReg64(ctx, 2, first);
        return retVoid(ctx);
    }

    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0xF8))
        return ret(ctx, fire());
    if (id == g.ld32(obj + 0x100))
    {
        const uint32_t weight = msg + 4;
        ctx->f[0] = asFloat(0x3E4CCCCDu); // 0.2f
        ctx->f[1] = g.ldf(weight);
        // PS2RECOMP-QUIRK: c.lt.s goes through the recompiler's FPU compare.
        if (ps2x_decomp_fpu::lt_s(ctx->f[0], ctx->f[1]))
        {
            for (uint32_t node = g.ld32(usedList); node != 0; node = g.ld32(node + 0xC))
            {
                const uint32_t vtable = g.ld32(obj + 0x34);
                const int16_t adjust = int16_t(g.ld16(vtable + 0x40));
                if (call(rdram, ctx, runtime, g.ld32(vtable + 0x44), {obj + uint32_t(int32_t(adjust)), node}) == 0)
                {
                    setReg(ctx, 5, 0);
                    continue;
                }
                setReg(ctx, 5, 0);
                fire();
                if (g.ld32(obj + 0x118) != 0)
                    g.st32(weight, 0);
            }
        }
        // every used node goes back on the free list
        for (uint32_t node = g.ld32(usedList); node != 0;)
        {
            const uint32_t next = g.ld32(node + 0xC);
            push(freeList, node);
            node = next;
        }
        const uint32_t capacity = g.ld32(obj + 0x130);
        g.st32(usedList, 0);
        g.st32(obj + 0x134, capacity);
        g.st32(usedList + 4, 0);
        return ret(ctx, capacity);
    }
    if (id != g.ld32(0x6BF8B0u))
        return ret(ctx, 0x6C0000u); // the lui left in v0
    const uint32_t name = g.ld32(obj + 0x16C);
    const uint32_t found = call(rdram, ctx, runtime, 0x204530u, {name});
    if (found != 0)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x204970u, {found})), retVoid(ctx));
    const uint32_t exists = call(rdram, ctx, runtime, 0x205E08u, {g.ld32(obj + 0x16C), 0, 0, 1});
    setReg(ctx, 5, 0);
    if (exists == 0)
        return ret(ctx, 0);
    (static_cast<void>(call(rdram, ctx, runtime, 0x2052A8u, {g.ld32(obj + 0x16C), 0, 0})), retVoid(ctx));
}
