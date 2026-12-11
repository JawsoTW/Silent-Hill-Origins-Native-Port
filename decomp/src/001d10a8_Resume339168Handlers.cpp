// 0x1D10A8 Resume339168Handlers(...): 0x180F38(...); if the word at +0x14C of the object at 0x339168 is set,
// 0x1D2840(0x6A0BE0, 0); then 0x18B320(word at 0x338ACC), 0x190260(word at 0x338B2C) and 0x1B2430(object at
// 0x339168, 0). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D10A8, Resume339168Handlers, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x180F38u);
    const uint32_t obj = g.ld32(0x339168u);
    setReg(ctx, 2, obj);
    const uint32_t flag = g.ld32(obj + 0x14Cu);
    setReg(ctx, 3, flag);
    setReg(ctx, 4, 0x6A0000u);
    if (flag != 0)
        call(rdram, ctx, runtime, 0x1D2840u, {0x6A0BE0u, 0u});
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x18B320u, {g.ld32(0x338ACCu)});
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x190260u, {g.ld32(0x338B2Cu)});
    call(rdram, ctx, runtime, 0x1B2430u, {g.ld32(0x339168u), 0u});
    ret(ctx, 1);
}
