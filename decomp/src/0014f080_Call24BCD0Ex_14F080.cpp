// 0x14F080 Call24BCD0Ex_14F080(obj, p): *p (64-bit) = obj->+0x30 (8 bytes), then p->+8 (64-bit) = obj->+0x38 (8
// bytes), then p->+0x10 (64-bit) = obj->+0x40 (8 bytes), then p->+0x18 (64-bit) = obj->+0x48 (8 bytes), then p->+0x20
// (64-bit) = obj->+0x50 (8 bytes), then p->+0x28 (64-bit) = obj->+0x58 (8 bytes), then p->+0x30 (64-bit) = obj->+0x60
// (8 bytes), then p->+0x38 (64-bit) = obj->+0x68 (8 bytes), then 0x24BCD0(p, obj + 0x7C, 2, obj->+0x50 (8 bytes),
// obj->+0x58 (8 bytes), obj->+0x60 (8 bytes), obj->+0x68 (8 bytes), t3 as it came); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14F080, Call24BCD0Ex_14F080, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint64_t pWhole = reg64(ctx, 5); // a1, all 64 bits
    const uint64_t t1 = g.ldu64(obj + 0x30);
    const uint64_t t2 = g.ldu64(obj + 0x38);
    const uint64_t t3 = g.ldu64(obj + 0x40);
    const uint64_t t4 = g.ldu64(obj + 0x48);
    g.stu64(p, t1);
    g.stu64(p + 8, t2);
    g.stu64(p + 0x10, t3);
    g.stu64(p + 0x18, t4);
    const uint64_t t5 = g.ldu64(obj + 0x50);
    const uint64_t t6 = g.ldu64(obj + 0x58);
    const uint64_t t7 = g.ldu64(obj + 0x60);
    const uint64_t t8 = g.ldu64(obj + 0x68);
    g.stu64(p + 0x20, t5);
    g.stu64(p + 0x28, t6);
    g.stu64(p + 0x30, t7);
    g.stu64(p + 0x38, t8);
    setReg64(ctx, 4, pWhole);
    setReg(ctx, 5, obj + 0x7C);
    setReg(ctx, 6, 2);
    setReg64(ctx, 7, t5);
    setReg64(ctx, 8, t6);
    setReg64(ctx, 9, t7);
    setReg64(ctx, 10, t8);
    call(rdram, ctx, runtime, 0x24BCD0u);
    retVoid(ctx);
}
