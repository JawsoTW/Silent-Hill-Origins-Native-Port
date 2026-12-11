// 0x2C49B0 LayOutWorkBuffers (pool, out, _, cfg): sizes and allocates out's work buffers from cfg (+0x30 count, +0x34, +0x38): counts +0x14 /
// +0x28 = count + 1, +8 / +0x20 = count * 2; buffers +0xC (0x2D5608: 20 bytes each), +0x24 (0x2D5678: 32, aligned 16),
// +0 (8 each), +0x18 (64, aligned 16), all with tag 0x30900; then carves pool's space (from [pool+8], 16-byte steps): +0x2C
// 0x120 * [+0x34] bytes, +0x38 32 * ([+0x34] + 8) (+0x40 the count * 2), +0x44 0x4C * [+0x38], +0x58 0x60 * [+0x38]
// (+0x4C / +0x60 the count, +0x7C = 1), moves [pool+8] past them and calls 0x2D56E0 (the new end)
#include "decomp_d.h"

PS2X_DECOMP(0x2C49B0, LayOutWorkBuffers, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), out = arg(ctx, 1), cfg = arg(ctx, 3);
    const uint32_t kTag = 0x30900;
    const auto align = [](uint32_t v) { return (v + 15) & 0xFFFFFFF0u; };
    const uint32_t entries = g.ld32(cfg + 0x30) + 1;
    g.st32(out + 0x14, entries);
    g.st32(out + 0x28, entries);
    g.st32(out + 8, g.ld32(cfg + 0x30) << 1);
    g.st32(out + 0x20, g.ld32(cfg + 0x30) << 1);
    g.st32(out + 0xC, jal(rdram, ctx, runtime, 0x2D5608u, {entries * 0x14, kTag}));
    g.st32(out + 0x24, jal(rdram, ctx, runtime, 0x2D5678u, {g.ld32(out + 0x28) << 5, 0x10, kTag}));
    g.st32(out, jal(rdram, ctx, runtime, 0x2D5608u, {g.ld32(out + 8) << 3, kTag}));
    const uint32_t big = jal(rdram, ctx, runtime, 0x2D5678u, {g.ld32(out + 0x20) << 6, 0x10, kTag});
    const uint32_t n34 = g.ld32(cfg + 0x34);
    g.st32(out + 0x34, n34);
    const uint32_t at2C = align(g.ld32(pool + 8));
    g.st32(out + 0x2C, at2C);
    const uint32_t rows = g.ld32(cfg + 0x34) + 8;
    g.st32(out + 0x40, rows << 1);
    const uint32_t at38 = align(align(n34 * 0x120 + at2C));
    g.st32(out + 0x18, big);
    const uint32_t n38 = g.ld32(cfg + 0x38);
    g.st32(out + 0x38, at38);
    g.st32(out + 0x4C, n38);
    const uint32_t at44 = align(align(at38 + (rows << 5)));
    g.st32(out + 0x44, at44);
    const uint32_t n38b = g.ld32(cfg + 0x38);
    const uint32_t at58 = align(align(n38 * 0x4C + at44));
    g.st32(out + 0x60, n38b);
    g.st32(out + 0x7C, 1);
    g.st32(out + 0x58, at58);
    const uint32_t end = n38b * 0x60 + at58;
    g.st32(pool + 8, end);
    jal(rdram, ctx, runtime, 0x2D56E0u, {end});
    retVoid(ctx);
}
