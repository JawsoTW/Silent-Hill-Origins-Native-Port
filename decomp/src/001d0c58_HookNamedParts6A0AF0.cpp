// 0x1D0C58 HookNamedParts6A0AF0(model): for each of the parts named at 0x6A0AF0 and 0x6A0B08 that
// 0x1B2650(model, name) finds, sets two callbacks with 0x1AF228(part, kind, fn): kind 14 (0x1D0D30 / 0x1D0E08) and the
// kind 0x1B3898() gives (0x1D0D88 / 0x1D0E60). Returns 1, or 0 when model is 0. 0x40-byte frame: return address at
// +0, s2..s0 at +0x10..+0x30.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D0C58, HookNamedParts6A0AF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t model = reg64(ctx, 4);
    Frame f(ctx, 0x40);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], 48);
    g.st64(f.at(0x30), s[0]);
    g.st64(f.at(0x38), s[1]);
    g.st64(f.at(0x20), s[2]);
    g.st64(f.at(0x28), s[3]);
    g.st64(f.at(0x10), s[4]);
    g.st64(f.at(0x18), s[5]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 17, model);
    if (model == 0)
    {
        std::memcpy(&ctx->r[16], s, 48);
        setReg(ctx, 2, 0);
        return retVoid(ctx);
    }
    setReg(ctx, 18, 1);
    // Finds one named part and sets its two callbacks.
    const auto hook = [&](uint32_t name, uint32_t fn14, uint32_t fnKind)
    {
        setReg64(ctx, 4, model);
        setReg(ctx, 5, name);
        call(rdram, ctx, runtime, 0x1B2650u);
        const uint64_t part = reg64(ctx, 2);
        setReg64(ctx, 16, part);
        setReg(ctx, 6, 0x1D0000u);
        if (part == 0)
            return;
        setReg64(ctx, 4, part);
        setReg(ctx, 5, 0xEu);
        setReg(ctx, 6, fn14);
        call(rdram, ctx, runtime, 0x1AF228u);
        call(rdram, ctx, runtime, 0x1B3898u);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg64(ctx, 4, part);
        setReg(ctx, 6, fnKind);
        call(rdram, ctx, runtime, 0x1AF228u);
    };
    hook(0x6A0AF0u, 0x1D0D30u, 0x1D0D88u);
    setReg(ctx, 5, 0x6A0000u);
    hook(0x6A0B08u, 0x1D0E08u, 0x1D0E60u);
    std::memcpy(&ctx->r[16], s, 48);
    setReg(ctx, 2, 1);
    retVoid(ctx);
}
