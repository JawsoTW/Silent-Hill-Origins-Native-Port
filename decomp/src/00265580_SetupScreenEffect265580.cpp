// 0x265580 SetupScreenEffect265580(object, out): fills object's record (object +8) from the block at 0x7063B0:
// +0x2C and +8 = the half at block +0x764, +4 = 0x287680() (the arguments as they came), +0x24 = 4, +0 = block +0x6F4,
// +0x20 / +0x28 = 0. object +0x10 = 0x6B3D70 (its +4 then cleared), object +0xC = 0x686950, which gets +8 = record
// +0x2C, +0xC / +0 = 0, then its low byte from byte +0x47 of (word 0x6B41A8) + 0x730FC8 + record +0x24 and, with record
// +0x28 clear, bit 8; +0x18 = 0x5C1518, +0x10 = record +0x28, +0x14 = record +0x2C. object +0x14 = 0x7FFF8.
// *out becomes 0x24B670(*out, record +4, word 0x730FC8 + 0x20) when record +4 is set, else word 0x730FC8 + 0x20.
// Then the bytes +0x29 / +0x28 as SetupDrawFlags262748 sets them from the word at *(object +0xC) (the byte at 0x6B3550
// plus bits), +0x28 also getting bit 1 unless record +0 has bit 2 set. Returns 1.
// 0x50-byte frame: ra +0, s3..s0 +0x10..+0x40. Reached only through a pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x265580, SetupScreenEffect265580, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t object = reg64(ctx, 4), out = reg64(ctx, 5);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[4] = {0x40u, 0x30u, 0x20u, 0x10u};
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp, reg64(ctx, 31));
    const uint32_t block = 0x7063B0u, o = static_cast<uint32_t>(object), p = static_cast<uint32_t>(out);
    const uint32_t record = g.ld32(o + 8u);
    setReg(ctx, 16, block);
    setReg64(ctx, 17, object);
    setReg64(ctx, 19, out);
    setReg(ctx, 18, record);
    g.st32(record + 0x2Cu, g.ld16(block + 0x764u));
    g.st32(record + 8u, g.ld16(block + 0x764u));
    call(rdram, ctx, runtime, 0x287680u);
    g.st32(record + 4u, reg(ctx, 2));
    g.st32(record + 0x24u, 4);
    g.st32(record, g.ld32(block + 0x6F4u));
    g.st32(record + 0x20u, 0);
    g.st32(record + 0x28u, 0);
    g.st32(o + 0x10u, 0x6B3D70u);
    g.st32(o + 0xCu, 0x686950u);
    const uint32_t table = 0x730FC8u;
    g.st32(0x686950u + 8u, g.ld32(record + 0x2Cu));
    g.st32(g.ld32(o + 0xCu) + 0xCu, 0);
    g.st32(g.ld32(o + 0xCu), 0);
    const uint32_t entry = g.ld32(0x6B41A8u) + table;
    const uint32_t mat = g.ld32(o + 0xCu);
    const uint32_t low = g.ld8(entry + g.ld8(record + 0x24u) + 0x47u);
    g.st32(mat, (g.ld32(mat) & 0xFFFFFF00u) | low);
    if (g.ld32(record + 0x28u) == 0)
    {
        const uint32_t m = g.ld32(o + 0xCu);
        g.st32(m, g.ld32(m) | 0x100u);
    }
    g.st32(g.ld32(o + 0x10u) + 4u, 0);
    const uint32_t m = g.ld32(o + 0xCu);
    g.st32(m + 0x18u, 0x5C1518u);
    g.st32(m + 0x10u, g.ld32(record + 0x28u));
    g.st32(m + 0x14u, g.ld32(record + 0x2Cu));
    g.st32(o + 0x14u, 0x7FFF8u);
    const uint32_t raster = g.ld32(record + 4u);
    const uint32_t value = g.ld32(table) + 0x20u;
    if (raster != 0)
    {
        setReg(ctx, 4, g.ld32(p));
        setReg(ctx, 5, raster);
        setReg(ctx, 6, value);
        setReg(ctx, 7, mat);
        setReg(ctx, 8, table);
        setReg(ctx, 9, 0x730000u);
        call(rdram, ctx, runtime, 0x24B670u);
    }
    else
        g.st32(p, value);
    const uint32_t keep = (g.ld32(record) & 4u) != 0 ? 2u : 1u;
    const uint32_t flags = g.ld32(g.ld32(o + 0xCu));
    const uint32_t base = g.ld8(0x6B3550u);
    uint32_t mode, bits;
    if ((flags & 1u) != 0)
        mode = 4, bits = base;
    else if ((flags & 0xFFu) == 0 || (flags & 2u) != 0)
        mode = 3, bits = base | 4u;
    else if ((flags & 0x10u) != 0)
        mode = 4, bits = base;
    else if ((flags & 8u) != 0)
        mode = 2, bits = base | 0x10u;
    else
        mode = (flags & 0x20u) != 0 ? 6u : 1u, bits = base | 0x14u;
    g.st8(o + 0x29u, mode);
    g.st8(o + 0x28u, bits);
    if (keep != 2u)
        g.st8(o + 0x28u, g.ld8(o + 0x28u) | 2u);
    for (int i = 0; i < 4; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    ret(ctx, 1);
}
