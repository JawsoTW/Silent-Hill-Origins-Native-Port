// 0x1DA278 AttachNamed1DA278(obj, name): v = 0x1D9908(obj, name); with the context at obj+0x40 made current
// (0x10ADB8(it)), r = 0x2DC828(0, name, v, 0, 0, 0); 0x10ADB8(0); 0x107A18(0x6A1A70, obj+0x40 word); the function in
// the word at 0x7310D4 (RwEngineInstance) with 0; obj+0x18 = r. Returns r (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA278, AttachNamed1DA278, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1D9908u);
    const uint64_t v = reg64(ctx, 2);
    call(rdram, ctx, runtime, 0x10ADB8u, {g.ld32(obj + 0x40u)});
    setReg(ctx, 4, 0);
    setReg64(ctx, 5, name);
    setReg64(ctx, 6, v);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    call(rdram, ctx, runtime, 0x2DC828u);
    const uint64_t r = reg64(ctx, 2);
    call(rdram, ctx, runtime, 0x10ADB8u, {0u});
    call(rdram, ctx, runtime, 0x107A18u, {0x6A1A70u, g.ld32(obj + 0x40u)});
    const uint32_t fn = g.ld32(0x7310D4u);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0u});
    g.st32(obj + 0x18u, static_cast<uint32_t>(r));
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
