// 0x324908 SendRequest9 (req, id): e = 0x324620(id) (the slot); e->+0x1C = req->+0x1C, +0x14 = req->+0x14, +0x20 = 0x80000009; with
// r = 0x324878(req->+0x20, id), +0x24 = r and +0x28 = r->+8 (both 0 without r); then 0x324158(0x80000008, e, 0x40, 0,
// t0 = 0, t1 = 0); when that gives 0, goes on in 0x3282B0(0x800, 0x3248C8, e) (a tail call); else returns it
#include "decomp_d.h"

PS2X_DECOMP(0x324908, SendRequest9, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 0), id = arg(ctx, 1);
    const uint32_t e = jal(rdram, ctx, runtime, 0x324620u, {id});
    const uint32_t a = g.ld32(req + 0x1C), b = g.ld32(req + 0x14);
    g.st32(e + 0x1C, a);
    g.st32(e + 0x14, b);
    g.st32(e + 0x20, 0x80000009u);
    const uint32_t r = jal(rdram, ctx, runtime, 0x324878u, {g.ld32(req + 0x20), id});
    if (r != 0)
    {
        g.st32(e + 0x24, r);
        g.st32(e + 0x28, g.ld32(r + 8));
    }
    else
    {
        g.st32(e + 0x24, 0);
        g.st32(e + 0x28, 0);
    }
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    jal(rdram, ctx, runtime, 0x324158u, {0x80000008u, e, 0x40u, 0u});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 4, 0x800);
    setReg(ctx, 5, 0x3248C8u);
    setReg(ctx, 6, e);
    tailJump(ctx, 0x3282B0u);
}
