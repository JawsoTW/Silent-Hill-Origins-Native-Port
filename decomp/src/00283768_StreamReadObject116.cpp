// 0x283768 StreamReadObject116(stream, owner): reads object 0x116's struct chunk (0x249C28, type 1; a version outside
// 0x35000-0x37002 raises error {0x116, 0x24A120(0x80000004)} through 0x24A068 and gives 0): a word that must be 4,
// then a 0x48-byte record from the free list at *0x67E6F8 (RwEngineInstance +0x118, hint 0x30116; cleared) whose
// +0 / +4 / +0x10 come from the bytes of the next word. One malloc (+0x108) of +0 * 64 + +4 + 15 bytes (kept at
// +0x44) holds, 16-aligned, +0 * 64 bytes (+0xC) and then +4 bytes (+8); both are read (0x24D518, +8 first), then
// 16 bytes into +0x1C (0x249EF8) and the rest by 0x283A78; the record goes to the owner (0x282DE8). Returns the
// stream, or 0 when a read fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x283768, StreamReadObject116, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the game's stack frame: error at +0, chunk info +0x10 / +0x14, words +0x18 / +0x1C
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t stream = arg(ctx, 0), owner = arg(ctx, 1);
    const uint32_t error = stackFrame.at(0), sizeAt = stackFrame.at(0x10), versionAt = stackFrame.at(0x14);
    const uint32_t checkAt = stackFrame.at(0x18), shapeAt = stackFrame.at(0x1C);
    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 1, sizeAt, versionAt}) == 0)
        return ret(ctx, 0);
    if (g.ld32(versionAt) - 0x35000u >= 0x2003u)
    {
        g.st32(error, 0x116u);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, checkAt, 4}) == 0 || g.ld32(checkAt) != 4)
        return ret(ctx, 0);
    const uint32_t record = call(rdram, ctx, runtime, g.ld32(kEngine + 0x118u), {g.ld32(0x67E6F8u), 0x30116u});
    call(rdram, ctx, runtime, 0x3124F4u, {record, 0, 0x48u});
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, shapeAt, 4}) == 0)
        return ret(ctx, 0);
    const uint32_t rows = g.ld8(shapeAt), tail = g.ld8(shapeAt + 1u);
    g.st32(record, rows);
    g.st32(record + 4u, tail);
    g.st32(record + 0x10u, g.ld8(shapeAt + 2u));
    const uint32_t bytes = (rows << 6) + tail;
    g.st32(sizeAt, bytes);
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {bytes + 0xFu, 0x30116u});
    const uint32_t aligned = (block + 0xFu) & 0xFFFFFFF0u;
    const uint32_t second = aligned + (g.ld32(record) << 6);
    g.st32(record + 0x44u, block);
    g.st32(record + 8u, second);
    g.st32(record + 0xCu, aligned);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, second, tail}) != tail)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, g.ld32(record + 0xCu), rows << 6}) != (rows << 6))
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, record + 0x1Cu, 0x10u}) != stream)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x283A78u, {stream, record}) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x282DE8u, {owner, record});
    return ret(ctx, stream);
}
