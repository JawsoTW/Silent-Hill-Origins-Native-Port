// 0x2A4240 DestroyStreamUser2A4240 (self, flags): destructor: the vtable slot goes to 0x6AE1D8 (and a stack this-adjust record unless flags is 0..),
// the member at +8 is destroyed (0x2A39E8(self+8, 2)), then the slot goes to 0x6AD868 (stack record); with flags bit 1
// the virtual base is torn down too (slot 0x6ADA40, 0x202350(its +0x20) when set); with bit 0 self is freed (0x2022E0).
// Returns 0 or the free call's result
#include "decomp_d.h"

PS2X_DECOMP(0x2A4240, DestroyStreamUser2A4240, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t self = arg(ctx, 0);
    const uint32_t flags = arg(ctx, 1);
    const uint32_t sp = frame.at(0);
    const uint32_t tblA = 0x6AE1D8u, tblB = 0x6AD868u;
    {
        const uint32_t base = g.ld32(self);
        g.st32(base + 0x28, tblA);
        if (flags == 0)
        {
            const uint64_t r0 = g.ld64(tblA), r1 = g.ld64(tblA + 8);
            const uint32_t adj = g.ld16(tblA + 8) + (self - (base - 0x68));
            g.st64(sp + 0x10, r0);
            g.st64(sp + 0x18, r1);
            g.st32(base + 0x28, sp + 0x10);
            g.st16(sp + 0x18, adj);
            setReg64(ctx, 6, r0);
        }
        setReg(ctx, 7, base);
        jal(rdram, ctx, runtime, 0x2A39E8u, {self + 8, 2});
    }
    const uint32_t base = g.ld32(self);
    g.st32(base + 0x28, tblB);
    const uint32_t adj = g.ld16(tblB + 8) + (self - (base - 8));
    const uint64_t r1 = g.ld64(tblB + 8), r0 = g.ld64(tblB);
    g.st64(sp + 8, r1);
    g.st64(sp, r0);
    g.st16(sp + 8, adj);
    g.st32(base + 0x28, sp);
    setReg64(ctx, 5, r0);
    setReg64(ctx, 6, r1);
    setReg(ctx, 7, 0x6B0000);
    setReg(ctx, 8, flags & 2);
    setReg(ctx, 9, base);
    if (flags & 2)
    {
        const uint32_t member = g.ld32(base + 0x20);
        g.st32(base + 0x28, 0x6ADA40u);
        if (member != 0)
        {
            setReg(ctx, 2, 0x6ADA40);
            jal(rdram, ctx, runtime, 0x202350u, {member});
        }
    }
    if (flags & 1)
    {
        jal(rdram, ctx, runtime, 0x2022E0u, {self});
        retVoid(ctx);
        return;
    }
    ret(ctx, 0);
}
