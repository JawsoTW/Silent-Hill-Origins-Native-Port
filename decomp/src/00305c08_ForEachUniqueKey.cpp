// 0x305C08 ForEachUniqueKey (list, fn, user): walks the list (next at +8); for each node whose key (node->+0->+0) no earlier node has, calls
// fn(key, index, user) (when fn is set) with index counting those nodes from 0; returns how many there were
#include "decomp_d.h"

PS2X_DECOMP(0x305C08, ForEachUniqueKey, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t head = arg(ctx, 0);
    const uint64_t fn = reg64(ctx, 5), user = reg64(ctx, 6);
    uint32_t count = 0;
    for (uint32_t node = head; node != 0; node = g.ld32(node + 8))
    {
        uint32_t other = head;
        while (other != node && g.ld32(g.ld32(other)) != g.ld32(g.ld32(node)))
            other = g.ld32(other + 8);
        if (other != node)
            continue; // seen before
        if (fn != 0)
        {
            setReg(ctx, 4, g.ld32(g.ld32(node)));
            setReg(ctx, 5, count);
            setReg64(ctx, 6, user);
            jal(rdram, ctx, runtime, static_cast<uint32_t>(fn));
        }
        count++;
    }
    ret(ctx, count);
}
