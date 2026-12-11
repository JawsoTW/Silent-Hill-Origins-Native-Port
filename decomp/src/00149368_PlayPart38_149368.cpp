// 0x149368 PlayPart38_149368(obj): Call1FECD8IfNot701A70_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000),
// then obj->+0x180 = 1; returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x149368, PlayPart38_149368, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    g.st32(obj + 0x180, 1);
    ret(ctx, 1);
}
