// 0x1AA358 DestroyGlobal6F8420_1AA358(): Destroy_1A9FA8(the global object at 0x6F8420, 2). Reached only through the destructor table.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA358, DestroyGlobal6F8420_1AA358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1A9FA8u, {0x6F8420u, 2u});
    retVoid(ctx);
}
