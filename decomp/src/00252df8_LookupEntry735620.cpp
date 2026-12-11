// 0x252DF8 LookupEntry735620(offset): the entry at offset into the table the word 0x735620 points at; 0 when its
// first word is -1, otherwise its second word + 0xC.
// Reached only through a pointer; its funcs2 entry 0x252DE8 starts with four dead instructions of the functions before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252DF8, LookupEntry735620, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t entry = reg(ctx, 4) + g.ld32(0x735620u);
    setReg(ctx, 2, g.ld32(entry) == 0xFFFFFFFFu ? 0u : g.ld32(entry + 4u) + 0xCu);
    retVoid(ctx);
}
