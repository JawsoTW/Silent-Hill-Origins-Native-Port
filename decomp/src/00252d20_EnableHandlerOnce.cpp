// 0x252D20 EnableHandlerOnce(obj): s = obj + the offset at 0x73561C; if s->+0 is set and s->+0x14 is 0: s->+0x14 = 1,
// s->+0x28 = 0x25C800(obj) (obj->+0x68), then 0x25C7E0 SetHandler68(obj, 0x252300). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252D20, EnableHandlerOnce, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), s = obj + g.ld32(0x73561Cu);
    if (g.ld32(s) != 0 && g.ld32(s + 0x14) == 0)
    {
        g.st32(s + 0x14, 1);
        g.st32(s + 0x28, call(rdram, ctx, runtime, 0x25C800u, {obj}));
        call(rdram, ctx, runtime, 0x25C7E0u, {obj, 0x252300u});
    }
    ret(ctx, obj);
}
