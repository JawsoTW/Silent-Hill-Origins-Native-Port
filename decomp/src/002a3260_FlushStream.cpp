// 0x2A3260 FlushStream (s): writes out what is buffered (+0x10 .. +0x14) with 0x2A2E98(s, start, n) (failure gives -1); then when the
// read buffer has unread data (+4 - +8) seeks back over it with the vtable (+0x50) +0x7C slot (s, n, 1); a failed seek gives -1
// unless the error is 0x1D; 0 otherwise; the 64-bit position +0x40 is reset to -1 unless the result is -1
#include "decomp_d.h"

PS2X_DECOMP(0x2A3260, FlushStream, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    const uint32_t end = g.ld32(s + 0x14), start = g.ld32(s + 0x10);
    uint64_t result = 0;
    if (start < end)
    {
        setReg64(ctx, 4, s64);
        setReg(ctx, 5, start);
        setReg(ctx, 6, end - start);
        jal(rdram, ctx, runtime, 0x2A2E98u);
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
    }
    const uint32_t unread = g.ld32(s + 4) - g.ld32(s + 8);
    if (unread != 0)
    {
        const uint32_t seek = g.ld32(g.ld32(s + 0x50) + 0x7C);
        setReg64(ctx, 4, s64);
        setReg64(ctx, 5, unread); // zero-extended
        setReg(ctx, 6, 1);
        jal(rdram, ctx, runtime, seek);
        if (reg64(ctx, 2) != ~0ull)
            g.st32(s + 8, g.ld32(s + 4));
        else
        {
            const uint32_t err = jal(rdram, ctx, runtime, 0x312268u);
            result = g.ld32(err) == 0x1D ? 0 : ~0ull;
        }
    }
    if (result != ~0ull)
        g.st64(s + 0x40, ~0ull);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
