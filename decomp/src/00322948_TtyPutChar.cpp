// 0x322948 TtyPutChar (c): adds c to the line buffer at 0x729EC0 (length at 0x68754C); when it holds 0x7E already it is sent first (ends
// with a 0 at +0x7F, 0x3285B0(buffer)); a newline ends the line (0 after it, length 0) and sends it as a tail call;
// otherwise returns the address the character went to
#include "decomp_d.h"

PS2X_DECOMP(0x322948, TtyPutChar, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buf = 0x729EC0u, lenAt = 0x68754Cu;
    const uint64_t c = reg64(ctx, 4);
    uint32_t len = g.ld32(lenAt);
    if (!(static_cast<int32_t>(len) < 0x7E))
    {
        g.st32(lenAt, 0);
        g.st8(buf + 0x7F, 0);
        jal(rdram, ctx, runtime, 0x3285B0u, {buf});
        len = g.ld32(lenAt);
    }
    if (c == 10)
    {
        g.st32(lenAt, 0);
        g.st8(len + buf, static_cast<uint8_t>(c));
        g.st8(len + buf + 1, 0);
        setReg(ctx, 4, buf);
        tailJump(ctx, 0x3285B0u);
        return;
    }
    g.st32(lenAt, len + 1);
    g.st8(len + buf, static_cast<uint8_t>(c));
    ret(ctx, len + buf);
}
