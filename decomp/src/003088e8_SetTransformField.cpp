// 0x3088E8 SetTransformField (obj, field, value): sets word field - 1 (0..4) of obj's +0x14 record; fields 2-4 ignore a 0 value; returns obj, or
// 0 when there is no record, the field is out of range or the value was ignored
#include "decomp_d.h"

PS2X_DECOMP(0x3088E8, SetTransformField, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64), value = arg(ctx, 2);
    if (obj64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t rec = g.ld32(obj + 0x14);
    const uint32_t index = arg(ctx, 1) - 1;
    if (rec == 0 || index >= 5 || (index >= 1 && index <= 3 && value == 0))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(rec + index * 4, value);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
