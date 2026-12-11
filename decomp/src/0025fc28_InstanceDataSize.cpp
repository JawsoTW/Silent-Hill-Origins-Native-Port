// 0x25FC28 InstanceDataSize(obj): 0 unless the geometry from 0x25C620(obj) has flag 0x1000000 (+8). Otherwise
// 16 plus, for each entry in the list in obj's plugin data (offset at 0x6B41B4; count first, then pointers), 8 plus
// the entry's size (+8) minus the gap between the entry and its data (+0x20).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25FC28, InstanceDataSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0);
    const uint32_t geometry = call(rdram, ctx, runtime, 0x25C620u);
    if ((g.ld32(geometry + 8) & 0x1000000u) == 0)
    {
        setReg(ctx, 3, 0);
        return ret(ctx, 0);
    }
    uint32_t size = 0x10;
    const uint32_t list = g.ld32(obj + g.ld32(0x6B41B4u));
    const uint32_t count = g.ld32(list);
    if (count != 0)
    {
        uint32_t i = 0, at = list + 4;
        do
        {
            const uint32_t entry = g.ld32(at);
            ++i;
            at += 4;
            const uint32_t gap = g.ld32(entry + 0x20) - entry;
            size = size + 8 + (g.ld32(entry + 8) - gap);
        } while (i < count);
    }
    ret(ctx, size);
}
