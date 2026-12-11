// 0x1FE670 StaticInit_1FE548(): 0x1FE548(1, 0xFFFF): this file's global constructors (gcc __static_initialization_and_destruction_0).
// The game's code starts 8 bytes after the bounds in funcs2.json.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FE670, StaticInit_1FE548, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FE548u, {1u, 0xFFFFu});
    retVoid(ctx);
}
