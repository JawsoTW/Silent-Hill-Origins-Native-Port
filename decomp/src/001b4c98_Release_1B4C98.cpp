// 0x1B4C98 Release_1B4C98(obj): with a model at +0: 0x25E898(model, +4), 0x25E488(model, +8), 0x22B5A8(+8, 0),
// 0x22B5A8(+4, 0), 0x25E668(model, +0x14), 0x25C730(model), +0 = 0; then +0x10 and +0xC (0x226348), +8 (0x225210)
// and +4 (0x2577D0) are released and cleared when set; then 0x1B4D70(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B4C98, Release_1B4C98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t model = g.ld32(obj);
    setReg(ctx, 4, model);
    if (model != 0)
    {
        call(rdram, ctx, runtime, 0x25E898u, {model, g.ld32(obj + 4u)});
        call(rdram, ctx, runtime, 0x25E488u, {g.ld32(obj), g.ld32(obj + 8u)});
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 8u), 0});
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 4u), 0});
        call(rdram, ctx, runtime, 0x25E668u, {g.ld32(obj), g.ld32(obj + 0x14u)});
        call(rdram, ctx, runtime, 0x25C730u, {g.ld32(obj)});
        g.st32(obj, 0);
    }
    const struct { uint32_t off, fn; } kParts[4] = {{0x10u, 0x226348u}, {0xCu, 0x226348u}, {8u, 0x225210u}, {4u, 0x2577D0u}};
    for (const auto &p : kParts)
    {
        const uint32_t part = g.ld32(obj + p.off);
        setReg(ctx, 4, part);
        if (part == 0)
            continue;
        call(rdram, ctx, runtime, p.fn, {part});
        g.st32(obj + p.off, 0);
    }
    call(rdram, ctx, runtime, 0x1B4D70u, {obj});
    retVoid(ctx);
}
