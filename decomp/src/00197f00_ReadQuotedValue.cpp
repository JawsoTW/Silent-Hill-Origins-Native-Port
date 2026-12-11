// 0x197F00 ReadQuotedValue(s, key, out): no key (all 64 bits): 0; else looks for key in the text at
// s + 0xC with 0x317470 (again after each find that a word character or '_' follows, table at 0x6B11D1), then for
// the next two '"' (strchr (0x3126DC)): *out = 0x314F78(the text between them) (the closing '"' briefly made 0) and
// returns 1; 0 when something is not found
#include "ps2x_decomp.h"

PS2X_DECOMP(0x197F00, ReadQuotedValue, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t keyWhole = reg64(ctx, 5);
    if (keyWhole == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, s + 0xC);
    call(rdram, ctx, runtime, 0x317470u);
    uint64_t p = reg64(ctx, 2);
    while (true)
    {
        if (p == 0)
        {
            ret(ctx, 0);
            return;
        }
        setReg64(ctx, 4, keyWhole);
        call(rdram, ctx, runtime, 0x312AE0u);
        const uint32_t after = static_cast<uint32_t>(p) + reg(ctx, 2);
        if (after == 0)
            break;
        const int8_t c = static_cast<int8_t>(g.ld8(after));
        if ((g.ld8(0x6B11D1u + static_cast<uint32_t>(static_cast<int32_t>(c))) & 7) == 0 && c != '_')
            break;
        setReg(ctx, 4, after);
        setReg64(ctx, 5, keyWhole);
        call(rdram, ctx, runtime, 0x317470u);
        p = reg64(ctx, 2);
    }
    setReg64(ctx, 4, p);
    setReg(ctx, 5, '"');
    const uint32_t open = call(rdram, ctx, runtime, 0x3126DCu) + 1;
    if (open == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x3126DCu, {open, '"'});
    const uint64_t closeWhole = reg64(ctx, 2);
    if (closeWhole == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t close = static_cast<uint32_t>(closeWhole);
    g.st8(close, 0);
    g.st32(out, call(rdram, ctx, runtime, 0x314F78u, {open}));
    g.st8(close, '"');
    ret(ctx, 1);
}
