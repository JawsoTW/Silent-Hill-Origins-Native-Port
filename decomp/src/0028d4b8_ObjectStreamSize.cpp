// 0x28D4B8 ObjectStreamSize(object, short): the stream size of an object: 0x2896C8(object) plus 0x10 for the short
// form; else plus 0xC and, for each 12-byte entry of the array at *object[+0xB0] ({data, count}, 0x24A530 / 0x24A4A8),
// 8 bytes plus 0x288CA8(entry[+4]) and 0x28F338(entry[+8]) for the parts it has (as 0x28D708).
// (The game unrolls the loop by four; the calls come in the same order.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28D4B8, ObjectStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), shortForm = arg(ctx, 1);
    const uint32_t base = call(rdram, ctx, runtime, 0x2896C8u, {object});
    if (shortForm != 0)
        return ret(ctx, base + 0x10u);
    const uint32_t holder = g.ld32(object + 0xB0u);
    const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x24A530u, {g.ld32(holder)}));
    const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(holder)});
    uint32_t total = 0;
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t entry = entries + static_cast<uint32_t>(i) * 12u;
        uint32_t size = 8;
        if (const uint32_t first = g.ld32(entry + 4u); first != 0)
            size = call(rdram, ctx, runtime, 0x288CA8u, {first}) + 8u;
        if (const uint32_t second = g.ld32(entry + 8u); second != 0)
            size += call(rdram, ctx, runtime, 0x28F338u, {second});
        total += size;
    }
    return ret(ctx, base + total + 0xCu);
}
