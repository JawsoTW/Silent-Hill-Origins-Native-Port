// 0x1F6C20 JumpTo1F8430(): tail jump to 0x1F8430 (calls the handler held at 0x5BEC50).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F6C20, JumpTo1F8430, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1F8430u);
    retVoid(ctx);
}
