// 0x29CC08 StreambufDoAllocBuf(sb) (libio _IO_doallocbuf): nothing when the buffer base (+0x1C) is set; else,
// unless the stream is unbuffered (flags +0 bit 2), asks the stream's doallocate (vtable +0x50, slot +0x64) and
// keeps its buffer when it does not return EOF. Otherwise uses the one-character short buffer: IoSetb(sb, sb+0x4B,
// sb+0x4C, 0), a tail jump.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29CC08, StreambufDoAllocBuf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x00), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto restore = [&]() {
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0x00)));
    };
    const uint64_t sb64 = reg64(ctx, 4);
    const uint32_t sb = static_cast<uint32_t>(sb64);
    setReg64(ctx, 16, sb64);
    const uint32_t base = g.ld32(sb + 0x1Cu);
    if (base != 0)
    {
        restore();
        setReg64(ctx, 2, sext(base));
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t flags = g.ld32(sb);
    setReg64(ctx, 2, flags & 2u);
    if ((flags & 2u) == 0)
    {
        const uint32_t vtable = g.ld32(sb + 0x50u);
        setReg64(ctx, 3, sext(vtable));
        const uint32_t doallocate = g.ld32(vtable + 0x64u);
        setReg64(ctx, 2, sext(doallocate));
        const uint32_t result = call(rdram, ctx, runtime, doallocate, {sb});
        setReg64(ctx, 3, ~0ull);
        if (result != 0xFFFFFFFFu)
        {
            restore();
            ctx->pc = reg(ctx, 31);
            return;
        }
    }
    // IoSetb(sb, shortbuf, shortbuf + 1, 0) with the frame already popped
    restore();
    setReg(ctx, 29, frame.oldSp);
    setReg64(ctx, 4, sb64);
    setReg64(ctx, 7, 0);
    setReg64(ctx, 5, sext(sb + 0x4Bu));
    setReg64(ctx, 6, sext(sb + 0x4Cu));
    call(rdram, ctx, runtime, 0x29CB80u);
    ctx->pc = reg(ctx, 31);
}
