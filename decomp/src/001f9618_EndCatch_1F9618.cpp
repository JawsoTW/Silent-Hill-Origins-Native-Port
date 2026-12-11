// 0x1F9618 EndCatch_1F9618(exc): C++ __cxa_end_catch-style release of a caught exception header. Counts down its
// 64-bit handler count (+0x20); when that reaches 0, and unless exc is the most recently caught one (the first in
// the globals' caught list, 0x1F8510() +0) with its rethrown flag (+0x14) clear, takes exc off the caught list
// (linked by +0x18; not finding it calls 0x1F93F0 std::terminate, which never comes back), runs its destructor
// (+0x10, when set) on the object (+8) with 2, then 0x1FB740(type, +0xC): when that gives 0, frees +0x28 with
// 0x1F94F8; finally frees exc with 0x1F94F8. 0x20-byte frame: s0 +0, ra +0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9618, EndCatch_1F9618, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x0u, reg64(ctx, 16));
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t exc = arg(ctx, 0);
    setReg64(ctx, 16, reg64(ctx, 4));
    const uint32_t globals = call(rdram, ctx, runtime, 0x1F8510u);
    setReg64(ctx, 4, reg64(ctx, 2));
    const uint64_t count = g.ld64(exc + 0x20u) - 1u;
    setReg64(ctx, 3, count);
    g.st64(exc + 0x20u, count);
    const auto done = [&]() {
        setReg64(ctx, 31, g.ld64(sp + 0x10u));
        setReg64(ctx, 16, g.ld64(sp + 0x0u));
        retVoid(ctx);
    };
    if (count != 0)
        return done();
    uint32_t node = g.ld32(globals);
    setReg(ctx, 3, node);
    if (node == exc)
    {
        const uint32_t rethrown = g.ld32(exc + 0x14u);
        setReg(ctx, 2, rethrown);
        if (rethrown == 0)
            return done();
    }
    // find the link that points at exc: the globals' head (+0) or a caught header's next (+0x18)
    uint32_t link = globals;
    bool found = false;
    if (node != 0)
    {
        if (node == exc)
            found = true;
        else
        {
            uint32_t next = g.ld32(node + 0x18u);
            for (;;)
            {
                setReg(ctx, 2, next);
                link = node + 0x18u;
                setReg(ctx, 4, link);
                if (next == 0)
                    break;
                node = g.ld32(link);
                setReg(ctx, 3, node);
                if (next == exc)
                {
                    found = node != 0;
                    break;
                }
                next = g.ld32(node + 0x18u);
            }
        }
    }
    uint32_t after;
    if (found)
        after = g.ld32(exc + 0x18u);
    else
    {
        after = call(rdram, ctx, runtime, 0x1F93F0u); // std::terminate: never comes back
        link = arg(ctx, 0);
    }
    setReg(ctx, 2, after);
    const uint32_t dtor = g.ld32(exc + 0x10u);
    setReg(ctx, 3, dtor);
    g.st32(link, after); // unlink
    if (dtor != 0)
    {
        setReg(ctx, 5, 2u);
        setReg(ctx, 4, g.ld32(exc + 8u));
        call(rdram, ctx, runtime, dtor);
    }
    setReg(ctx, 4, g.ld32(exc + 0xCu));
    if (call(rdram, ctx, runtime, 0x1FB740u) == 0)
    {
        setReg(ctx, 4, g.ld32(exc + 0x28u));
        call(rdram, ctx, runtime, 0x1F94F8u);
    }
    setReg64(ctx, 4, reg64(ctx, 16));
    call(rdram, ctx, runtime, 0x1F94F8u);
    done();
}
