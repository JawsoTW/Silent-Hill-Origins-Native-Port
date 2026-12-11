// 0x2E4258 FreeVoiceData (v, cb, arg): the data block of v is v->-4 (flag 8 of +0x1C), the word at v + 0x2DA800(type, flags & 7, &tmp)
// (flag 0x10) or v itself; when the type (v->+0) has a pool (+0x48) and there is no callback (or flag 0x20 is clear), the block
// goes back by the type's flags (+0xC): 0x40 0x2E07A8(pool, block), 0x80 0x2E13C0(pool, block), else 0x2DC200(block);
// otherwise cb(block, arg) when given
#include "decomp_d.h"

PS2X_DECOMP(0x2E4258, FreeVoiceData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t v64 = reg64(ctx, 4), cb = reg64(ctx, 5), cbArg = reg64(ctx, 6);
    const uint32_t v = static_cast<uint32_t>(v64);
    Frame frame(ctx, 0x70);
    const uint32_t flags = g.ld32(v + 0x1C);
    const uint32_t type = g.ld32(v);
    uint64_t block = v64;
    uint64_t left = 0; // what v0 holds if nothing is called
    setReg(ctx, 5, (flags & 8) != 0 ? flags : flags & 7); // a1 holds the flags (masked unless flag 8)
    if ((flags & 8) != 0)
    {
        block = sext(g.ld32(v - 4));
        left = flags & 8;
    }
    else if ((flags & 0x10) != 0)
    {
        const uint32_t off = jal(rdram, ctx, runtime, 0x2DA800u, {type, flags & 7, frame.at(0)});
        left = sext(v + off);
        block = sext(g.ld32(v + off));
    }
    const uint32_t pool = g.ld32(type + 0x48);
    if (pool != 0 && (cb == 0 || (g.ld32(v + 0x1C) & 0x20) == 0))
    {
        const uint32_t kind = g.ld32(type + 0xC);
        if ((kind & 0x40) != 0)
        {
            setReg64(ctx, 5, block);
            jal(rdram, ctx, runtime, 0x2E07A8u, {pool});
        }
        else if ((kind & 0x80) != 0)
        {
            setReg64(ctx, 5, block);
            jal(rdram, ctx, runtime, 0x2E13C0u, {pool});
        }
        else
        {
            setReg64(ctx, 4, block);
            jal(rdram, ctx, runtime, 0x2DC200u);
        }
        retVoid(ctx);
        return;
    }
    if (cb != 0)
    {
        setReg64(ctx, 4, block);
        setReg64(ctx, 5, cbArg);
        jal(rdram, ctx, runtime, static_cast<uint32_t>(cb));
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 2, left);
    retVoid(ctx);
}
