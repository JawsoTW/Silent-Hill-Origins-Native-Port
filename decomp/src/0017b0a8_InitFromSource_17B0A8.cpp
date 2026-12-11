// 0x17B0A8 InitFromSource_17B0A8(obj, src, mode): with the record r = (src ? src + 4 : 0)->+8: copies the name
// GetField8Then4 (0x178960)(r) to obj + 0x3C and, when r->+0x50 is set, that name to obj + 0x80 (through the string copy
// hook at the word 0x731094) with obj->+0x7C pointing at it (else +0x7C = 0); obj->+0xC0 = mode
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B0A8, InitFromSource_17B0A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), mode = arg(ctx, 2);
    const uint32_t holder = reg64(ctx, 5) != 0 ? arg(ctx, 1) + 4 : 0u;
    const uint32_t record = g.ld32(holder + 8);
    const uint32_t name = call(rdram, ctx, runtime, 0x178960u, {record});
    const uint32_t copyHook = 0x731094u; // the string copy hook (0x73108C + 8)
    uint32_t fn = g.ld32(copyHook);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {obj + 0x3C, name});
    const uint32_t other = g.ld32(record + 0x50);
    g.st32(obj + 0x7C, other);
    if (other != 0)
    {
        fn = g.ld32(copyHook);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {obj + 0x80, other});
        g.st32(obj + 0x7C, obj + 0x80);
    }
    g.st32(obj + 0xC0, mode);
    retVoid(ctx);
}
