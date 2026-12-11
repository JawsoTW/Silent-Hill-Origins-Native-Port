// 0x1AFEC0 LoadScript_1AFEC0(owner, name): opens name with 0x1F3040(name, key, 0x69BF60, 0) (key = 0x80 cleared
// bytes) and reads it whole (0x2053E8(file, &size, 1)), ending the text with a 0 byte; a parser at 0x1977A8(p, text,
// 0, 1) then gives, until 0x1972E8(p) says it is done, one entry per 0x1979A8(p, 0x69BF68) match: a 0x280-byte object
// (0x2023C0) set up by 0x1C3A80(obj, p, owner, 0) and passed to 0x1AFFE0(owner, p, it). A failed match stops with
// 0. The parser is closed with 0x1977E0(p, 2). Returns the last entry (0 when nothing was read).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AFEC0, LoadScript_1AFEC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), name = arg(ctx, 1);
    Frame f(ctx, 0xED0);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0xEC0u), q[0]); // the prologue's saves, which the callees see next to the size
        g.st64(f.at(0xEC8u), q[1]);
        g.st64(f.at(0xEB0u), q[2]);
        g.st64(f.at(0xEB8u), q[3]);
        g.st64(f.at(0xEA0u), q[4]);
        g.st64(f.at(0xEA8u), q[5]);
        std::memcpy(q, &ctx->r[19], 16);
        g.st64(f.at(0xE90u), q[0]);
        g.st64(f.at(0xE98u), q[1]);
        g.st64(f.at(0xE80u), reg64(ctx, 31));
    }
    const uint32_t key = f.at(0), size = f.at(0xE70u), parser = f.at(0x80u);
    call(rdram, ctx, runtime, 0x3124F4u, {key, 0, 0x80u});
    const uint32_t file = call(rdram, ctx, runtime, 0x1F3040u, {name, key, 0x69BF60u, 0});
    if (file == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(size, 0);
    const uint32_t text = call(rdram, ctx, runtime, 0x2053E8u, {file, size, 1});
    setReg(ctx, 3, text);
    if (text == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st8(text + g.ld32(size), 0);
    call(rdram, ctx, runtime, 0x1977A8u, {parser, text, 0, 1});
    uint32_t entry = 0;
    while (call(rdram, ctx, runtime, 0x1972E8u, {parser}) == 0)
    {
        if (call(rdram, ctx, runtime, 0x1979A8u, {parser, 0x69BF68u}) == 0)
        {
            entry = 0;
            break;
        }
        const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x280u, 2});
        entry = call(rdram, ctx, runtime, 0x1C3A80u, {obj, parser, owner, 0});
        call(rdram, ctx, runtime, 0x1AFFE0u, {owner, parser, entry});
    }
    call(rdram, ctx, runtime, 0x1977E0u, {parser, 2});
    ret(ctx, entry);
}
