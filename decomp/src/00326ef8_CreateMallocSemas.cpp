// 0x326EF8 CreateMallocSemas (): makes two semaphores with 0x321320 (CreateSema) from two SemaParam blocks in a 0x50-byte stack frame
// (count 1, max 1, names 0x6B2A80 / 0x6B2A90): the ids go to 0x687618 and 0x68761C; returns the second
#include "decomp_d.h"

PS2X_DECOMP(0x326EF8, CreateMallocSemas, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t first = frame.at(0), second = frame.at(0x20);
    g.st32(first + 0x14, 0x6B2A80u);
    g.st32(second + 0x8, 1);
    g.st32(second + 0x14, 0x6B2A90u);
    g.st32(first + 0x4, 1);
    g.st32(first + 0x8, 1);
    g.st32(second + 0x4, 1);
    g.st32(0x687618u, jal(rdram, ctx, runtime, 0x321320u, {first, 0x6B2A90u}));
    g.st32(0x68761Cu, jal(rdram, ctx, runtime, 0x321320u, {second}));
    retVoid(ctx);
}
