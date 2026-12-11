// 0x201C60 Register70F715716(): 0x200148(0x70F, 0x201A08), (0x715, 0x201A88) and (0x716, 0x201B70) (three handlers).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x201C60, Register70F715716, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x200148u, {0x70Fu, 0x201A08u});
    call(rdram, ctx, runtime, 0x200148u, {0x715u, 0x201A88u});
    call(rdram, ctx, runtime, 0x200148u, {0x716u, 0x201B70u});
    retVoid(ctx);
}
