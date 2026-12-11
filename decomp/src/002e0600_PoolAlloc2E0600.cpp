// 0x2E0600 PoolAlloc2E0600 (pool, heap): takes a free item from a block pool (see CreatePool2E09C0). Each block on the ring +0x10 has an
// in-use bitmap at +8 (bit 7 of byte 0 = item 0) and its items after it, aligned to +0xC, +0 bytes each; full bytes are
// skipped 8 items at a time, a block's +4 items are counted down as used bits are passed. The first free bit is set and
// its item returned. With none free a new block (items * size + 8 + bitmap + align bytes from 0x2DC1D8(.., heap), 0
// when that fails) goes on the front of the ring with item 0 taken. The scan's a2, a3 and t0-t3 reach 0x2DC1D8 as the
// game leaves them
#include "decomp_d.h"

PS2X_DECOMP(0x2E0600, PoolAlloc2E0600, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), heap = arg(ctx, 1), ring = pool + 0x10;
    const uint32_t mapBytes = g.ld32(pool + 8);
    uint32_t found = 0;
    for (uint32_t block = g.ld32(ring); block != ring && found == 0; block = g.ld32(block))
    {
        uint32_t left = g.ld32(pool + 4); // items not yet passed (t1)
        setReg(ctx, 9, left);
        if (mapBytes == 0)
            continue;
        const uint32_t data = block + 8 + mapBytes; // the items start here, before aligning (a2)
        setReg(ctx, 6, data);
        uint32_t at = block + 8; // bitmap byte (t3)
        setReg(ctx, 11, at);
        for (uint32_t i = 0; i < mapBytes; ++i)
        {
            const uint32_t bits = g.ld8(at);
            setReg(ctx, 10, bits);
            if (bits == 0xFF)
            {
                left -= 8;
                setReg(ctx, 9, left);
            }
            else
            {
                uint32_t bit = 0;
                setReg(ctx, 8, bit);
                if (left != 0)
                    for (;;)
                    {
                        const uint32_t mask = (0x80u >> bit) & 0xFF;
                        setReg(ctx, 7, mask);
                        if ((bits & mask) == 0)
                        {
                            g.st8(at, static_cast<uint8_t>(g.ld8(at) | mask));
                            const uint32_t offset = (i * 8 + bit) * g.ld32(pool + 0), align = g.ld32(pool + 0xC);
                            found = ((data + align - 1) & (0u - align)) + offset;
                            break;
                        }
                        ++bit;
                        --left;
                        setReg(ctx, 8, bit);
                        setReg(ctx, 9, left);
                        if (bit >= 8 || left == 0)
                            break;
                    }
            }
            if (found != 0)
                break;
            setReg(ctx, 11, ++at);
        }
    }
    if (found != 0)
    {
        ret(ctx, found);
        return;
    }
    const uint32_t bytes = g.ld32(pool + 4) * g.ld32(pool + 0) + 8 + mapBytes + g.ld32(pool + 0xC);
    const uint32_t block = jal(rdram, ctx, runtime, 0x2DC1D8u, {bytes, heap});
    if (block == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x3124F4u, {block + 8, 0, mapBytes});
    const uint32_t first = g.ld32(ring);
    g.st32(block + 4, ring);
    g.st32(block + 0, first);
    g.st32(g.ld32(ring) + 4, block);
    g.st32(ring, block);
    g.st8(block + 8, 0x80);
    const uint32_t align = g.ld32(pool + 0xC);
    ret(ctx, (block + mapBytes + 8 + align - 1) & (0u - align));
}
