// 0x28D0D0 ReleaseSoundBank28D0D0(bank): drops one reference (+4). At zero it walks the 12-byte entries of the
// bank's list (+0; 0x24A530 count, 0x24A4A8 the array): each entry with a +4 object gets 0x288A98(object) and
// 0x28F030(+8); then 0x24A4C8(list), 0x256C20(+8) when set (and +8 cleared) and RwFree(bank). Returns 1 when the
// bank went, 0 while references remain. (The game unrolls the entry walk four times; it is one loop here.)
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x28D0D0, ReleaseSoundBank28D0D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bank = arg(ctx, 0);
    Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t refs = g.ld32(bank + 4u) - 1u;
    g.st32(bank + 4u, refs);
    if (refs != 0)
        return ret(ctx, 0);
    const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x24A530u, {g.ld32(bank)}));
    const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(bank)});
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t entry = entries + 12u * static_cast<uint32_t>(i);
        const uint32_t object = g.ld32(entry + 4u);
        if (object == 0)
            continue;
        call(rdram, ctx, runtime, 0x288A98u, {object});
        call(rdram, ctx, runtime, 0x28F030u, {g.ld32(entry + 8u)});
    }
    call(rdram, ctx, runtime, 0x24A4C8u, {g.ld32(bank)});
    if (g.ld32(bank + 8u) != 0)
    {
        call(rdram, ctx, runtime, 0x256C20u, {g.ld32(bank + 8u)});
        g.st32(bank + 8u, 0);
    }
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {bank});
    return ret(ctx, 1);
}
