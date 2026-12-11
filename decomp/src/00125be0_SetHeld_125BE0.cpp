// 0x125BE0 SetHeld_125BE0(obj, on): when obj->+0xC70 is set: SetActive_1058A0 (0x1058A0)(it, on), then registers
// 0x6F8888 in obj + 0x38 when on (func_1FF260 (0x1FF260)(list, 0x6F8888, 0, 0x8000)) or removes it (func_1FEC30
// (0x1FEC30))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125BE0, SetHeld_125BE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 5);
    if (g.ld32(obj + 0xC70) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1058A0u, {g.ld32(obj + 0xC70)});
    if (on != 0)
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8888u, 0, 0x8000});
    else
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8888u});
    retVoid(ctx);
}
