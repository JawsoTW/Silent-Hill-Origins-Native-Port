// 0x3247A0 SendRequestC (req, id): e = 0x324650(id, req->+0x10 >> 16) when bit 2 of req->+0x10 is set, else 0x324620(id); copies req's +0x14,
// +0x1C into e, +0x20 = 0x8000000C, +0x24/+0x28/+0x2C = req's +0x20/+0x24/+0x28; then 0x324158(0x80000008, e, 0x40, those
// three); when that gives 0, goes on in 0x3282B0(0x800, 0x324760, e) (a tail call); else returns it
#include "decomp_d.h"

PS2X_DECOMP(0x3247A0, SendRequestC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 0), id = arg(ctx, 1);
    const uint32_t flags = g.ld32(req + 0x10);
    const uint32_t e = (flags & 4) ? jal(rdram, ctx, runtime, 0x324650u, {id, flags >> 16})
                                   : jal(rdram, ctx, runtime, 0x324620u, {id, flags});
    const uint32_t a = g.ld32(req + 0x14), b = g.ld32(req + 0x1C);
    g.st32(e + 0x14, a);
    g.st32(e + 0x1C, b);
    g.st32(e + 0x20, 0x8000000Cu);
    g.st32(e + 0x24, g.ld32(req + 0x20));
    g.st32(e + 0x28, g.ld32(req + 0x24));
    g.st32(e + 0x2C, g.ld32(req + 0x28));
    setReg(ctx, 9, g.ld32(req + 0x28));
    const uint32_t x = g.ld32(req + 0x20);
    setReg(ctx, 8, g.ld32(req + 0x24));
    jal(rdram, ctx, runtime, 0x324158u, {0x80000008u, e, 0x40u, x});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 4, 0x800);
    setReg(ctx, 5, 0x324760u);
    setReg(ctx, 6, e);
    tailJump(ctx, 0x3282B0u);
}
