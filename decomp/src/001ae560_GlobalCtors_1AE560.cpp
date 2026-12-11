// 0x1AE560 GlobalCtors_1AE560(): constructs this file's globals: StaticInit_1ADFC8(1, 0xFFFF) (the compiler's static initialisation and
// destruction function, called with initialise = 1). Reached only through the constructor / destructor tables.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AE560, GlobalCtors_1AE560, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1ADFC8u, {1u, 0xFFFFu});
    retVoid(ctx);
}
