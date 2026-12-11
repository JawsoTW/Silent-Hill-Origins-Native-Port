// 0x2D9C98 CallHandlerEntryByRef2 (obj, index, unused, value): returns 0 for no obj; else entry = obj->+4->+4 + index*8 ({handler, u16 id})
// and handler(obj->+0, id, &value) is called with value in a word of the 0x30-byte stack frame (a3 still holds it too);
// returns obj if the handler returned non-zero, else 0 (the same code as 0x2D9C40)
#include "decomp_d.h"

PS2X_DECOMP(0x2D9C98, CallHandlerEntryByRef2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    g.st32(frame.at(0), arg(ctx, 3)); // the value, passed by reference
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t entry = g.ld32(g.ld32(obj + 4) + 4) + (arg(ctx, 1) << 3);
    const uint32_t r = jal(rdram, ctx, runtime, g.ld32(entry), {g.ld32(obj), g.ld16(entry + 4), frame.at(0)});
    ret(ctx, r != 0 ? obj : 0u);
}
