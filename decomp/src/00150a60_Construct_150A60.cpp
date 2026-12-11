// 0x150A60 Construct_150A60(obj): vtable 0x692318 at +4, +0 = 1, resets its 48 entries of 0xD8 bytes at +8 (+0x10 =
// -1.0, the rest 0) and then clears them all (memset 0x3124F4, 0x2880 bytes) and +0x288C..+0x2898, releases what it
// holds (ReleaseAll_151548 0x151548), sets +0x2888 = 1.0 and registers for 0x6F8880, 0x6BF888 and 0x6BF8E8
// (Call1FECD8IfNot701A70 (0x1FF260)(obj, id, 0, 0x8000)). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x150A60, Construct_150A60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    g.st32(obj + 4, 0x692318u);
    g.st32(obj + 0, 1);
    ctx->f[0] = -1.0f;
    for (uint32_t k = 0; k < 48; ++k)
    {
        const uint32_t e = obj + 8 + k * 0xD8;
        g.st32(e + 0xC, 0);
        g.stf(e + 0x10, -1.0f);
        for (uint32_t off : {0x14u, 0x18u, 0x1Cu, 0x20u, 0x24u, 0x28u, 0x2Cu, 0x30u, 0x40u, 0x44u, 0x48u, 0x4Cu, 0xD0u,
                             0xD4u})
            g.st32(e + off, 0);
    }
    setReg(ctx, 3, 0xFFFFFFFFu);
    setReg(ctx, 2, obj + 8 + 48 * 0xD8);
    g.st32(obj + 0x288C, 0);
    g.st32(obj + 0x2890, 0);
    g.st32(obj + 0x2894, 0);
    g.st32(obj + 0x2898, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 8, 0, 0x2880});
    call(rdram, ctx, runtime, 0x151548u, {obj});
    ctx->f[0] = 1.0f;
    g.stf(obj + 0x2888, 1.0f);
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F8880u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF888u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF8E8u, 0, 0x8000u});
    ret(ctx, obj);
}
