// 0x2F2750 FindFreeBlock (i, err): scans channel i's blocks from its cursor (+0x890 of the 0x71B748 table) up to the block count (+0x170 of the
// 0x686340 table) for one whose entry (LookupBlockData 0x2F2458) has bit 31 clear: it becomes the cursor and is returned
// (*err = 0); a lookup error stops the scan (0); at the end the scan restarts once from 0, then *err = 0x8101001C and 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F2750, FindFreeBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t i = arg(ctx, 0), err = arg(ctx, 1);
    const uint32_t header = i * 0x184u + 0x686340u, cursorAt = i * 0x898u + 0x71BFD8u;
    g.st32(err, 0);
    int32_t count = static_cast<int32_t>(g.ld32(header + 0x170));
    for (;;)
    {
        for (int32_t b = static_cast<int32_t>(g.ld32(cursorAt)); b < count;)
        {
            jal(rdram, ctx, runtime, 0x2F2458u, {i, static_cast<uint32_t>(b), err});
            const uint64_t entry = reg64(ctx, 2);
            if (g.ld32(err) != 0)
            {
                ret(ctx, 0);
                return;
            }
            if ((entry & 0xFFFFFFFF80000000ull) == 0)
            {
                g.st32(err, 0);
                g.st32(cursorAt, static_cast<uint32_t>(b));
                ret(ctx, static_cast<uint32_t>(b));
                return;
            }
            count = static_cast<int32_t>(g.ld32(header + 0x170));
            ++b;
        }
        if (g.ld32(cursorAt) == 0)
            break;
        g.st32(cursorAt, 0);
    }
    g.st32(err, 0x8101001Cu);
    ret(ctx, 0);
}
