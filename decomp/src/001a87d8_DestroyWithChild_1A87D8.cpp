// 0x1A87D8 DestroyWithChild_1A87D8(obj, flags): sets obj +0 (the vtable) to 0x69B3F0; when the child at +0xC is set
// it calls the child's virtual slot +0x10 (this adjusted by the halfword there) with 3; then sets +0 to the base
// vtable 0x69B440 and frees obj (OperatorDelete_2022E0) when bit 0 of flags is set. Reached only through a vtable.
// (funcs2 starts it 10 words early, dead tails.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A87D8, DestroyWithChild_1A87D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flags = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    setReg(ctx, 2, 0x69B3F0u);
    g.st32(obj, 0x69B3F0u);
    const uint32_t child = g.ld32(obj + 0xCu);
    setReg(ctx, 6, child);
    if (child != 0u)
    {
        const uint32_t vtable = g.ld32(child);
        setReg(ctx, 2, vtable);
        const uint32_t fn = g.ld32(vtable + 0x14u);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {child + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x10u))), 3u});
    }
    setReg(ctx, 2, 0x69B440u);
    setReg(ctx, 3, flags & 1u);
    g.st32(obj, 0x69B440u);
    if ((flags & 1u) != 0u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
