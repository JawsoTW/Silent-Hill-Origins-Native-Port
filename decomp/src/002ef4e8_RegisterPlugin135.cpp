// 0x2EF4E8 RegisterPlugin135(): registers plugin id 0x135: with the engine (RwEngineRegisterPlugin 0x225798(0,
// 0x135, 0x2EFE70, 0x2EFEF0)), then as a 0x28-byte material plugin (RpMaterialRegisterPlugin 0x257E00(0x28, 0x135,
// 0x2EF878, 0x2EF8B0, 0x2EF9B8); its offset at gp-0x6F58) and its stream callbacks (0x257E48(0x135, 0x2EEE68,
// 0x2EFBD0, 0x2EFDC8)). Returns 0 when the first or the last gives a negative result (whole registers, as the game's
// bgez / bltz), else 1 when the offset is not negative.
// 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x2EF4E0 starts with two dead
// instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EF4E8, RegisterPlugin135, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    const auto finish = [&](uint32_t result) {
        setReg(ctx, 2, result);
        setReg64(ctx, 31, g.ld64(sp));
        retVoid(ctx);
    };
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0x135u);
    setReg(ctx, 6, 0x2EFE70u);
    setReg(ctx, 7, 0x2EFEF0u);
    call(rdram, ctx, runtime, 0x225798u);
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
        return finish(0);
    setReg(ctx, 4, 0x28u);
    setReg(ctx, 5, 0x135u);
    setReg(ctx, 6, 0x2EF878u);
    setReg(ctx, 7, 0x2EF8B0u);
    setReg(ctx, 8, 0x2EF9B8u);
    call(rdram, ctx, runtime, 0x257E00u);
    g.st32(gp - 0x6F58u, reg(ctx, 2));
    setReg(ctx, 4, 0x135u);
    setReg(ctx, 5, 0x2EEE68u);
    setReg(ctx, 6, 0x2EFBD0u);
    setReg(ctx, 7, 0x2EFDC8u);
    call(rdram, ctx, runtime, 0x257E48u);
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
        return finish(0);
    finish(static_cast<int32_t>(g.ld32(gp - 0x6F58u)) < 0 ? 0u : 1u);
}
