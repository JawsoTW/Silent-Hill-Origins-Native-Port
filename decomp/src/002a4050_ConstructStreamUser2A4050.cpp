// 0x2A4050 ConstructStreamUser2A4050 (self, complete, arg): constructor: when complete, the virtual base at self+0x68 is built first (self+0 points at
// it; its vtable 0x6ADA40, kind 4, 0x11/0x20/6 header, fields cleared); the slot goes to 0x6AD868 (stack this-adjust record)
// and +4 is cleared, then to 0x6AE1D8 (a stack record when not complete); the member at +8 is built by 0x2A3958(self+8, arg) and
// the base's header is reset with +0 = self+8 (kind 0, or 4 if that is null). Returns self (the compiler's exception
// cleanup after the member, 0x1F8FC8, is not reached normally and is left out)
#include "decomp_d.h"

PS2X_DECOMP(0x2A4050, ConstructStreamUser2A4050, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t self = arg(ctx, 0);
    const uint64_t complete = reg64(ctx, 5), argument = reg64(ctx, 6);
    const uint32_t sp = frame.at(0);
    const uint32_t tblA = 0x6AE1D8u, tblB = 0x6AD868u;
    if (complete != 0)
    {
        const uint32_t vb = self + 0x68;
        g.st32(self, vb);
        g.st8(vb + 0x1A, 4);
        g.st8(vb + 0x1B, 0);
        g.st32(vb + 0x28, 0x6ADA40u);
        g.st16(vb + 0x18, 0x20);
        g.st64(vb + 0x10, 0x11);
        g.st32(vb + 0x1C, 6);
        g.st32(vb + 0x20, 0);
        g.st32(self + 0x68, 0);
        g.st32(vb + 4, 0);
        g.st32(vb + 8, 0);
    }
    const uint32_t base = g.ld32(self);
    g.st32(base + 0x28, tblB);
    const uint32_t adjB = g.ld16(tblB + 8) + (self - (base - 8));
    const uint64_t b1 = g.ld64(tblB + 8), b0 = g.ld64(tblB);
    g.st64(sp + 8, b1);
    g.st64(sp, b0);
    g.st16(sp + 8, adjB);
    g.st32(self + 4, 0);
    g.st32(base + 0x28, tblA);
    uint64_t a2 = b0;
    if (complete == 0)
    {
        const uint64_t r0 = g.ld64(tblA), r1 = g.ld64(tblA + 8);
        const uint32_t adj = g.ld16(tblA + 8) + (self - (base - 0x68));
        g.st64(sp + 0x10, r0);
        g.st64(sp + 0x18, r1);
        g.st32(base + 0x28, sp + 0x10);
        g.st16(sp + 0x18, adj);
        a2 = r0;
    }
    const uint32_t member = self + 8;
    setReg64(ctx, 6, a2);
    setReg(ctx, 7, base);
    setReg64(ctx, 8, complete);
    setReg64(ctx, 9, argument);
    setReg64(ctx, 5, argument);
    jal(rdram, ctx, runtime, 0x2A3958u, {member});
    const uint32_t vb = g.ld32(self);
    g.st8(vb + 0x1A, member == 0 ? 4 : 0);
    g.st32(vb, member);
    g.st16(vb + 0x18, 0x20);
    g.st64(vb + 0x10, 0x11);
    g.st32(vb + 0x1C, 6);
    g.st32(vb + 0x20, 0);
    g.st8(vb + 0x1B, 0);
    g.st32(vb + 4, 0);
    g.st32(vb + 8, 0);
    ret(ctx, self);
}
