// 0x13C488 Call24B528ThenLinkIntoList731084_13C488(obj, p): obj->+0x40->+0x10 (64-bit) = p->+0 (8 bytes), then
// obj->+0x40->+0x18 (64-bit) = p->+8 (8 bytes), then obj->+0x40->+0x20 (64-bit) = p->+0x10 (8 bytes), then
// obj->+0x40->+0x28 (64-bit) = p->+0x18 (8 bytes), then obj->+0x40->+0x30 (64-bit) = p->+0x20 (8 bytes), then
// obj->+0x40->+0x38 (64-bit) = p->+0x28 (8 bytes), then obj->+0x40->+0x40 (64-bit) = p->+0x30 (8 bytes), then
// obj->+0x40->+0x48 (64-bit) = p->+0x38 (8 bytes), then 0x24B528(obj->+0x40 + 0x10, 0, p->+0x30 (8 bytes), p->+0x38
// (8 bytes)), then LinkIntoList731084 (0x2264B8)(obj->+0x40); returns what the last call returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13C488, Call24B528ThenLinkIntoList731084_13C488, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x40);
    const uint64_t t2 = g.ldu64(p);
    const uint64_t t3 = g.ldu64(p + 8);
    const uint64_t t4 = g.ldu64(p + 0x10);
    const uint64_t t5 = g.ldu64(p + 0x18);
    g.stu64(t1 + 0x10, t2);
    g.stu64(t1 + 0x18, t3);
    g.stu64(t1 + 0x20, t4);
    g.stu64(t1 + 0x28, t5);
    const uint64_t t6 = g.ldu64(p + 0x20);
    const uint64_t t7 = g.ldu64(p + 0x28);
    const uint64_t t8 = g.ldu64(p + 0x30);
    const uint64_t t9 = g.ldu64(p + 0x38);
    g.stu64(t1 + 0x30, t6);
    g.stu64(t1 + 0x38, t7);
    g.stu64(t1 + 0x40, t8);
    g.stu64(t1 + 0x48, t9);
    setReg64(ctx, 6, t8);
    setReg64(ctx, 7, t9);
    call(rdram, ctx, runtime, 0x24B528u, {t1 + 0x10, 0});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
    retVoid(ctx);
}
