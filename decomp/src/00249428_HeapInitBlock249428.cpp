// 0x249428 HeapInitBlock249428(heap, prev, size) (RenderWare/engine heap): 0x249250(size) gives the free-list head
// (0 gives 0). The heap's memory (+0 base, +4 length) gets a cleared 16-byte header, copied with the next 16 bytes
// to a 32-byte footer at the end; the block at base + 0x20 links back to base (+0), forward to the footer (+4),
// has the free size (end - 0x40 - (base + 0x20)) at +8 and the head at +0xC, and becomes the head's first block
// (head +4, head +0 = its size). A previous heap (prev) gets linked to this one through its footer. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x249428, HeapInitBlock249428, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    const uint32_t heap = arg(ctx, 0), prev = arg(ctx, 1);
    const uint32_t head = call(rdram, ctx, runtime, 0x249250u, {arg(ctx, 2)});
    setReg(ctx, 7, head);
    if (head == 0)
        return ret(ctx, 0);
    const uint32_t base = g.ld32(heap), end = base + g.ld32(heap + 4u);
    g.st32(base + 4u, 0);
    g.st32(base + 0u, 0);
    g.st32(base + 8u, 0);
    g.st32(base + 0xCu, 0);
    const uint32_t block = base + 0x20u, footer = end - 0x20u;
    uint64_t q[4];
    for (int i = 0; i < 4; ++i) // ldl/ldr then sdl/sdr: any alignment
    {
        uint64_t v = 0;
        for (int b = 7; b >= 0; --b)
            v = (v << 8) | g.ld8(base + 8u * i + b);
        q[i] = v;
    }
    for (int i = 0; i < 4; ++i)
        for (int b = 0; b < 8; ++b)
            g.st8(footer + 8u * i + b, static_cast<uint8_t>(q[i] >> (8 * b)));
    const uint32_t freeSize = (end - 0x40u) - block;
    g.st32(base + 4u, block);
    g.st32(base + 0x20u, base);
    g.st32(block + 4u, footer);
    g.st32(footer, block);
    g.st32(block + 8u, freeSize);
    g.st32(block + 0xCu, head);
    g.st32(head + 4u, block);
    g.st32(head, g.ld32(block + 8u));
    // the registers as the game leaves them
    setReg64(ctx, 8, q[0]);
    setReg64(ctx, 9, q[1]);
    setReg64(ctx, 10, q[2]);
    setReg64(ctx, 11, q[3]);
    setReg(ctx, 4, end);
    setReg(ctx, 5, footer);
    setReg(ctx, 6, base);
    setReg(ctx, 3, block);
    if (prev != 0)
    {
        const uint32_t link = g.ld32(prev) + g.ld32(prev + 4u) - 0x20u;
        setReg(ctx, 3, g.ld32(prev + 4u));
        g.st32(link + 4u, base);
        g.st32(base, link);
    }
    return ret(ctx, 1);
}
