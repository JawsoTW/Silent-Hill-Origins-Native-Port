// 0x206DE0 DuplicateString_206DE0(text, extra): the same as DuplicateString (0x206D58): 0 for no text, or when
// length + extra is 0 (length from the strlen at 0x7310BC); otherwise copy = 0x202490(length + extra + 1, 2) and the
// strcpy at 0x731094 copies text in. Returns copy.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206DE0, DuplicateString_206DE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t text = arg(ctx, 0), extra = arg(ctx, 1);
    if (text == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t lengthFn = g.ld32(0x7310BCu);
    setReg(ctx, 2, lengthFn);
    const uint32_t size = call(rdram, ctx, runtime, lengthFn) + extra;
    if (size == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t copy = call(rdram, ctx, runtime, 0x202490u, {size + 1u, 2u});
    const uint32_t copyFn = g.ld32(0x731094u);
    setReg(ctx, 2, copyFn);
    call(rdram, ctx, runtime, copyFn, {copy, text});
    ret(ctx, copy);
}
