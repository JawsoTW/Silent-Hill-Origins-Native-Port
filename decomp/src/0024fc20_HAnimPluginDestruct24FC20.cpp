// 0x24FC20 HAnimPluginDestruct24FC20(frame): the HAnim plugin's frame destructor (its data at frame +
// *(0x6B41A0): +0 id, +4 hierarchy). With a hierarchy, every node's frame pointer (16-byte nodes at +0x10,
// count at +4, +0xC each) is cleared, and the hierarchy is destroyed (0x2503D0 HAnimHierarchyDestroy) if this frame
// owns it (+0x14). The hierarchy pointer is cleared and the id set to -1. Returns frame.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x24FC20, HAnimPluginDestruct24FC20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stack(ctx, 0x30);
    std::memcpy(&rdram[stack.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[stack.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, stack.at(0), reg64(ctx, 31));
    const uint64_t frame = reg64(ctx, 4);
    const uint32_t data = reg(ctx, 4) + g.ld32(0x6B41A0u);
    if (const uint32_t hierarchy = g.ld32(data + 4u); hierarchy != 0)
    {
        uint32_t i = 0;
        if (static_cast<int32_t>(g.ld32(hierarchy + 4u)) > 0)
            do
                g.st32(g.ld32(hierarchy + 0x10u) + (i << 4) + 0xCu, 0);
            while (static_cast<int32_t>(++i) < static_cast<int32_t>(g.ld32(hierarchy + 4u)));
        if (sext(g.ld32(hierarchy + 0x14u)) == frame) // its owner (all 64 bits of the argument count)
        {
            setReg64(ctx, 16, frame); // s0 / s1 (the callee saves them)
            setReg64(ctx, 17, sext(data));
            setReg64(ctx, 4, sext(hierarchy));
            setReg64(ctx, 5, sext(i));
            call(rdram, ctx, runtime, 0x2503D0u, {});
        }
        g.st32(data + 4u, 0);
    }
    g.st32(data, 0xFFFFFFFFu);
    std::memcpy(&ctx->r[16], &rdram[stack.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[stack.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, stack.at(0)));
    setReg64(ctx, 2, frame);
    ctx->pc = reg(ctx, 31);
}
