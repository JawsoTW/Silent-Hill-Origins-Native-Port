// 0x139268 StaticInit_139268(): eight globals 0x6B4758 .. 0x6B4790 set up with func_1FE690 (0x1FE690)(at,
// name, 0 or 0x68EB90 or 0x68EC60)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x139268, StaticInit_139268, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t table[8][3] = {
        {0x6B4758u, 0x68EB30u, 0}, {0x6B4760u, 0x68EB50u, 0}, {0x6B4768u, 0x68EB70u, 0x68EB90u},
        {0x6B4770u, 0x68EBA0u, 0x68EB90u}, {0x6B4778u, 0x68EBC0u, 0x68EB90u}, {0x6B4780u, 0x68EBE8u, 0x68EB90u},
        {0x6B4788u, 0x68EC10u, 0x68EB90u}, {0x6B4790u, 0x68EC38u, 0x68EC60u}};
    for (const auto &row : table)
        call(rdram, ctx, runtime, 0x1FE690u, {row[0], row[1], row[2]});
    retVoid(ctx);
}
