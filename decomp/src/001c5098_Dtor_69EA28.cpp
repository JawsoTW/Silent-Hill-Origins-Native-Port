// 0x1C5098 Dtor_69EA28(obj, flags): destructor of the class with vtable 0x69EA28 (+0x258): only the base destructor
// 0x1B5C88(obj, flags) runs (a tail call in all but name).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C5098, Dtor_69EA28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x258u, 0x69EA28u);
    setReg(ctx, 3, obj);
    call(rdram, ctx, runtime, 0x1B5C88u, {});
    retVoid(ctx);
}
