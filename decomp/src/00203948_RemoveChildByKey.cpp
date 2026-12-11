// 0x203948 RemoveChildByKey(obj, key): walks obj's child list (obj+0xC {count, head, tail}, links {item, next,
// prev}): the first item whose virtual key method (vtable +0x1C, this adjusted by the short at +0x18) returns key
// (all 64 bits compared) has its link taken out and freed (0x2022E0, the count going down) and is returned; 0 when
// none matches.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x203948, RemoveChildByKey, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t key = reg64(ctx, 5);
    const uint32_t list = obj + 0xCu;
    for (uint32_t link = g.ld32(obj + 0x10u); link != 0; link = g.ld32(link + 0x4u))
    {
        const uint32_t item = g.ld32(link);
        const uint32_t vtable = g.ld32(item);
        call(rdram, ctx, runtime, g.ld32(vtable + 0x1Cu),
             {item + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x18u))), item});
        if (reg64(ctx, 2) != key)
            continue;
        const uint32_t wanted = g.ld32(link);
        uint32_t other = g.ld32(list + 0x4u);
        while (other != 0 && g.ld32(other) != wanted)
            other = g.ld32(other + 0x4u);
        if (other != 0)
        {
            const uint32_t prev = g.ld32(other + 0x8u), next = g.ld32(other + 0x4u);
            g.st32(prev != 0 ? prev + 0x4u : list + 0x4u, next);
            const uint32_t next2 = g.ld32(other + 0x4u), prev2 = g.ld32(other + 0x8u);
            g.st32(next2 != 0 ? next2 + 0x8u : list + 0x8u, prev2);
            setReg(ctx, 4, other);
            call(rdram, ctx, runtime, 0x2022E0u, {});
            g.st32(list, g.ld32(list) - 1u);
        }
        ret(ctx, g.ld32(link));
        return;
    }
    ret(ctx, 0);
}
