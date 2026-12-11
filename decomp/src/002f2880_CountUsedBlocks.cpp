// 0x2F2880 CountUsedBlocks (i, &err): err = 0; for every block number from channel i's +0x890 (0x898-byte channels at 0x71B748) below the
// limit +0x170 of table entry i (0x184 bytes each at 0x686340): r = 0x2F2458(i, block, &err); 0 as soon as err is set;
// counts the blocks whose r has the top bit clear; returns the count
#include "decomp_d.h"

PS2X_DECOMP(0x2F2880, CountUsedBlocks, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0), err = arg(ctx, 1);
    const uint32_t entry = i * 0x184u + 0x686340u;
    g.st32(err, 0);
    uint32_t block = g.ld32(0x71B748u + i * 0x898u + 0x890);
    uint32_t count = 0;
    while (static_cast<int32_t>(block) < static_cast<int32_t>(g.ld32(entry + 0x170)))
    {
        jal(rdram, ctx, runtime, 0x2F2458u, {i, block, err});
        const uint64_t r = reg64(ctx, 2);
        if (g.ld32(err) != 0)
        {
            ret(ctx, 0);
            return;
        }
        if ((r & 0xFFFFFFFF80000000ull) == 0)
            ++count;
        ++block;
    }
    ret(ctx, count);
}
