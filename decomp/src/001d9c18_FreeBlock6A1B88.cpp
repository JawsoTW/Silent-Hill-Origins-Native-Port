// 0x1D9C18 FreeBlock6A1B88(obj, arg): obj+0x3C = 0x6A1B88; takes obj's size (+0x24) off the counter at +0xC of its
// owner (+0x38) and off the word at 0x5C0160; walks the ring list whose head is the word at 0x6F8CB0 (next at +0,
// iterator kept on the stack: 0x50-byte frame, return address at +0x20, s1 at +0x30, s0 at +0x40) and sets +8 = 3 on
// every entry whose +0xC is obj; then 0x202350(obj+0x40) when that word is set, and 0x201658(obj, arg).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9C18, FreeBlock6A1B88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), arg = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x50);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    setReg64(ctx, 17, arg);
    g.st32(obj + 0x3Cu, 0x6A1B88u);
    const uint32_t owner = g.ld32(obj + 0x38u);
    const uint32_t size = g.ld32(obj + 0x24u);
    g.st32(owner + 0xCu, g.ld32(owner + 0xCu) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 6, size);
    setReg(ctx, 7, 0x5C0000u);
    setReg(ctx, 8, 0x700000u);
    uint32_t head = g.ld32(0x6F8CB0u);
    uint32_t it = g.ld32(head);
    g.st32(f.at(0x10), head);
    g.st32(f.at(0), it);
    if (it != head)
    {
        setReg(ctx, 6, 0x700000u);
        setReg(ctx, 5, 3);
        do
        {
            if (static_cast<int64_t>(static_cast<int32_t>(g.ld32(it + 0xCu))) == static_cast<int64_t>(obj64))
                g.st32(it + 8u, 3);
            head = g.ld32(0x6F8CB0u);
            it = g.ld32(it);
            g.st32(f.at(0x10), head);
            g.st32(f.at(0), it);
        } while (it != head);
    }
    const uint32_t extra = g.ld32(obj + 0x40u);
    if (extra != 0)
        call(rdram, ctx, runtime, 0x202350u, {extra});
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, arg);
    call(rdram, ctx, runtime, 0x201658u);
    std::memcpy(&ctx->r[16], s, 32);
    retVoid(ctx);
}
