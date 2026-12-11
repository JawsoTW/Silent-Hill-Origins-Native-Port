// 0x1AA7B8 DestroyGlobal6F8518_1AA7B8(): Destroy_1AA5B0(the global object at 0x6F8518, 2). Reached only through the destructor table.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA7B8, DestroyGlobal6F8518_1AA7B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1AA5B0u, {0x6F8518u, 2u});
    retVoid(ctx);
}
