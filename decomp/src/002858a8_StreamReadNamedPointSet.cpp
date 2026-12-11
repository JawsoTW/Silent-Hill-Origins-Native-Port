// 0x2858A8 StreamReadNamedPointSet(stream): reads a 0x28-byte header (0x24D518; anything short gives 0): a
// 0x20-byte name, a count (+0x20) and a value (+0x24); reads count 12-byte entries into a temporary buffer
// (RwEngineInstance malloc, hint 0x10102; on failure reports RwError 0x80000013 through 0x24A120 / 0x24A068 and gives
// 0) with 0x249EA8 (0 on failure, the buffer not freed), builds the set from them with 0x285DF8(count, value,
// entries), copies the name into its +0x18 (strncpy, 0x20), sets its type byte (+0) to 0xC and frees the buffer;
// returns the set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2858A8, StreamReadNamedPointSet, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: the header is at its +0, the error at +0x30
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t stream = arg(ctx, 0);
    const uint32_t header = stackFrame.at(0);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, header, 0x28u}) != 0x28u)
        return ret(ctx, 0);
    const uint32_t count = g.ld32(header + 0x20u);
    const uint32_t bytes = count * 12u;
    const uint32_t entries = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {bytes, 0x10102u});
    if (entries == 0)
    {
        const uint32_t error = stackFrame.at(0x30);
        g.st32(error, 0x102);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    if (call(rdram, ctx, runtime, 0x249EA8u, {stream, entries, bytes}) == 0)
        return ret(ctx, 0);
    const uint32_t set = call(rdram, ctx, runtime, 0x285DF8u, {count, g.ld32(header + 0x24u), entries});
    call(rdram, ctx, runtime, g.ld32(kEngine + 0xD0u), {set + 0x18u, header, 0x20u});
    g.st8(set, 0xC);
    call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {entries});
    return ret(ctx, set);
}
