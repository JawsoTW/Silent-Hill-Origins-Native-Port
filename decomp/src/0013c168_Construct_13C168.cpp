// 0x13C168 Construct_13C168(obj): the base constructor of the game objects: the list members at +4 and +0x14
// (+0x20 = vtable 0x68F7A8) and the words +4 .. +0x30 cleared, +0x40 = 0, vtables +0x34 = 0x68F730 and +0x3C =
// 0x68F778, +0x38 = 1, then +0x40 = func_226248 (0x226248)() and func_226810 (0x226810)(it); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13C168, Construct_13C168, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x6A32D0u);
    g.st32(o + 4, 0);
    g.st32(o + 0x10, 0);
    g.st32(o + 8, 0);
    g.st32(o + 0xC, 0);
    g.st32(o + 0x20, 0x68F7A8u);
    g.st32(o + 0x14, 0);
    g.st32(o + 0x1C, 0);
    g.st32(o + 0x18, 0);
    g.st32(o + 0x24, 0);
    g.st32(o + 0x30, 0);
    g.st32(o + 0x28, 0);
    g.st32(o + 0x2C, 0);
    g.st32(o + 0x40, 0);
    g.st32(o + 0x34, 0x68F730u);
    g.st32(o + 0x3C, 0x68F778u);
    g.st32(o + 0x38, 1);
    const uint32_t h = call(rdram, ctx, runtime, 0x226248u, {0x68F778u, arg(ctx, 1), o + 0x24});
    g.st32(o + 0x40, h);
    call(rdram, ctx, runtime, 0x226810u, {h});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
