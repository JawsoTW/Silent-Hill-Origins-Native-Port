// 0x2F7090 ReadInto7235C0 (): 0x321360(the word at 0x7214C0), then 0x321B90(0x7235C0, 0x72363F); clears +8 of the buffer when its
// first word is <= 0; returns 0x7235C0
#include "decomp_d.h"

PS2X_DECOMP(0x2F7090, ReadInto7235C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buffer = 0x7235C0u;
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x7214C0u)});
    jal(rdram, ctx, runtime, 0x321B90u, {buffer, buffer + 0x7F});
    if (static_cast<int32_t>(g.ld32(buffer)) <= 0)
        g.st32(buffer + 8, 0);
    ret(ctx, buffer);
}
