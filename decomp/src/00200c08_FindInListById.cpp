// 0x200C08 FindInListById(list, id): walks the nodes at list+4 (node {+0 item, +4 next}) and returns the first item
// whose virtual id function (vtable at item+0x10, entry +0x20: {delta (int16), function at +0x24}) returns id
// (compared as whole registers); 0 when none does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200C08, FindInListById, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t id = reg64(ctx, 5);
    for (uint32_t node = ld32(rdram, arg(ctx, 0) + 4u); node != 0; node = ld32(rdram, node + 4u))
    {
        const uint32_t item = ld32(rdram, node);
        const uint32_t vtable = ld32(rdram, item + 0x10u);
        const int16_t delta = static_cast<int16_t>(ld16(rdram, vtable + 0x20u));
        const uint32_t fn = ld32(rdram, vtable + 0x24u);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {item + static_cast<uint32_t>(static_cast<int32_t>(delta)), item});
        if (reg64(ctx, 2) == id)
        {
            ret(ctx, ld32(rdram, node));
            return;
        }
    }
    ret(ctx, 0);
}
