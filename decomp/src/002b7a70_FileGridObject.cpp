// 0x2B7A70 FileGridObject (grid, id, node, child, cellBox): files object id in node's list (20-byte nodes at +0x9820) using a slot from the
// free list (head +0x981A; 4-byte slots at +0x881E: object id, next). With child 0xFFFF the slot joins the node's own list
// (+0x981C word, low 10 bits); otherwise it joins child's list (halfword per child, low 10 bits; bits 10-14 count) and
// 0x2B6468 (record, cellBox) says whether the object fills the child: then the slot is marked (0x8000), the child's count
// grows (up to 31) and from 4 on the child is split with 0x2B7820 (grid, node, child, cellBox) unless the node pool is
// empty (+0xC00E = 0x3FF). The object's +0x20 halfword (at grid + 0x8020 + id * 2) = node << 6 | child (low 6 bits)
#include "decomp_d.h"

PS2X_DECOMP(0x2B7A70, FileGridObject, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t grid64 = reg64(ctx, 4), box64 = reg64(ctx, 8);
    const uint32_t grid = static_cast<uint32_t>(grid64), id = arg(ctx, 1) & 0xFFFF, node = arg(ctx, 2) & 0xFFFF;
    const uint32_t child = arg(ctx, 3) & 0xFFFF;
    const uint32_t b = grid + 0x8000;
    const uint32_t free = g.ld16(b + 0x181A);
    const uint32_t slotId = b + 0x81E + free * 4, slotNext = b + 0x820 + free * 4;
    if (child == 0xFFFF) // into the node's own list
    {
        const uint32_t list = b + 0x181C + node * 0x14;
        const uint32_t next = g.ld16(slotNext);
        const uint32_t word = (g.ld32(list) & 0xFFFFFC00u) | free;
        g.st16(b + 0x181A, static_cast<uint16_t>(next));
        g.st16(slotId, static_cast<uint16_t>(id | (g.ld16(slotId) & 0xFC00)));
        const uint32_t first = g.ld16(list) & 0x3FF;
        g.st32(list, word);
        g.st16(slotNext, static_cast<uint16_t>(first));
        g.st16(b + id * 2 + 0x20, static_cast<uint16_t>((node << 6) | 0x3F));
        ret(ctx, first);
        return;
    }
    const uint32_t list = b + 0x1820 + child * 2 + node * 0x14;
    g.st16(b + 0x181A, g.ld16(slotNext));
    g.st16(slotId, static_cast<uint16_t>(id));
    g.st16(slotNext, static_cast<uint16_t>(g.ld16(list) & 0x3FF));
    g.st16(list, static_cast<uint16_t>(free | (g.ld16(list) & 0xFC00)));
    g.st16(b + id * 2 + 0x20, static_cast<uint16_t>((node << 6) | (child & 0x3F)));
    setReg(ctx, 4, grid + id * 32);
    setReg64(ctx, 5, box64);
    jal(rdram, ctx, runtime, 0x2B6468u); // does the object fill the child?
    if (reg64(ctx, 2) == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st16(slotId, static_cast<uint16_t>(g.ld16(slotId) | 0x8000));
    const uint32_t counted = g.ld16(list);
    if ((counted & 0x7C00) != 0x7C00)
        g.st16(list, static_cast<uint16_t>(counted + 0x400));
    if (((g.ld16(list) >> 10) & 0x1F) < 4)
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld16(b + 0x400E) == 0x3FF)
    {
        ret(ctx, 0x3FF);
        return;
    }
    setReg64(ctx, 4, grid64);
    setReg(ctx, 5, node);
    setReg(ctx, 6, child);
    setReg64(ctx, 7, box64);
    jal(rdram, ctx, runtime, 0x2B7820u); // split the child
    retVoid(ctx);
}
