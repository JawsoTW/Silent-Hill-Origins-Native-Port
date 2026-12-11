// 0x248250 RunPluginFunction248250(which) (runs one of an engine plugin's function slots through 0x249038): the
// plugin data is RwEngineInstance 0x730FC8 + *(0x6B4188). Unless its +0x4C is set (checked before the 0x249008 call)
// it reports error 0x23 and returns 0. Otherwise a request block at 0x730FC8 + gp - 0x6EE8 + 0x54 gets +0x20 the
// slot's function (which 1-7 = +0x10, +0x14, +4, +0xC, +8, -, +0x1C; 6 and others report error 0x25 and leave 0),
// +0x24 which, +0x28 0, +0x2C the halfword at +0x48 of the instance; then 0x249038(+0x20 function, block, 0) runs
// it. Returns 1 when that returns non-zero, else 0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x248250, RunPluginFunction248250, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    static const uint32_t kAt[4] = {0x50, 0x40, 0x30, 0x20}; // s0-s3
    for (int i = 0; i < 4; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 4; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        ret(ctx, v0);
    };
    const uint32_t sp = frame.at(0);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t engine = 0x730FC8u;
    const uint64_t which64 = reg64(ctx, 4);
    const uint32_t which = static_cast<uint32_t>(which64);
    auto error = [&](uint32_t code)
    {
        g.st32(sp, 1);
        g.st32(sp + 4u, static_cast<uint32_t>(call(rdram, ctx, runtime, 0x24A120u, {code})));
        call(rdram, ctx, runtime, 0x24A068u, {sp});
    };

    const bool ready = g.ld32(g.ld32(0x6B4188u) + engine + 0x4Cu) != 0;
    call(rdram, ctx, runtime, 0x249008u);
    if (!ready)
    {
        error(0x23u);
        return finish(0);
    }
    const uint32_t at = g.ld32(gp - 0x6EE8u);
    const uint32_t block = engine + at + 0x54u;
    g.st32(block + 0x20u, 0);
    g.st32(block + 0x24u, which);
    g.st32(block + 0x28u, 0);
    g.st32(block + 0x2Cu, g.ld16(at + engine + 0x48u));
    static const uint32_t kSlot[8] = {0, 0x10, 0x14, 4, 0xC, 8, 0, 0x1C};
    if (which - 1u < 7u && which != 6u)
        g.st32(block + 0x20u, g.ld32(g.ld32(0x6B4188u) + engine + kSlot[which]));
    else
    {
        setReg64(ctx, 5, which64);
        error(0x25u);
    }
    setReg(ctx, 6, 0);
    if (call(rdram, ctx, runtime, 0x249038u, {g.ld32(block + 0x20u), block}) == 0)
        return finish(0);
    finish(1);
}
