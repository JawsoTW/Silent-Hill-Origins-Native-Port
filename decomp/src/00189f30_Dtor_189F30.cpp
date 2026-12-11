// 0x189F30 Dtor_189F30(obj, flags): sets the vtable obj+4 = 0x698E58, clears obj+8..+0x27 (memset (0x3124F4)),
// releases 0x6F86D0 and 0x6F86C8 from obj (ReleaseRef (0x1FEC30)), stamps the lists obj+0x38 / obj+0x28 with the
// vtables 0x698E78 / 0x698E90 and unlinks and deletes all their nodes (head +4, tail +8, count +0; node next +4,
// prev +8), then ends in Dtor_6A35D0 (0x1FF188)(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x189F30, Dtor_189F30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    g.st32(obj + 4, 0x698E58u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8, 0, 0x20});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F86D0u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F86C8u});
    struct ListInfo { uint32_t off, vtable; };
    for (const ListInfo &info : {ListInfo{0x38u, 0x698E78u}, ListInfo{0x28u, 0x698E90u}})
    {
        const uint32_t list = obj + info.off;
        const uint32_t head = g.ld32(list + 4);
        g.st32(list + 0xC, info.vtable);
        if (head == 0)
            continue;
        uint32_t node;
        while ((node = g.ld32(list + 4)) != 0)
        {
            const uint32_t prev = g.ld32(node + 8), next = g.ld32(node + 4);
            if (prev == 0)
                g.st32(list + 4, next);
            else
                g.st32(prev + 4, next);
            const uint32_t after = g.ld32(node + 4), before = g.ld32(node + 8);
            if (after == 0)
                g.st32(list + 8, before);
            else
                g.st32(after + 8, before);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            g.st32(list, g.ld32(list) - 1);
        }
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
