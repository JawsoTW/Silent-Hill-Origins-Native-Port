// 0x1B0AB0 DrainQueue_1B0AB0(owner): empties the ring queue *(owner +0x18) (items +0, capacity +4, count +8, head
// +0xC): pops each head item (the last one resets head and count to 0) and frees it with 0x2022E0 when it is set.
// Then clears count and head and returns the queue. The function list runs this entry on into the next functions;
// only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B0AB0, DrainQueue_1B0AB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    Frame f(ctx, 0x20);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x10u), q[0]);
        g.st64(f.at(0x18u), q[1]);
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    while (static_cast<int32_t>(g.ld32(g.ld32(owner + 0x18u) + 8u)) > 0)
    {
        const uint32_t queue = g.ld32(owner + 0x18u);
        int32_t count = static_cast<int32_t>(g.ld32(queue + 8u));
        uint32_t item = 0;
        if (count != 0)
            item = g.ld32(g.ld32(queue) + g.ld32(queue + 0xCu) * 4u);
        if (count != 0)
        {
            if (1 < count)
            {
                const uint32_t head = g.ld32(queue + 0xCu) + 1u;
                count = static_cast<int32_t>(g.ld32(queue + 4u)); // a2 = capacity
                g.st32(queue + 0xCu, head);
                if (!(static_cast<int32_t>(head) < count))
                    g.st32(queue + 0xCu, head - static_cast<uint32_t>(count));
                g.st32(queue + 8u, g.ld32(queue + 8u) - 1u);
            }
            else
            {
                g.st32(queue + 8u, 0);
                g.st32(queue + 0xCu, 0);
            }
        }
        if (item != 0)
            call(rdram, ctx, runtime, 0x2022E0u, {item, queue, static_cast<uint32_t>(count), queue});
    }
    const uint32_t queue = g.ld32(owner + 0x18u);
    g.st32(queue + 8u, 0);
    g.st32(queue + 0xCu, 0);
    ret(ctx, queue);
}
