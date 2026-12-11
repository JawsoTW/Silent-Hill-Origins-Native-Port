// 0x288D50 ResetCurrentChannel(): for the current record (the pointer at 0x7068D8): 0x288A98(record->word_14),
// clears word_14, 0x24A268(record->word_0), then word_18 = record itself, word_C = 1, word_8 = 0. Returns the
// pointer at 0x7068D8 (read again).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x288D50, ResetCurrentChannel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t current = 0x7063B0u + 0x528u;
    const uint32_t record = g.ld32(current);
    call(rdram, ctx, runtime, 0x288A98u, {g.ld32(record + 0x14u)});
    const uint32_t first = g.ld32(record);
    g.st32(record + 0x14u, 0);
    call(rdram, ctx, runtime, 0x24A268u, {first});
    g.st32(record + 0x18u, record);
    g.st32(record + 0xCu, 1);
    const uint32_t result = g.ld32(current);
    g.st32(record + 8u, 0);
    ret(ctx, result);
}
