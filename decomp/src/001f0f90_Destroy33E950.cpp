// 0x1F0F90 Destroy33E950(obj, flags): frees obj's parts: 0x247148(+0xC, 0), 0x228388(+0xC), 0x25E898(+0x6C, +0x70),
// 0x25E488(+0x6C, +0x74), 0x22B5A8(+0x74, 0), 0x22B5A8(+0x70, 0), 0x25C730(+0x6C), 0x226348(+0x78), 0x225210(+0x74),
// 0x2577D0(+0x70); takes obj out of the list whose head is the word at 0x33E950 (next at +4; the others are pushed
// back on in reverse order); then frees obj itself (0x2022E0) when flags bit 0 is set. 0x30-byte frame: return
// address at +0, s1 at +0x10, s0 at +0x20.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F0F90, Destroy33E950, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame f(ctx, 0x30);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0x20), s[0]);
    g.st64(f.at(0x28), s[1]);
    g.st64(f.at(0x10), s[2]);
    g.st64(f.at(0x18), s[3]);
    g.st64(f.at(0), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    setReg64(ctx, 17, flags);
    const auto part = [&](uint32_t off) { return g.ld32(obj + off); };
    call(rdram, ctx, runtime, 0x247148u, {part(0xCu), 0u});
    call(rdram, ctx, runtime, 0x228388u, {part(0xCu)});
    call(rdram, ctx, runtime, 0x25E898u, {part(0x6Cu), part(0x70u)});
    call(rdram, ctx, runtime, 0x25E488u, {part(0x6Cu), part(0x74u)});
    call(rdram, ctx, runtime, 0x22B5A8u, {part(0x74u), 0u});
    call(rdram, ctx, runtime, 0x22B5A8u, {part(0x70u), 0u});
    call(rdram, ctx, runtime, 0x25C730u, {part(0x6Cu)});
    call(rdram, ctx, runtime, 0x226348u, {part(0x78u)});
    call(rdram, ctx, runtime, 0x225210u, {part(0x74u)});
    call(rdram, ctx, runtime, 0x2577D0u, {part(0x70u)});
    setReg(ctx, 2, 0x340000u);
    uint32_t node = g.ld32(0x33E950u);
    g.st32(0x33E950u, 0);
    setReg(ctx, 4, node);
    if (node != 0)
    {
        setReg(ctx, 5, 0x340000u);
        do
        {
            const uint32_t next = g.ld32(node + 4u);
            if (sext(node) != obj64)
            {
                const uint32_t head = g.ld32(0x33E950u);
                setReg(ctx, 2, head);
                g.st32(node + 4u, head);
                g.st32(0x33E950u, node);
            }
            setReg(ctx, 3, node);
            setReg(ctx, 4, next);
            node = next;
        } while (node != 0);
        setReg(ctx, 3, 0);
    }
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1u));
    if ((flags & 1u) != 0)
    {
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, 0x2022E0u);
    }
    std::memcpy(&ctx->r[16], s, 32);
    retVoid(ctx);
}
