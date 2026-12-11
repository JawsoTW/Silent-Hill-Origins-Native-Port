// 0x324E10 CreateSemas75E8 (): once (while the id at 0x6875E8 is -1) makes two semaphores with 0x321320 (CreateSema) from one SemaParam
// block in a 0x40-byte stack frame (count 1, max 1, name 0x6B2790 then 0x6B27A0): ids at 0x6875E8 and 0x6875EC
#include "decomp_d.h"

PS2X_DECOMP(0x324E10, CreateSemas75E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = g.ld32(0x6875E8u);
    if (id != 0xFFFFFFFFu)
    {
        ret(ctx, id);
        return;
    }
    const Frame frame(ctx, 0x40);
    g.st32(frame.at(4), 1);
    g.st32(frame.at(0x14), 0x6B2790u);
    g.st32(frame.at(8), 1);
    g.st32(0x6875E8u, jal(rdram, ctx, runtime, 0x321320u, {frame.at(0)}));
    g.st32(frame.at(0x14), 0x6B27A0u);
    g.st32(0x6875ECu, jal(rdram, ctx, runtime, 0x321320u, {frame.at(0)}));
    retVoid(ctx);
}
