// 0x1A8708 InitCursor_1A8708(create, id): only for id 0xFFFF. With create the global cursor 0x6F81B0 gets its
// vtable 0x69B3F0, +8 and +0x10 cleared and a fresh 8-byte link {vtable 0x69B308, owner} at +0xC (0x2023C0(8, 2));
// otherwise its link gets method 0x14 (vtable at +0, offset +0x10) with 3 and the cursor the vtable 0x69B440.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8708, InitCursor_1A8708, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kCursor = 0x6F81B0u;
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        setReg(ctx, 2, 0xFFFFu);
        retVoid(ctx);
        return;
    }
    if (reg64(ctx, 4) != 0)
    {
        g.st32(kCursor, 0x69B3F0u);
        g.st32(kCursor + 8u, 0);
        g.st32(kCursor + 0x10u, 0);
        setReg(ctx, 3, 0x700000u);
        const uint32_t link = call(rdram, ctx, runtime, 0x2023C0u, {8u, 2});
        g.st32(kCursor + 0xCu, link);
        g.st32(link + 4u, kCursor);
        g.st32(link, 0x69B308u);
        setReg(ctx, 3, 0x69B308u);
        retVoid(ctx);
        return;
    }
    const uint32_t link = g.ld32(kCursor + 0xCu);
    g.st32(kCursor, 0x69B3F0u);
    setReg(ctx, 3, kCursor);
    setReg(ctx, 6, link);
    if (link != 0)
    {
        const uint32_t vt = g.ld32(link);
        const uint32_t off = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x10u))));
        const uint32_t fn = g.ld32(vt + 0x14u);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {link + off, 3});
    }
    g.st32(kCursor, 0x69B440u);
    setReg(ctx, 2, 0x69B440u);
    retVoid(ctx);
}
