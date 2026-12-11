// 0x2DE3A0 DestroyOwnerGroups(unused, owner): destroys every group on the owner's list (+0x20, next +0; each group
// is the node - 0x40) with DestroyGroup 0x2DDFC8, reading the next node before each one goes. Returns 0. A
// ForEach-style callback, reached only through a pointer.
// 0x30-byte frame: ra +0, s1 +0x10, s0 +0x20.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DE3A0, DestroyOwnerGroups, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = reg(ctx, 5) + 0x20u;
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    uint64_t s[4]; // s0, s1 (all 16 bytes each, as the game's sq)
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(sp + 0x10u, s[2]);
    g.st64(sp + 0x18u, s[3]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    g.st64(sp + 0x20u, s[0]);
    g.st64(sp + 0x28u, s[1]);
    for (uint32_t node = g.ld32(list); node != list;)
    {
        const uint32_t next = g.ld32(node);
        setReg(ctx, 4, node - 0x40u);
        call(rdram, ctx, runtime, 0x2DDFC8u);
        node = next;
    }
    setReg(ctx, 2, 0);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
