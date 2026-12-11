// 0x14D390 AddByte62Flags_14D390(obj, bits): func_25EC78 (0x25EC78)(obj, GetByte62_25EC98 (0x25EC98)(obj, bits)
// | bits); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14D390, AddByte62Flags_14D390, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4), bits = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x25EC98u);
    setReg64(ctx, 5, reg64(ctx, 2) | bits);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x25EC78u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
