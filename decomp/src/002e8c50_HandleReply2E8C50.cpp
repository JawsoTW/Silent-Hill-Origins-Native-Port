// 0x2E8C50 HandleReply2E8C50 (msg): handles a reply from the other processor by its type +0x10. 9: keeps +0x24 at gp-0x7394; 10: at gp-0x7398;
// 11-14 and 16: with +0x2C set (every type but 12 also clears the busy word gp-0x73A0) calls the +0x14 handler with (+0x24, +0x28); 15: the same, or with +0x2C clear it turns msg into a type 7
// request and sends it (0x324118(0, msg, 0x30, +0x18, gp-0x7398 word, min(+0x20, 0x8000))). Other types go to the hook
// at gp-0x73A4 (gp-0x739C word, type, +0x24, +0x28, +0x14). Then, for +0x2C set, nothing busy and a queued request
// left (gp-0x7384 below gp-0x7380), the next of the 128 64-byte requests at 0x70C400 is sent (type 7 marks busy) unless
// 0x3216C0(gp-0x6F8C word, it) takes it (answer >= 0); 0x324118's answer goes to gp-0x6F8C. Returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2E8C50, HandleReply2E8C50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t msg = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28), busy = gp - 0x73A0, last = gp - 0x6F8C;
    const uint32_t type = g.ld32(msg + 0x10);
    bool callHandler = false;
    switch (type)
    {
    case 9:
        g.st32(gp - 0x7394, g.ld32(msg + 0x24));
        break;
    case 10:
        g.st32(gp - 0x7398, g.ld32(msg + 0x24));
        break;
    case 11: case 12: case 13: case 14: case 16:
        if (g.ld32(msg + 0x2C) == 0)
        {
            ret(ctx, 1);
            return;
        }
        if (g.ld32(msg + 0x10) != 12)
            g.st32(busy, 0);
        callHandler = true;
        break;
    case 15:
        if (g.ld32(msg + 0x2C) != 0)
        {
            g.st32(busy, 0);
            callHandler = true;
        }
        else
        {
            const int32_t want = static_cast<int32_t>(g.ld32(msg + 0x20));
            const uint32_t stream = g.ld32(gp - 0x7398);
            g.st32(msg + 0x10, 7);
            jal(rdram, ctx, runtime, 0x324118u, {0, msg, 0x30, g.ld32(msg + 0x18), stream,
                                                 static_cast<uint32_t>(want > 0x8000 ? 0x8000 : want)});
        }
        break;
    default:
    {
        const uint32_t hook = g.ld32(gp - 0x73A4);
        if (hook != 0)
            jal(rdram, ctx, runtime, hook, {g.ld32(gp - 0x739C), type, g.ld32(msg + 0x24), g.ld32(msg + 0x28), g.ld32(msg + 0x14)});
        break;
    }
    }
    if (callHandler)
    {
        const uint32_t handler = g.ld32(msg + 0x14);
        if (handler != 0)
            jal(rdram, ctx, runtime, handler, {g.ld32(msg + 0x24), g.ld32(msg + 0x28)});
    }
    if (g.ld32(msg + 0x2C) != 0 && g.ld32(busy) == 0 && g.ld32(gp - 0x7384) < g.ld32(gp - 0x7380))
    {
        const uint32_t next = 0x70C400u + ((g.ld32(gp - 0x7384) & 0x7F) << 6);
        if (g.ld32(next + 0x10) == 7)
            g.st32(busy, 1);
        const uint32_t other = g.ld32(last);
        if (other != 0)
        {
            jal(rdram, ctx, runtime, 0x3216C0u, {other, next});
            if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
            {
                ret(ctx, 1);
                return;
            }
        }
        g.st32(last, jal(rdram, ctx, runtime, 0x324118u, {0, next, 0x30, g.ld32(next + 0x30), g.ld32(next + 0x34), g.ld32(next + 0x38)}));
        g.st32(gp - 0x7384, g.ld32(gp - 0x7384) + 1);
    }
    ret(ctx, 1);
}
