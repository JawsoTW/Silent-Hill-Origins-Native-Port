// 0x2026C8 Calloc_2026C8(count, size): when the pool at 0x5C0274 exists and count * size (EE mult, low 32 bits) is
// at most 0x400, tries 0x203108(pool, bytes) first; otherwise (or when that gives 0) 0x314FA0(count, size).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2026C8, Calloc_2026C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t count = arg(ctx, 0), size = arg(ctx, 1);
    const uint32_t pool = ld32(rdram, 0x5C0274u);
    setReg(ctx, 2, 0x5C0000u);
    if (pool != 0)
    {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(size)) * static_cast<int64_t>(static_cast<int32_t>(count));
        const uint32_t bytes = static_cast<uint32_t>(product);
        ctx->lo = sext(bytes);
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        setReg(ctx, 2, bytes < 0x401u ? 1u : 0u);
        if (bytes < 0x401u && call(rdram, ctx, runtime, 0x203108u, {pool, bytes}) != 0)
        {
            retVoid(ctx);
            return;
        }
    }
    call(rdram, ctx, runtime, 0x314FA0u, {count, size});
    retVoid(ctx);
}
