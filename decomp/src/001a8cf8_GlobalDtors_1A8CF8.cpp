// 0x1A8CF8 GlobalDtors_1A8CF8(): destroys this file's globals: StaticInit_1A8B88(0, 0xFFFF) (the compiler's static initialisation and
// destruction function, called with initialise = 0). Reached only through the constructor / destructor tables.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8CF8, GlobalDtors_1A8CF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1A8B88u, {0u, 0xFFFFu});
    retVoid(ctx);
}
