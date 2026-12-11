// 0x1F7660 SoftDoubleSub_1F7660(a, b): as 0x1F7608, but flips the sign word (+4) of b's record before 0x1F73C8
// (a - b as a + -b).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F7660, SoftDoubleSub_1F7660, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x90);
    g.st64(f.at(0x60), reg64(ctx, 4));
    g.st64(f.at(0x68), reg64(ctx, 5));
    g.st64(f.at(0x70), reg64(ctx, 16));
    g.st64(f.at(0x80), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x1F7328u, {f.at(0x60), f.at(0)});
    call(rdram, ctx, runtime, 0x1F7328u, {f.at(0x68), f.at(0x20)});
    const uint32_t sign = g.ld32(f.at(0x24)) ^ 1u;
    setReg(ctx, 2, sign);
    g.st32(f.at(0x24), sign);
    call(rdram, ctx, runtime, 0x1F73C8u, {f.at(0), f.at(0x20), f.at(0x40)});
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1F71F8u);
    retVoid(ctx);
}
