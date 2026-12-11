// 0x24B9F0 CopyMatrixFast(dst, src): when src's flags (+0xC) have bit 0x20000 and so does the engine's matrix
// state word (engine globals + the offset at 0x6B3F60, +4), copies the 64-byte matrix with quadword moves.
// Otherwise copies it with 0x24AD80 (flags & 3 == 3) or 0x24AE78. Returns dst.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24B9F0, CopyMatrixFast, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t dst = reg64(ctx, 4);
    const uint32_t d = static_cast<uint32_t>(dst), src = arg(ctx, 1);
    const uint32_t flags = g.ld32(src + 0xC);
    setReg(ctx, 6, flags);
    const uint32_t state = g.ld32(g.ld32(0x6B3F60u) + rw_engine::kGlobals + 4);
    if ((flags & 0x20000u & state) != 0)
    {
        for (uint32_t i = 0; i < 0x40; i += 0x10)
            WRITE128((d + i) & ~0xFu, READ128((src + i) & ~0xFu));
        ctx->r[2] = READ128((src + 0x20) & ~0xFu);
        ctx->r[3] = READ128((src + 0x30) & ~0xFu);
        setReg(ctx, 4, g.ld32(0x6B3F60u) + rw_engine::kGlobals);
    }
    else
    {
        setReg(ctx, 3, flags & 3);
        setReg(ctx, 2, 3);
        call(rdram, ctx, runtime, (flags & 3) == 3 ? 0x24AD80u : 0x24AE78u, {d});
    }
    setReg64(ctx, 2, dst);
    ctx->pc = reg(ctx, 31);
}
