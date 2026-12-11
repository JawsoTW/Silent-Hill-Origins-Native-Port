// 0x202FE0 InitHeap_21BD90(mgr, base, size): 0x21BD90(mgr+0x120); mgr {+0 base, +4 base + size, +8 size, +0x11C 0};
// a pool of 2048 12-byte free nodes from 0x21BE38(mgr+0x120, 0x6000) linked at mgr+0xC (each +8 = 0, +0 = next);
// a table of size / 8192 + 1 words (rounded toward 0) from 0x21BDA8(mgr+0x120, n * 4) at mgr+0x10 (count +0x14),
// cleared; the 65 buckets at mgr+0x18 cleared. Returns mgr.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x202FE0, InitHeap_21BD90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t mgr64 = reg64(ctx, 4);
    const uint32_t mgr = static_cast<uint32_t>(mgr64), base = arg(ctx, 1);
    const uint64_t size64 = reg64(ctx, 6);
    const uint32_t size = static_cast<uint32_t>(size64);
    const uint32_t sub = mgr + 0x120u;
    setReg(ctx, 4, sub);
    call(rdram, ctx, runtime, 0x21BD90u);
    g.st32(mgr, base);
    g.st32(mgr + 8u, size);
    g.st32(mgr + 0x11Cu, 0);
    g.st32(mgr + 4u, base + size);
    setReg(ctx, 4, sub);
    setReg(ctx, 5, 0x6000);
    call(rdram, ctx, runtime, 0x21BE38u);
    g.st32(mgr + 0xCu, 0);
    uint32_t node = reg(ctx, 2);
    for (int k = 0; k < 0x800; ++k, node += 0xCu)
    {
        g.st32(node + 8u, 0);
        g.st32(node, g.ld32(mgr + 0xCu));
        g.st32(mgr + 0xCu, node);
    }
    const uint32_t rounded = static_cast<int64_t>(size64) > -1 ? size : size + 0x1FFFu;
    const uint32_t n = static_cast<uint32_t>(static_cast<int32_t>(rounded) >> 13) + 1u;
    g.st32(mgr + 0x14u, n);
    setReg(ctx, 4, sub);
    setReg(ctx, 5, n << 2);
    call(rdram, ctx, runtime, 0x21BDA8u);
    g.st32(mgr + 0x10u, reg(ctx, 2));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(mgr + 0x14u)); ++i)
        g.st32(g.ld32(mgr + 0x10u) + (static_cast<uint32_t>(i) << 2), 0);
    for (int k = 0x40; k >= 0; --k)
        g.st32(mgr + 0x18u + static_cast<uint32_t>(k) * 4u, 0);
    setReg64(ctx, 2, mgr64);
    retVoid(ctx);
}
