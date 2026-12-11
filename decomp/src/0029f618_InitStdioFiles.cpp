// 0x29F618 InitStdioFiles (libio): builds the three standard 0x60-byte FILEs from a template on the stack (cleared by
// 0x3124F4 memset each time): stdin at 0x682AF0 (flags 0xFBAD208A, chain +0x34 = 0x682A98), stdout at 0x682B50
// (0xFBAD2086, fileno +0x38 = 1, chain 0x682AF0), stderr at 0x682BB0 (0xFBAD2086, fileno 2, chain 0x682B50); each
// with the jump table 0x6AE1E8 (+0x50) and its handle (+0x58) from the table at *0x686CCC (+4 / +8 / +0xC).
// v0 is left as the game leaves it: the template's doubleword at +0x50 (its last copy loop's load).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F618, InitStdioFiles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xD0); // the game's stack frame: the template is at its +0
    const uint32_t file = stackFrame.at(0);
    struct Std { uint32_t at, flags, chain, fileno, handle; };
    const Std files[3] = {{0x682AF0u, 0xFBAD208Au, 0x682A98u, 0, 4},
                          {0x682B50u, 0xFBAD2086u, 0x682AF0u, 1, 8},
                          {0x682BB0u, 0xFBAD2086u, 0x682B50u, 2, 0xC}};
    for (const Std &f : files)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {file, 0, 0x60u});
        g.st32(file, f.flags);
        g.st32(file + 0x34u, f.chain);
        if (f.fileno != 0)
            g.st32(file + 0x38u, f.fileno);
        g.st32(file + 0x50u, 0x6AE1E8u);
        g.st32(file + 0x58u, g.ld32(g.ld32(0x686CCCu) + f.handle));
        for (uint32_t o = 0; o < 0x60u; o += 8)
            g.st64(f.at + o, g.ld64(file + o));
    }
    setReg64(ctx, 2, g.ld64(file + 0x50u));
    ctx->pc = reg(ctx, 31);
}
