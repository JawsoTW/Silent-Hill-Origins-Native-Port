// 0x29D580 IoDefaultPbackfail29D580(fp, c) (C library, _IO_default_pbackfail): puts c back before the read pointer
// (+4). With no room above the get base (+0xC) it moves to the backup area (+0x24; 0x29C6D0 switches, a new 0x80-byte
// one comes from malloc 0x3151C8 with +0x28 / +0x2C at its end) or, already there, doubles it (malloc, the old bytes
// copied to the top half by 0x1D7F70, free 0x315218). The byte before the pointer is set to c unless c is -1 or it
// is c already. Returns the byte now at the read pointer, or -1 when malloc fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D580, IoDefaultPbackfail29D580, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint32_t fp = arg(ctx, 0);
    const uint64_t c = reg64(ctx, 5); // the game compares the whole register
    uint32_t ptr = g.ld32(fp + 4u);
    if (!(g.ld32(fp + 0xCu) < ptr))
    {
        bool grow = true;
        if (g.ld32(fp + 0x24u) != 0)
        {
            if ((g.ld32(fp) & 0x100u) == 0)
            {
                call(rdram, ctx, runtime, 0x29C6D0u, {fp});
                grow = g.ld32(fp + 0x24u) != 0;
            }
        }
        else
            grow = false;
        if (!grow)
        {
            const uint32_t area = call(rdram, ctx, runtime, 0x3151C8u, {0x80});
            setReg(ctx, 3, area);
            if (area == 0)
                return ret(ctx, 0xFFFFFFFFu);
            g.st32(fp + 0x24u, area);
            g.st32(fp + 0x28u, area + 0x80u);
            g.st32(fp + 0x2Cu, area + 0x80u);
            call(rdram, ctx, runtime, 0x29C6D0u, {fp});
            ptr = g.ld32(fp + 4u);
        }
        else
        {
            ptr = g.ld32(fp + 4u);
            const uint32_t base = g.ld32(fp + 0xCu);
            setReg(ctx, 6, base);
            if (!(base < ptr))
            {
                const uint32_t size = g.ld32(fp + 8u) - base, doubled = size << 1;
                const uint32_t area = call(rdram, ctx, runtime, 0x3151C8u, {doubled});
                if (area == 0)
                    return ret(ctx, 0xFFFFFFFFu);
                const uint32_t top = area + (doubled - size);
                call(rdram, ctx, runtime, 0x1D7F70u, {top, g.ld32(fp + 0xCu), size});
                call(rdram, ctx, runtime, 0x315218u, {g.ld32(fp + 0xCu)});
                g.st32(fp + 0xCu, area);
                g.st32(fp + 8u, area + doubled);
                g.st32(fp + 4u, top);
                g.st32(fp + 0x28u, top);
                ptr = top;
            }
        }
    }
    setReg(ctx, 4, ptr);
    g.st32(fp + 4u, ptr - 1u);
    if (c != ~0ull && static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(g.ld8(ptr - 1u)))) != c)
        g.st8(ptr - 1u, static_cast<uint8_t>(c));
    setReg(ctx, 3, g.ld32(fp + 4u));
    return ret(ctx, g.ld8(g.ld32(fp + 4u)));
}
