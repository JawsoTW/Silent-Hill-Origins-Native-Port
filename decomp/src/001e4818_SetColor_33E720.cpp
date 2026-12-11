// 0x1E4818 SetColor_33E720(rgba): if the object at 0x33E720 is set: when the word at 0x33E704 is set the alpha
// (top byte) gets + 0x50, 0xFF at most; then 0x1E71F0(object, rgba) (SetColorAndAlpha; rgba zero-extended). Goes
// through the stack as the game does (0x30-byte frame, return address at +0x20).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E4818, SetColor_33E720, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x30);
    const uint32_t obj = g.ld32(0x33E720u);
    g.st64(f.at(0x20), reg64(ctx, 31));
    g.st32(f.at(0), arg(ctx, 0));
    if (obj == 0)
        return ret(ctx, 0);
    const uint32_t boost = g.ld32(0x33E704u);
    uint32_t a = g.ld8(f.at(3));
    if (boost != 0)
    {
        a += 0x50u;
        if (!(static_cast<int32_t>(a) < 0x100))
            a = 0xFF;
        g.st8(f.at(3), static_cast<uint8_t>(a));
    }
    const uint32_t c = g.ld32(f.at(0));
    g.st32(f.at(0x10), c);
    setReg64(ctx, 5, g.ld32(f.at(0x10)));
    setReg(ctx, 4, g.ld32(0x33E720u));
    call(rdram, ctx, runtime, 0x1E71F0u);
    retVoid(ctx);
}
