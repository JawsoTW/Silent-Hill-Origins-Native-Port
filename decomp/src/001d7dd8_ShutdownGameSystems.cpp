// 0x1D7DD8 ShutdownGameSystems(): makes the pending send of the object at 0x6F8900, then 0x1D6C08(), 0x1F0E88(),
// 0x167358(), 0x1D87D8(), 0x1D2EB0(0), 0x216EC0(), 0x1D76E0(), 0x2043B0(), then the pending send of the object at
// 0x6F8908. (A send: if the object is not the one at 0x701A70 and its first word is set, 0x1FF460(&{obj, 0}, obj)
// with the record on the stack: 0x40-byte frame, return address at +0x20, s0 at +0x30.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D7DD8, ShutdownGameSystems, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x40);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x30), s0[0]);
    g.st64(f.at(0x38), s0[1]);
    g.st64(f.at(0x20), reg64(ctx, 31));
    const auto send = [&](uint32_t from)
    {
        const uint32_t obj = g.ld32(from);
        const uint32_t none = g.ld32(0x701A70u);
        setReg(ctx, 2, 0x700000u);
        setReg(ctx, 3, none);
        setReg(ctx, 4, obj);
        if (obj == none)
            return;
        const uint32_t first = g.ld32(obj);
        setReg(ctx, 2, first);
        if (first == 0)
            return;
        g.st32(f.at(0), obj);
        g.st32(f.at(4), 0);
        setReg(ctx, 4, f.at(0));
        call(rdram, ctx, runtime, 0x1FF460u);
    };
    send(0x6F8900u);
    for (const uint32_t fn : {0x1D6C08u, 0x1F0E88u, 0x167358u, 0x1D87D8u})
        call(rdram, ctx, runtime, fn);
    call(rdram, ctx, runtime, 0x1D2EB0u, {0u});
    for (const uint32_t fn : {0x216EC0u, 0x1D76E0u, 0x2043B0u})
        call(rdram, ctx, runtime, fn);
    send(0x6F8908u);
    retVoid(ctx);
}
