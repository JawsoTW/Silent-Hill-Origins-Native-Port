// 0x1E73E8 PacketBegin(keepHeader): starts a packet at the buffer start kept at 0x33E768 (write pointer 0x33E76C).
// keepHeader = 0: two qwords are kept free first (their addresses go to 0x33E77C and 0x33E778). Then the next qword
// is kept for the packet's tag (address to 0x33E774). Returns the word at 0x33E77C. (Names are guesses.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E73E8, PacketBegin, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t start = g.ld32(0x33E768u);
    g.st32(0x33E76Cu, start);
    if (arg(ctx, 0) == 0)
    {
        g.st32(0x33E76Cu, start + 0x20);
        g.st32(0x33E778u, start + 0x10);
        g.st32(0x33E77Cu, start);
    }
    const uint32_t tag = g.ld32(0x33E76Cu);
    const uint32_t result = g.ld32(0x33E77Cu);
    g.st32(0x33E774u, tag);
    g.st32(0x33E76Cu, tag + 0x10);
    ret(ctx, result);
}
