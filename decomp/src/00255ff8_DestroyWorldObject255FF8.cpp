// 0x255FF8 DestroyWorldObject255FF8(obj): holds a reference (+0xE) while it calls 0x256620(obj, 0xFFF) and
// 0x24E5F8(0x5C1210, obj), frees the block at +0x5C (engine free hook 0x7310D4) and clears it, and calls
// 0x2580C8(obj + 0x20); then drops the reference and frees obj itself. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x255FF8, DestroyWorldObject255FF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t obj = arg(ctx, 0);
    const uint32_t refs = g.ld16(obj + 0xE) + 1;
    setReg(ctx, 2, refs);
    g.st16(obj + 0xE, static_cast<uint16_t>(refs));
    call(rdram, ctx, runtime, 0x256620u, {obj, 0xFFF});
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C1210u, obj});
    const uint32_t block = g.ld32(obj + 0x5C);
    setReg(ctx, 2, rw_engine::kGlobals);
    if (block != 0)
    {
        const uint32_t fn = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {block});
        g.st32(obj + 0x5C, 0);
    }
    call(rdram, ctx, runtime, 0x2580C8u, {obj + 0x20});
    const uint32_t left = g.ld16(obj + 0xE) - 1;
    setReg(ctx, 3, left);
    g.st16(obj + 0xE, static_cast<uint16_t>(left));
    const uint32_t fn = g.ld32(rw_engine::kFree);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {obj, rw_engine::kGlobals});
    ret(ctx, 1);
}
