// 0x128FE8 SetHome_128FE8(obj): func_125690 (0x125690)(obj + 0x40); the x and z of func_13C3C0 (0x13C3C0)(obj
// + 0x40) go (as 8 bytes, after a memset func_3124F4 (0x3124F4) of the buffer) to both +0x3C and +0x44 of +0x2AA8;
// func_1A48A0 (0x1A48A0)(func_1A47B0 (0x1A47B0)(), obj); +0x2740 = the 12 bytes of func_13C330 (0x13C330)(obj +
// 0x40),
// +0x2770 those of func_13C3C0(obj + 0x40); +0x284C = 1, +0x2780 = 0; the 64-byte matrix obj->+0x80 + 0x10 goes to
// +0x2C80; last the virtual call +0x74 slot 0x1D0 on obj + 0x40, whose answer is returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x128FE8, SetHome_128FE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), base = obj + 0x40;
    const Frame frame(ctx, 0x60);
    const uint32_t tmp = frame.at(0), xz = frame.at(0x10), pos = frame.at(0x20);
    call(rdram, ctx, runtime, 0x125690u, {base});
    call(rdram, ctx, runtime, 0x3124F4u, {xz, 0, 8});
    const uint32_t p1 = call(rdram, ctx, runtime, 0x13C3C0u, {base});
    ctx->f[0] = g.ldf(p1);
    g.stf(xz, ctx->f[0]);
    const uint32_t p2 = call(rdram, ctx, runtime, 0x13C3C0u, {base});
    ctx->f[0] = g.ldf(p2 + 8);
    g.stf(xz + 4, ctx->f[0]);
    g.stu64(tmp, g.ldu64(xz));
    g.stu64(xz, g.ldu64(tmp));
    g.stu64(g.ld32(obj + 0x2AA8) + 0x3C, g.ldu64(xz));
    g.stu64(xz, g.ldu64(tmp));
    g.stu64(g.ld32(obj + 0x2AA8) + 0x44, g.ldu64(xz));
    setReg64(ctx, 3, g.ldu64(xz)); // v1 and a2 hold the copied 8 bytes
    setReg64(ctx, 6, g.ldu64(xz));
    const uint32_t list = call(rdram, ctx, runtime, 0x1A47B0u); // a0 is still obj + 0x40, a1 0
    call(rdram, ctx, runtime, 0x1A48A0u, {list, obj});
    const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {base});
    g.stu64(pos, g.ldu64(at));
    g.st32(pos + 8, g.ld32(at + 8));
    g.stu64(obj + 0x2740, g.ldu64(pos));
    g.st32(obj + 0x2748, g.ld32(pos + 8));
    setReg64(ctx, 6, g.ldu64(pos));
    const uint32_t at2 = call(rdram, ctx, runtime, 0x13C3C0u, {base});
    g.stu64(xz, g.ldu64(at2));
    g.st32(xz + 8, g.ld32(at2 + 8));
    g.stu64(obj + 0x2770, g.ldu64(xz));
    g.st32(obj + 0x2778, g.ld32(xz + 8));
    g.st32(obj + 0x284C, 1);
    g.st32(obj + 0x2780, 0);
    const uint32_t model = g.ld32(obj + 0x80);
    for (uint32_t i = 0; i < 0x40; i += 8)
        g.stu64(obj + 0x2C80 + i, g.ldu64(model + 0x10 + i));
    setReg64(ctx, 6, g.ldu64(model + 0x30)); // a2, a1 still hold copied words
    setReg64(ctx, 5, g.ldu64(model + 0x48));
    const uint32_t vtable = g.ld32(base + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1D0));
    const uint32_t method = g.ld32(vtable + 0x1D4);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    const uint32_t answer = call(rdram, ctx, runtime, method, {base + delta});
    ret(ctx, answer);
}
