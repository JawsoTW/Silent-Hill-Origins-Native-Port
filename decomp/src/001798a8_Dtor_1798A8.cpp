// 0x1798A8 Dtor_1798A8(obj, flags): sets the vtable obj+4 = 0x696F10, releases 0x6F8910, 0x6F8880, 0x6F8908 and
// 0x701A90 from obj (ReleaseRef (0x1FEC30)), clears the eleven static refs 0x6BF880..0x6BF8D0 (func_1FEB08
// (0x1FEB08)), stamps the list obj+0x14 with the vtable 0x696F30 and unlinks all its nodes (head +4, tail +8, count
// +0; node next +0, prev +4; nothing is deleted), then ends in Dtor_6A35D0 (0x1FF188)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1798A8, Dtor_1798A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    g.st32(obj + 4, 0x696F10u);
    for (uint32_t ref : {0x6F8910u, 0x6F8880u, 0x6F8908u, 0x701A90u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, ref});
    for (uint32_t k = 0; k < 11; ++k)
        call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF880u + k * 8});
    const uint32_t list = obj + 0x14;
    const uint32_t head = g.ld32(list + 4);
    g.st32(list + 0xC, 0x696F30u);
    if (head != 0)
    {
        uint32_t node;
        while ((node = g.ld32(list + 4)) != 0)
        {
            const uint32_t prev = g.ld32(node + 4), next = g.ld32(node);
            if (prev == 0)
                g.st32(list + 4, next);
            else
                g.st32(prev, next);
            const uint32_t after = g.ld32(node), before = g.ld32(node + 4);
            if (after == 0)
                g.st32(list + 8, before);
            else
                g.st32(after + 4, before);
            g.st32(list, g.ld32(list) - 1);
        }
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
