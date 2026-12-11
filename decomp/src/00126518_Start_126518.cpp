// 0x126518 Start_126518(obj, other, a, pos, t, f): func_13C308 (0x13C308)(other - 0x44 (0 for none), a
// stack buffer), obj->+0xE10 = t, the 12 bytes at pos go to obj + 0xE00, then method 0xD0 of obj's vtable at +0x34
// with (other - 0x44, the buffer, a, 0) and f
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126518, Start_126518, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), other = arg(ctx, 1), a = arg(ctx, 2), pos = arg(ctx, 3), t = arg(ctx, 4);
    const float f = ctx->f[12];
    const Frame frame(ctx, 0x80);
    const uint32_t base = other != 0 ? other - 0x44 : 0u;
    call(rdram, ctx, runtime, 0x13C308u, {base, frame.at(0), a, pos, t});
    g.st32(obj + 0xE10, t);
    g.stu64(obj + 0xE00, g.ldu64(pos));
    g.st32(obj + 0xE08, g.ld32(pos + 8));
    ctx->f[12] = f;
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xD0));
    const uint32_t method = g.ld32(vtable + 0xD4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, base, frame.at(0), a, 0});
    retVoid(ctx);
}
