// 0x1FECD8 AddHook(func, holder, name, priority): adds a callback to the hook list at holder->list, kept sorted
// by priority. A list that is the shared empty one (0x701A70) is left alone. The holder's change counter goes up;
// a callback already on the list only has its reference count raised. When a name is given and the list has one,
// they must match (hash at list +0x20 by StrHashShiftXor 0x203710, then an inline strcmp) or nothing is added. The
// new 20-byte node {next, prev, func, refs = 1, priority} comes from 0x1FF5C0. Returns 1, or 0 when not added.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FECD8, AddHook, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t func = arg(ctx, 0), holder = arg(ctx, 1), name = arg(ctx, 2);
    const uint32_t priority = arg(ctx, 3) & 0xFFFFu;
    const Frame frame(ctx, 0x60);
    const int saves[5][2] = {{17, 0x40}, {18, 0x30}, {19, 0x20}, {20, 0x10}, {16, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    enum { kNext = 0x0u, kPrev = 0x4u, kFunc = 0x8u, kRefs = 0xCu, kPriority = 0x10u };

    const uint32_t list = g.ld32(holder);
    if (list == g.ld32(0x701A70u)) // the shared empty list
        return ret(ctx, 1u);
    g.st16(holder + 4u, static_cast<uint16_t>(g.ld16(holder + 4u) + 1u));

    for (uint32_t node = g.ld32(list); node != 0; node = g.ld32(node + kNext))
        if (g.ld32(node + kFunc) == func)
        {
            g.st32(node + kRefs, g.ld32(node + kRefs) + 1u);
            return ret(ctx, 1u);
        }

    if (name != 0 && g.ld32(list + 0x18u) != 0)
    {
        setReg(ctx, 4, name);
        call(rdram, ctx, runtime, 0x203710u, {}); // StrHashShiftXor(name)
        if (g.ld32(list + 0x20u) != static_cast<uint32_t>(reg64(ctx, 2)))
            return ret(ctx, 0u);
        // strcmp(list name, name) == 0, inline
        uint32_t a = g.ld32(list + 0x18u), b = name;
        for (;;)
        {
            const uint32_t ca = g.ld8(a);
            setReg(ctx, 6, ca);
            if (ca == 0)
                break;
            const uint32_t cb = g.ld8(b);
            if (cb == 0)
                break;
            ++a;
            if (ca != cb)
                return ret(ctx, 0u);
            ++b;
        }
        setReg(ctx, 5, a);
        if (g.ld8(a) != g.ld8(b))
            return ret(ctx, 0u);
    }

    call(rdram, ctx, runtime, 0x1FF5C0u, {0x14u}); // allocate the node
    const uint32_t node = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(node + kFunc, func);
    g.st32(node + kRefs, 1u);
    g.st32(node + kNext, 0u);
    g.st32(node + kPrev, 0u);
    g.st16(node + kPriority, static_cast<uint16_t>(priority));
    if (node == 0)
        return ret(ctx, 0u);

    // insert after the last entry whose priority is below ours, before the first not above it
    uint32_t at = g.ld32(holder); // the list head acts as the first link
    uint32_t next = g.ld32(at + kNext);
    if (next != 0)
    {
        for (;;)
        {
            if (!(g.ld16(at + kPriority) < priority) && !(priority < g.ld16(next + kPriority)))
            {
                g.st32(at + kNext, node);
                g.st32(node + kPrev, at);
                g.st32(next + kPrev, node);
                g.st32(node + kNext, next);
                return ret(ctx, 1u);
            }
            at = next;
            next = g.ld32(at + kNext);
            if (next == 0)
                break;
        }
    }
    g.st32(at + kNext, node);
    g.st32(node + kPrev, at);
    ret(ctx, 1u);
}
