// 0x1FB080 TypeInfoDtor_1FB080(obj, flags): destructor of a type_info subclass: passes straight on to type_info's
// (0x1FAB80, which resets the vtable and frees obj when bit 0 of flags is set).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FB080, TypeInfoDtor_1FB080, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FAB80u);
    retVoid(ctx);
}
