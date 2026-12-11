// 0x2416A0 UploadMipLevel(level, source): with a 0x4000-byte work image on the stack (0x22D1C0(&work, source)
// prepares it; 0 = return 0): 0x22BEF0(&work, source) with scale 1.0, 0x22CB00(&table, 1 << level->shift (+0x14),
// &work) into the table at sp+0x4010, 0x22CDD0(level->pixels (+4), width (+0x18), shift, 1, &work, source),
// flushes the pixels' cache lines (0x321B90(pixels, pixels + width * height (+0x10) + 0x7F)), applies the table
// (0x241448(level, &table)) and frees the work image (0x22D348). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2416A0, UploadMipLevel2416A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x4470); // the game's stack frame: callees see the same stack addresses
    const uint32_t level = arg(ctx, 0), source = arg(ctx, 1);
    const uint32_t work = stackFrame.at(0), table = stackFrame.at(0x4010);
    const uint32_t colours = 1u << (g.ld32(level + 0x14u) & 31u);
    if (call(rdram, ctx, runtime, 0x22D1C0u, {work}) == 0)
        return ret(ctx, 0);
    ctx->f[12] = 1.0f;
    call(rdram, ctx, runtime, 0x22BEF0u, {work, source});
    call(rdram, ctx, runtime, 0x22CB00u, {table, colours, work});
    const uint32_t pixels = g.ld32(level + 4u);
    call(rdram, ctx, runtime, 0x22CDD0u,
         {pixels, g.ld32(level + 0x18u), g.ld32(level + 0x14u), 1, work, source});
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(g.ld32(level + 0x18u))) *
                            static_cast<int32_t>(g.ld32(level + 0x10u));
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    call(rdram, ctx, runtime, 0x321B90u, {pixels, static_cast<uint32_t>(product) + pixels + 0x7Fu});
    call(rdram, ctx, runtime, 0x241448u, {level, table});
    call(rdram, ctx, runtime, 0x22D348u, {work});
    return ret(ctx, 1);
}
