// 0x1F23D0 CountKeyInBlocks2718(obj, key): blocks in the list at obj+0x2718 are {next, n, ?, words[n]}; counts the
// words equal to key over all blocks (compared with the whole 64-bit key register; blocks with n <= 0 skipped).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F23D0, CountKeyInBlocks2718, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 5);
    uint32_t count = 0;
    for (uint32_t b = g.ld32(arg(ctx, 0) + 0x2718u); b != 0;)
    {
        const uint32_t n = g.ld32(b + 4u);
        const uint32_t next = g.ld32(b);
        if (static_cast<int32_t>(n) > 0)
        {
            uint32_t p = b + 0xCu;
            for (uint32_t k = n; k != 0; --k, p += 4)
                if (sext(g.ld32(p)) == key)
                    ++count;
        }
        b = next;
    }
    ret(ctx, count);
}
