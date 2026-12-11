// 0x2056C8 GetStatic_735570(): a function-local static: the first time (guard word 0x702D08 still 0) the guard is
// set to 1, the object at 0x735570 becomes {+0 0, +4 0, +8 0, +0xC vtable 0x6A3EE8} and its destructor 0x206238
// is registered with atexit (0x314EB8). Returns 0x735570.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2056C8, GetStatic_735570, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = 0x735570u;
    setReg(ctx, 6, 0x700000u); // the game keeps the guard's base in a2 (seen by the atexit call)
    if (ld32(rdram, 0x702D08u) == 0)
    {
        st32(rdram, 0x702D08u, 1);
        st32(rdram, obj + 8u, 0);
        st32(rdram, obj + 0xCu, 0x6A3EE8u);
        st32(rdram, obj, 0);
        st32(rdram, obj + 4u, 0);
        setReg(ctx, 3, 1);
        setReg(ctx, 5, obj);
        call(rdram, ctx, runtime, 0x314EB8u, {0x206238u});
    }
    ret(ctx, obj);
}
