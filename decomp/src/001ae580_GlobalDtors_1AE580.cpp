// 0x1AE580 GlobalDtors_1AE580(): destroys this file's globals: StaticInit_1ADFC8(0, 0xFFFF) (the compiler's static initialisation and
// destruction function, called with initialise = 0). Reached only through the constructor / destructor tables.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AE580, GlobalDtors_1AE580, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1ADFC8u, {0u, 0xFFFFu});
    retVoid(ctx);
}
