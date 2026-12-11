// 0x22AEA8 RwTextureSetMaskName(texture, name) (RenderWare): copies up to 0x20 characters of name into the texture's
// mask name (+0x30) with stringFuncs rwstrncpy. If name is 0x20 characters or longer (stringFuncs rwstrlen), reports
// error 0x8000001E (0x24A120 with name, 0x20, 0x1F, name[0x1F]; then 0x24A068 RwError on an error record {1, code}
// on the stack) and ends the stored mask name at +0x4F. Returns texture.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x22AEA8, RwTextureSetMaskName, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kStrncpy = rw_engine::kGlobals + 0xD0u; // stringFuncs.rwstrncpy
    const uint64_t texture = reg64(ctx, 4), name = reg64(ctx, 5);
    const uint32_t t = static_cast<uint32_t>(texture), n = static_cast<uint32_t>(name);
    setReg(ctx, 4, t + 0x30u);
    setReg(ctx, 6, 0x20u);
    call(rdram, ctx, runtime, g.ld32(kStrncpy));
    setReg64(ctx, 4, name);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kStrlen));
    if (reg64(ctx, 2) < 0x20u)
    {
        setReg64(ctx, 2, texture);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t errorRecord = stackFrame.at(0);
    g.st32(errorRecord, 1);
    setReg64(ctx, 5, name);
    call(rdram, ctx, runtime, 0x24A120u,
         {0x8000001Eu, n, 0x20u, 0x1Fu, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(n + 0x1Fu))))});
    g.st32(errorRecord + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {errorRecord});
    g.st8(t + 0x4Fu, 0);
    setReg64(ctx, 2, texture);
    ctx->pc = reg(ctx, 31);
}
