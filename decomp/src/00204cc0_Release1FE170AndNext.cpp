// 0x204CC0 Release1FE170AndNext(obj): 0x1FE170(word obj+0); then, when obj+4 is set, 0x203948(word obj+4, obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204CC0, Release1FE170AndNext, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1FE170u, {ld32(rdram, obj)});
    const uint32_t next = ld32(rdram, obj + 4u);
    setReg(ctx, 4, next);
    if (next != 0)
        call(rdram, ctx, runtime, 0x203948u, {next, obj});
    retVoid(ctx);
}
