// 0x190468 Spawn_190468(owner, a, b, source, c): func_18D858 (0x18D858)(owner, owner + 0xC, a, b, 1, c); when that
// gives an object, copies source->+0x44, +0x48 and +0xE8 to its +0x50, +0x54 and +0x58; DoNothing_1913D0
// (0x1913D0)(owner); returns the object
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190468, Spawn_190468, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t owner = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6), c = reg64(ctx, 8);
    const uint32_t source = arg(ctx, 3);
    setReg(ctx, 5, static_cast<uint32_t>(owner) + 0xC);
    setReg64(ctx, 6, a);
    setReg64(ctx, 7, b);
    setReg(ctx, 8, 1);
    setReg64(ctx, 9, c);
    call(rdram, ctx, runtime, 0x18D858u);
    const uint64_t spawned = reg64(ctx, 2);
    if (spawned != 0)
    {
        const uint32_t s = static_cast<uint32_t>(spawned);
        g.st32(s + 0x50, g.ld32(source + 0x44));
        g.st32(s + 0x54, g.ld32(source + 0x48));
        g.st32(s + 0x58, g.ld32(source + 0xE8));
    }
    setReg64(ctx, 4, owner);
    call(rdram, ctx, runtime, 0x1913D0u);
    setReg64(ctx, 2, spawned);
    retVoid(ctx);
}
