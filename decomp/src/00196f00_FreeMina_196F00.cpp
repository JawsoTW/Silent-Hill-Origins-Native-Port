// 0x196F00 FreeMina_196F00(obj): when obj->+0 is the tag 'MINA' (0x4D494E41), func_1A1198 (0x1A1198)(obj->+0x4);
// then func_2022E0 (0x2022E0)(obj) (frees it); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196F00, FreeMina_196F00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t tag = g.ld32(static_cast<uint32_t>(obj));
    setReg(ctx, 2, 0x4D494E41u);
    setReg(ctx, 3, tag);
    if (tag == 0x4D494E41u)
        call(rdram, ctx, runtime, 0x1A1198u, {g.ld32(static_cast<uint32_t>(obj) + 4)});
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
