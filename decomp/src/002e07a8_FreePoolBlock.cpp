// 0x2E07A8 FreePoolBlock (pool, block): finds the chunk holding block (ring at pool+0x10; each chunk has a bitmap of +8 bytes at +8 and
// its blocks after it, +4 per chunk, +0 bytes each), clears the block's bit and moves the chunk to the front of the ring;
// with flag 2 of +0x18 a chunk left with no blocks in use is freed (0x2DC200) instead, unless it is the only one
#include "decomp_d.h"

PS2X_DECOMP(0x2E07A8, FreePoolBlock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t pool64 = reg64(ctx, 4);
    const uint32_t pool = static_cast<uint32_t>(pool64), block = arg(ctx, 1);
    const uint32_t head = pool + 0x10;
    const uint32_t mapBytes = g.ld32(pool + 8);
    uint32_t chunk = g.ld32(head);
    if (chunk == head)
    {
        retVoid(ctx); // v0 is left as it came in
        return;
    }
    for (; chunk != head; chunk = g.ld32(chunk))
    {
        const uint32_t data = chunk + mapBytes + 8;
        if (block < data)
            continue;
        const uint32_t size = g.ld32(pool);
        if (g.ld32(pool + 4) * size + data < block)
            continue;
        // a zero block size would hit the game's break 7 (divide by zero) trap; the divide gives 0xFFFFFFFF
        const uint32_t index = size != 0 ? (block - data) / size : 0xFFFFFFFFu;
        const uint32_t map = chunk + 8, at = map + (index >> 3);
        g.st8(at, static_cast<uint8_t>(g.ld8(at) & ~((0x80u >> (index & 7)) & 0xFFu)));
        g.st32(g.ld32(chunk + 4), g.ld32(chunk));
        g.st32(g.ld32(chunk) + 4, g.ld32(chunk + 4));
        const uint32_t first = g.ld32(head);
        bool keep = true;
        if (first != head && (g.ld32(pool + 0x18) & 2) != 0)
        {
            uint32_t used = 0, i = 0;
            for (; i < mapBytes; i++)
                used += g.ld8(map + i);
            if (used == 0)
            {
                keep = false;
                setReg(ctx, 4, chunk);
                setReg(ctx, 5, i);
                setReg(ctx, 6, (index >> 3) << 3);
                setReg(ctx, 7, chunk);
                setReg64(ctx, 8, pool64);
                setReg(ctx, 9, head);
                setReg(ctx, 10, mapBytes);
                setReg(ctx, 11, map);
                jal(rdram, ctx, runtime, 0x2DC200u);
            }
        }
        if (keep)
        {
            g.st32(chunk, first);
            g.st32(chunk + 4, head);
            const uint32_t now = g.ld32(head);
            g.st32(now + 4, chunk);
            g.st32(head, chunk);
            setReg(ctx, 2, now);
        }
        retVoid(ctx);
        return;
    }
    ret(ctx, mapBytes + 8);
}
