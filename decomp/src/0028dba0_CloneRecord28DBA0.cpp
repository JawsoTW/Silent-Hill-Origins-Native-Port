// 0x28DBA0 CloneRecord28DBA0(dst, src): copies the 0x110-byte record (17 quadwords; lq / sq use the 16-byte aligned
// addresses), counts one more user of the shared data at src +0xB0 (its +4), clones the object at +0xB8 with 0x255558
// when there is one, and clears +0xB4; returns dst.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28DBA0, CloneRecord28DBA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    // the game's loop: two quadwords read, then both written, 0x20 bytes a turn; then one last quadword
    auto copyQuads = [&](uint32_t offset, uint32_t count)
    {
        uint64_t q[4];
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t from = (src + offset + i * 16u) & ~15u;
            q[i * 2] = g.ld64(from);
            q[i * 2 + 1] = g.ld64(from + 8u);
        }
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t to = (dst + offset + i * 16u) & ~15u;
            g.st64(to, q[i * 2]);
            g.st64(to + 8u, q[i * 2 + 1]);
        }
    };
    for (uint32_t offset = 0; offset < 0x100u; offset += 0x20u)
        copyQuads(offset, 2);
    copyQuads(0x100u, 1);
    const uint32_t shared = g.ld32(src + 0xB0u);
    g.st32(shared + 4u, g.ld32(shared + 4u) + 1u);
    const uint32_t object = g.ld32(src + 0xB8u);
    if (object != 0)
        g.st32(dst + 0xB8u, call(rdram, ctx, runtime, 0x255558u, {object}));
    g.st32(dst + 0xB4u, 0);
    return ret(ctx, dst);
}
