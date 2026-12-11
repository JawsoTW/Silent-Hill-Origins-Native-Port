// 0x204868 ReplaceBuffer206D58(obj, source): operator delete(word obj+4) (0x2022E0), obj+4 = 0; when source is not
// 0, obj+4 = 0x206D58(source, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204868, ReplaceBuffer206D58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), source = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x2022E0u, {ld32(rdram, obj + 4u)});
    st32(rdram, obj + 4u, 0);
    if (source != 0)
        st32(rdram, obj + 4u, call(rdram, ctx, runtime, 0x206D58u, {source, 0u}));
    retVoid(ctx);
}
