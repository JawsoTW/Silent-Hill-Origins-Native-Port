// 0x14CF78 SetFlag4ReturnFirst_14CF78(obj, on): SetFlag4At2_1DA868 (0x1DA868)(obj, on != 0); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14CF78, SetFlag4ReturnFirst_14CF78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 5, reg64(ctx, 5) != 0 ? 1 : 0);
    call(rdram, ctx, runtime, 0x1DA868u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
