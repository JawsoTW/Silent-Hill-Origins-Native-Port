// 0x292E58 ForEachTriangleWithCallback(atomic, query) (reached through a pointer; its funcs2 entry 0x292E50 starts
// with a dead epilogue): sets the query's callback (+0x18) to 0x292E98 and walks the atomic's triangles with
// ForEachTriangle293070(atomic, query). Returns atomic.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x292E58, ForEachTriangleWithCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t atomic = arg(ctx, 0), query = arg(ctx, 1);
    g.st32(query + 0x18u, 0x292E98u);
    call(rdram, ctx, runtime, 0x293070u, {atomic, query});
    return ret(ctx, atomic);
}
