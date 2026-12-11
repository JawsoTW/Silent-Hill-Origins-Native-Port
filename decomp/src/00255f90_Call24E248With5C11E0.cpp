// 0x255F90 Call24E248With5C11E0(a): returns 0x24E248(0x5C11E0, a) (0x5C11E0 is one of the engine's plugin
// registries).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x255F90, Call24E248With5C11E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x24E248u, {0x5C11E0u, arg(ctx, 0)});
    ctx->pc = reg(ctx, 31);
}
