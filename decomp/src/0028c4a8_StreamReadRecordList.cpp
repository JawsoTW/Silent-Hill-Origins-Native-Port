// 0x28C4A8 StreamReadRecordList(stream): reads an 8-byte header (0x24D518; anything short gives 0) whose second
// word is the count, makes a 0xC-byte list {array, 1, 0} (RwEngineInstance malloc, hint 0x30190; not checked) with
// an array of 0xC-byte records (0x24A160(0xC, 0x301A4), grown to count by 0x24A378 when count is set; data from
// 0x24A4A8). Each record gets a 4-byte flags word (a short read gives 0); with flag 4 its +0 is read (0x249EF8, 4
// bytes), then chunk 0x1A1 (0x249C28; missing gives 0) holds an object made by 0x288A28 / 0x288C40 and read by
// 0x289130 (+4), and chunk 0x1A2 one made by 0x28EF68 and read by 0x28F370 (+8); without it +4 and +8 are cleared.
// Last the list's +8 is set from 0x28BD70(list). Returns the list.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28C4A8, StreamReadRecordList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: header at +0, flags at +0x10, chunk info at +0x14 / +0x18
    constexpr uint32_t kMalloc = 0x7310D0u; // RwEngineInstance +0x108
    const uint32_t stream = arg(ctx, 0);
    const uint32_t header = stackFrame.at(0), flagsAt = stackFrame.at(0x10);
    const uint32_t chunkLength = stackFrame.at(0x14), chunkVersion = stackFrame.at(0x18);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, header, 8}) != 8)
        return ret(ctx, 0);
    const uint32_t count = g.ld32(header + 4u);
    setReg(ctx, 3, 0x730000u);
    const uint32_t list = call(rdram, ctx, runtime, g.ld32(kMalloc), {0xCu, 0x30190u});
    g.st32(list + 4u, 1);
    const uint32_t array = call(rdram, ctx, runtime, 0x24A160u, {0xCu, 0x301A4u});
    g.st32(list + 8u, 0);
    g.st32(list, array);
    if (count != 0)
        call(rdram, ctx, runtime, 0x24A378u, {array, count, 0x301A4u});
    uint32_t record = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(list)});
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(header + 4u)); ++i, record += 0xCu)
    {
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, flagsAt, 4}) != 4)
            return ret(ctx, 0);
        if ((g.ld32(flagsAt) & 4u) == 0)
        {
            g.st32(record + 4u, 0);
            g.st32(record + 8u, 0);
            continue;
        }
        call(rdram, ctx, runtime, 0x249EF8u, {stream, record, 4});
        if (call(rdram, ctx, runtime, 0x249C28u, {stream, 0x1A1u, chunkLength, chunkVersion}) == 0)
            return ret(ctx, 0);
        const uint32_t first = call(rdram, ctx, runtime, 0x288A28u);
        g.st32(record + 4u, first);
        call(rdram, ctx, runtime, 0x288C40u, {first});
        call(rdram, ctx, runtime, 0x289130u, {g.ld32(record + 4u), stream});
        if (call(rdram, ctx, runtime, 0x249C28u, {stream, 0x1A2u, chunkLength, chunkVersion}) == 0)
            return ret(ctx, 0);
        const uint32_t second = call(rdram, ctx, runtime, 0x28EF68u);
        g.st32(record + 8u, second);
        call(rdram, ctx, runtime, 0x28F370u, {second, stream});
    }
    g.st32(list + 8u, call(rdram, ctx, runtime, 0x28BD70u, {list}));
    return ret(ctx, list);
}
