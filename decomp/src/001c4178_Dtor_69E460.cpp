// 0x1C4178 Dtor_69E460(obj, flags): destructor of the class with vtable 0x69E460 (at +0x258): puts it back, then the
// base destructor 0x1B5C88(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4178, Dtor_69E460, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x69E460u);
    setReg(ctx, 3, obj);
    st32(rdram, obj + 0x258u, 0x69E460u);
    call(rdram, ctx, runtime, 0x1B5C88u, {});
    retVoid(ctx);
}
