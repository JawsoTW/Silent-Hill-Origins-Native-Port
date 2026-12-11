// 0x151E28 RefreshTable338558(obj): r = func_180DF8 (0x180DF8)(0x692458, 1); unless func_1F3580 (0x1F3580)() is 5
// (then it returns 0 at once), each of the 5 entries {?, key, value} (12 bytes) at 0x338558 gets value =
// func_1B44D0 (0x1B44D0)(key), obj->+0xC = 0 and r is returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x151E28, RefreshTable338558, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x180DF8u, {0x692458u, 1});
    const uint64_t result = reg64(ctx, 2);
    call(rdram, ctx, runtime, 0x1F3580u);
    if (reg64(ctx, 2) == 5)
        return ret(ctx, 0);
    for (uint32_t entry = 0x338558u; entry < 0x338558u + 5 * 0xC; entry += 0xC)
    {
        call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(entry + 4)});
        g.st32(entry + 8, reg(ctx, 2));
    }
    g.st32(obj + 0xC, 0);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
