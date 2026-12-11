// 0x1F8208 OperatorNew_1F8208(size): C++ operator new. size 0 becomes 1; p = 0x3151C8 (Malloc)(size). While that
// fails: when the new handler (the word at 0x5BF5DC) is set, calls it and tries again; when it isn't, throws
// std::bad_alloc: 0x1F94D0 allocates the 4-byte exception, its vtable word = 0x6A2E18, a virtual call (vtable +4)
// gives the type, 0x1F9588(obj, type, 0x1FAB50) pushes the exception and 0x1F8FC8 (Throw_1F8FC8) throws it, which
// never comes back. The code after the throw (calling what 0x1F8FC8 gives as the handler) is mirrored as the game
// would run it, and like the game the
// retry loop then reads the handler at s0 - 0xA24 and mallocs s1, both changed by the throw path.
// Returns p. 0x60-byte frame: s0 +0x20, s1 +0x30, s2 +0x40, ra +0x50; the throw path writes +0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8208, OperatorNew_1F8208, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x60);
    const uint32_t sp = f.at(0);
    g.st64(sp + 0x30u, reg64(ctx, 17));
    g.st64(sp + 0x50u, reg64(ctx, 31));
    g.st64(sp + 0x40u, reg64(ctx, 18));
    g.st64(sp + 0x20u, reg64(ctx, 16));
    uint64_t size = reg64(ctx, 4) != 0 ? reg64(ctx, 4) : 1u;
    setReg64(ctx, 17, size);
    setReg64(ctx, 4, size);
    call(rdram, ctx, runtime, 0x3151C8u);
    uint64_t p = reg64(ctx, 2);
    if (p == 0)
        setReg(ctx, 16, 0x5C0000u);
    while (p == 0)
    {
        uint32_t handler = g.ld32(reg(ctx, 16) - 0xA24u); // the new handler (0x5BF5DC on the first pass)
        setReg(ctx, 2, handler);
        setReg(ctx, 18, 0x6A0000u);
        if (handler == 0)
        {
            // throw std::bad_alloc()
            setReg(ctx, 17, 0x6A2E18u); // its vtable
            setReg(ctx, 4, 4u);
            g.st32(sp, 0x6A2E18u);
            const uint32_t obj = call(rdram, ctx, runtime, 0x1F94D0u); // __cxa_allocate_exception(4)
            setReg64(ctx, 16, reg64(ctx, 2));
            g.st32(obj, 0x6A2E18u);
            g.st32(sp, 0x6A2CF8u);
            setReg(ctx, 2, 0x6A2CF8u);
            const uint32_t vtable = g.ld32(obj);
            setReg(ctx, 3, vtable);
            const uint32_t type = call(rdram, ctx, runtime, g.ld32(vtable + 4u));
            setReg(ctx, 6, 0x1FAB50u);
            setReg64(ctx, 4, reg64(ctx, 16));
            setReg64(ctx, 5, reg64(ctx, 2));
            (void)type;
            call(rdram, ctx, runtime, 0x1F9588u); // push the exception (obj, type, 0x1FAB50)
            handler = call(rdram, ctx, runtime, 0x1F8FC8u); // throw: never comes back
        }
        call(rdram, ctx, runtime, handler);
        setReg64(ctx, 4, reg64(ctx, 17));
        call(rdram, ctx, runtime, 0x3151C8u);
        p = reg64(ctx, 2);
    }
    setReg64(ctx, 31, g.ld64(sp + 0x50u));
    setReg64(ctx, 18, g.ld64(sp + 0x40u));
    setReg64(ctx, 17, g.ld64(sp + 0x30u));
    setReg64(ctx, 16, g.ld64(sp + 0x20u));
    retVoid(ctx);
}
