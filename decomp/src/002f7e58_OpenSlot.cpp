// 0x2F7E58 OpenSlot (desc): i = 0x2F7E20(desc) (a free slot), -1 when negative; builds a request on the stack (a 0x70-byte frame): desc's four
// words at +0, +8, +0xC, +0x10, the 10 bytes of 0x6B0210 at +0x14, +4 = 2, bit 0 of +0 set; memset(0x7235C0, 0, 0x100);
// h = 0x2F8358(request, 0x7235C0, 0x723640) goes to slot i's +4 (the 0x24-byte table at 0x7214C8), -1 when negative;
// else the slot gets +0 = 1, +0x1C = +0x20 = 0, +8 = 0x200, +0xC = 0x10, +0x10 = 0x4000 and i is returned
#include "decomp_d.h"

PS2X_DECOMP(0x2F7E58, OpenSlot, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t desc = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2F7E20u, {desc});
    const uint64_t i = reg64(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(i) < 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t req = frame.at(0);
    const uint32_t w0 = g.ld32(desc), w2 = g.ld32(desc + 8), w3 = g.ld32(desc + 0xC), w1 = g.ld32(desc + 4);
    g.st32(req, w0);
    g.st32(req + 0xC, w2);
    g.st32(req + 8, w1);
    g.st32(req + 0x10, w3);
    g.stu64(req + 0x14, g.ldu64(0x6B0210u));
    g.st16(req + 0x1C, g.ld16(0x6B0218u));
    g.st32(req + 4, 2);
    g.st32(req, g.ld32(req) | 1);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    const uint32_t h = jal(rdram, ctx, runtime, 0x2F8358u, {req, 0x7235C0u, 0x7235C0u + 0x80});
    const uint32_t slot = 0x7214C8u + static_cast<uint32_t>(i) * 0x24u;
    g.st32(slot + 4, h);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st32(slot, 1);
    g.st32(slot + 0x1C, 0);
    g.st32(slot + 0x20, 0);
    g.st32(slot + 8, 0x200);
    g.st32(slot + 0xC, 0x10);
    g.st32(slot + 0x10, 0x4000);
    setReg64(ctx, 2, i);
    retVoid(ctx);
}
