// 0x313C98 fflushWrapper(stream): fflush (0x313228) with the same arguments
#include "ps2x_decomp.h"

PS2X_DECOMP(0x313C98, fflushWrapper, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x313228u);
    retVoid(ctx);
}
