// 0x1F9478 FirstWordOfHandlerBlock(): the word at HandlerResultPlus8() (0x1F8510).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9478, FirstWordOfHandlerBlock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t block = call(rdram, ctx, runtime, 0x1F8510u);
    ret(ctx, ld32(rdram, block));
}
