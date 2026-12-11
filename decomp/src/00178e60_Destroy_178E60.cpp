// 0x178E60 Destroy_178E60(obj, flags): a destructor: vtables +0x3C = 0x696948 and +0x34 = 0x696968; when obj->+0xC0
// is set it is freed (func_2022E0 (0x2022E0)) and +0xC0 = +0xC4 = 0; then the base destructor func_13C210
// (0x13C210)(obj,
// flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x178E60, Destroy_178E60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x696948u);
    g.st32(o + 0x34, 0x696968u);
    if (g.ld32(o + 0xC0) != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(o + 0xC0)});
        g.st32(o + 0xC0, 0);
        g.st32(o + 0xC4, 0);
    }
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
