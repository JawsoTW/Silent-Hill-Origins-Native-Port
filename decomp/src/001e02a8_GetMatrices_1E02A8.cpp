// 0x1E02A8 GetMatrices_1E02A8(obj): returns the matrix block at obj + *0x33E6D4 + 0x10, making it first for
// objects of kind 5 or 6 (0x280B80(obj)): 0x80 bytes from the allocator *0x7310D0(0x80, 0x40000), two 4x4
// identity matrices with the flags 0x20003 added to their +0xC words, handed to 0x2811C8(obj, block, 0) (kind 5)
// or 0x2811C8(obj, block, block + 0x40) (kind 6). Other kinds, or no memory: 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E02A8, GetMatrices_1E02A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t kOff = 0x33E6D4u;
    const uint32_t have = g.ld32(obj + g.ld32(kOff) + 0x10u);
    if (have != 0)
    {
        setReg(ctx, 3, 0x340000u);
        ret(ctx, have);
        return;
    }
    const uint32_t kind = call(rdram, ctx, runtime, 0x280B80u, {obj, 0});
    const uint32_t mode = kind == 6u ? 2u : kind == 5u ? 1u : 0u;
    if (mode == 0)
    {
        setReg(ctx, 3, 0x730000u);
        ret(ctx, 0);
        return;
    }
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {0x80u, 0x40000u});
    if (block == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + g.ld32(kOff) + 0x10u, block);
    for (uint32_t m = 0; m < 2; ++m)
    {
        const uint32_t mat = block + m * 0x40u;
        const uint32_t flags = g.ld32(mat + 0xCu) | 0x20003u;
        g.stf(mat + 0x28u, 1.0f);
        g.stf(mat + 0x14u, 1.0f);
        if (m == 0)
            g.st32(mat + 0xCu, flags);
        g.stf(mat, 1.0f);
        static const uint8_t kZero[9] = {0x10, 0x08, 0x04, 0x24, 0x20, 0x18, 0x38, 0x34, 0x30};
        for (uint8_t z : kZero)
            g.stf(mat + z, 0.0f);
        if (m == 1)
            g.st32(mat + 0xCu, g.ld32(mat + 0xCu) | 0x20003u);
    }
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    call(rdram, ctx, runtime, 0x2811C8u, {obj, block, mode == 1u ? 0u : block + 0x40u});
    setReg(ctx, 3, obj + g.ld32(kOff));
    ret(ctx, g.ld32(obj + g.ld32(kOff) + 0x10u));
}
